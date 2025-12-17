/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Can_LLD.h"

#include "RegLock_LLD.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_VENDOR_ID_LLD_C                      0x0000
#define CAN_MODULE_ID_LLD_C                      80

#define CAN_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define CAN_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define CAN_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define CAN_SW_MAJOR_VERSION_LLD_C               1
#define CAN_SW_MINOR_VERSION_LLD_C               0
#define CAN_SW_PATCH_VERSION_LLD_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (CAN_VENDOR_ID_LLD_C != CAN_VENDOR_ID_LLD)
    #error "VENDOR ID for Can_LLD.c and Can_LLD.h is different"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_LLD_C != CAN_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (CAN_AR_RELEASE_MINOR_VERSION_LLD_C != CAN_AR_RELEASE_MINOR_VERSION_LLD) || \
     (CAN_AR_RELEASE_REVISION_VERSION_LLD_C != CAN_AR_RELEASE_REVISION_VERSION_LLD) )
     #error "AUTOSAR Version Numbers of Can_LLD.c and Can_LLD.h are different"
#endif

#if ((CAN_SW_MAJOR_VERSION_LLD_C != CAN_SW_MAJOR_VERSION_LLD) || \
     (CAN_SW_PATCH_VERSION_LLD_C != CAN_SW_PATCH_VERSION_LLD) || \
     (CAN_SW_MINOR_VERSION_LLD_C != CAN_SW_MINOR_VERSION_LLD))
    #error "Software Version Numbers of Can_LLD.c and Can_LLD.h are different"
#endif

/*==================================================================================================
* LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
* LOCAL MACROS
==================================================================================================*/

#define CAN_BASE_ADDR(Module) (0xF0200000u + ((Module) * 0x10000u))

#define CAN_CLC_OFFSET 0x008000u
#define CAN_MCR_OFFSET 0x008030u // Module Configuration Register
#define CAN_NBTP_OFFSET(Node) (0x00821Cu + ((Node) * 0x400u)) // Nominal Bit Timing & Prescaler Register
#define CAN_CC_CONTROL_OFFSET(Node) (0x008218u + ((Node) * 0x400u))

#define CAN_TXBC_OFFSET(Node) (0x0082C0u + ((Node) * 0x400u)) // Transmit Buffer Configuration Register
#define CAN_TXBTIE_OFFSET(Node) (0x0082E0u + ((Node) * 0x400u)) // Transmit Buffer Transmission Interrupt Enable Register

#define CAN_RXBC_OFFSET(Node) (0x0082ACu + ((Node) * 0x400u)) // Receive Buffer Configuration Register

#define CAN_RXF0C_OFFSET(Node) (0x0082A0u + ((Node) * 0x400u)) // Rx FIFO 0 Configuration Register


#define CAN_GFC_OFFSET(Node) (0x008280u + ((Node) * 0x400u)) // Global Filter Configuration Register
#define CAN_SIDFC_OFFSET(Node) (0x008284u + ((Node) * 0x400u)) // Standard ID Filter Configuration Register

#define CAN_NPCR_OFFSET(Node) (0x008140u + ((Node) * 0x400u)) // Node Port Control Register

#define CAN_IE_OFFSET(Node) (0x008254u + ((Node) * 0x400u)) // Interrupt Enable Register
#define CAN_GRINT1_OFFSET(Node) (0x008114u + ((Node) * 0x400u)) // Global and Group Interrupt 1 Register
#define CAN_GRINT2_OFFSET(Node) (0x008118u + ((Node) * 0x400u)) // Global and Group Interrupt 2 Register

#define CAN_IR_OFFSET(Node) (0x008250u + ((Node) * 0x400u)) // Interrupt Register

#define SRC_BASE_ADDR 0xF0038000u
#define CAN_INT_SRC_OFFSET(Module, Interrupt) (0x005B0u + (Module) * 0x40u + (Interrupt) * 0x4u)

#define ISR_PRIORITY_CAN_TX         2                       /* Define the CAN TX interrupt priority                 */
#define ISR_PRIORITY_CAN_RX         1                       /* Define the CAN RX interrupt priority                 */

#define CAN_TXBAR_OFFSET(Node) (0x0082D0u + ((Node) * 0x400u)) // Transmit Buffer Add Request Register
#define CAN_TXBRP_OFFSET(Node) (0x0082CCu + ((Node) * 0x400u)) // Transmit Buffer Request Pending Register
#define CAN_TXBTO_OFFSET(Node) (0x0082D8u + ((Node) * 0x400u)) // Transmit Buffer Transmission Occurred Register

#define CAN_NDAT1_OFFSET(Node) (0x008298u + ((Node) * 0x400u)) // New Data(0 ~ 31) Register
#define CAN_NDAT2_OFFSET(Node) (0x00829Cu + ((Node) * 0x400u)) // New Data(32 ~ 63) Register

#define CAN_RXF0S_OFFSET(Node) (0x0082A4u + ((Node) * 0x400u)) // Rx FIFO 0 Status Register
#define CAN_RXF0A_OFFSET(Node) (0x0082A8u + ((Node) * 0x400u)) // Rx FIFO 0 Acknowledge Register

/*==================================================================================================
* LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
* LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
* GLOBAL CONSTANTS
==================================================================================================*/


#define CAN_START_SEC_CODE
#include "MemMap.h"


/*==================================================================================================
* FUNCTION DEFINITIONS
==================================================================================================*/

static FUNC(void, CAN_CODE) SetNodeWriteProtection
(
    CONST(uint8, AUTOMATIC) Module, 
    CONST(uint8, AUTOMATIC) Node, 
    CONST(boolean, AUTOMATIC) Enable
)
{
    VAR(volatile uint32*, AUTOMATIC) CanCcControl = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_CC_CONTROL_OFFSET(Node));
    
    if (FALSE == Enable)
    {
        *CanCcControl |= 1U; // Set INIT
        while(((*CanCcControl) & 1u) == 0u) {}  // Wait until INIT bit is set
        *CanCcControl |= 0x2U; // Set CCE
    }
    else
    {
        *CanCcControl &= ~0x3U; // Clear INIT, CCE
    }
}

static FUNC(void, CAN_CODE) Can_LLD_EnableModuleClock
(
    CONST(uint8, AUTOMATIC) Module
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) Can0Clc = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_CLC_OFFSET);

    RegLock_LLD_UnlockCpu();
    *Can0Clc = 0x0U; // Clear DISR bit to enable clock
    while((*Can0Clc & 0x2U) != 0u) {}  // Wait until DISS bit is cleared
    RegLock_LLD_LockCpu();
}

static FUNC(void, CAN_CODE) Can_LLD_SupplyClockToNode
(
    CONST(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanMcr = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_MCR_OFFSET);
    VAR(uint32, AUTOMATIC) McrValue = *CanMcr;
    
    McrValue |= (
        (3u << (Node * 2)) // Supply Sync and Async clock
        | (3u << 30) // Set CI and CCCE to allow changes
    );
    *CanMcr = McrValue;
    *CanMcr &= ~(3u << 30); // Clear CI and CCCE
}

static FUNC(void, CAN_CODE) Can_LLD_SetRxSel(int Module, int Node, int rxSel)
{
    VAR(volatile uint32*, AUTOMATIC) CanNpcr = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_NPCR_OFFSET(Node));
    *CanNpcr &= ~(0x7u);
    *CanNpcr |= rxSel;
}

static FUNC(void, CAN_CODE) CAN_LLD_AddFilter
(
    VAR(uint8, AUTOMATIC) Module,
    VAR(uint8, AUTOMATIC) Node,
    VAR(uint8, AUTOMATIC) filterType,
    VAR(uint8, AUTOMATIC) filterConfig,
    VAR(uint8, AUTOMATIC) filterId1,
    VAR(uint8, AUTOMATIC) filterId2
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanSidfc = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_SIDFC_OFFSET(Node));
    VAR(uint8, AUTOMATIC) filterSize = (*CanSidfc >> 16);
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanFilterMsg = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_FILTER_START_ADDRESS);
    
    *(CanFilterMsg + filterSize) =
    (
        ((uint32)filterType << 30) |
        ((uint32)filterConfig << 27) |
        ((uint32)filterId1 << 16) |
        ((uint32)filterId2)
    );

    filterSize += 1u;
    SetNodeWriteProtection(Module, Node, FALSE);
    *CanSidfc = (CAN_FILTER_START_ADDRESS | ((filterSize) << 16));
    SetNodeWriteProtection(Module, Node, TRUE);
}

static FUNC(void, CAN_CODE) Can_LLD_SetFIFO0
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    CONSTP2CONST(Can_RxFifoConfigType, AUTOMATIC, CAN_APPL_CONST) RxFifoConfig
)
{
    VAR(uint32, AUTOMATIC) CanRxf0cValue = 0U;
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanRxf0c = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_RXF0C_OFFSET(Node));
    CanRxf0cValue |= CAN_RXFIFO0_START_ADDRESS; // Set F0SA
    CanRxf0cValue |= (CAN_RXFIFO0_SIZE << 16); // Set F0S
    CanRxf0cValue |= (RxFifoConfig->RxFifoMode << 31); // Set F0OM - Blocking or Overwrite

    SetNodeWriteProtection(Module, Node, FALSE);
    *CanRxf0c = CanRxf0cValue;

    if(RxFifoConfig->FilterId1 != CAN_FILTER_NOT_USED)
    {
        CAN_LLD_AddFilter(Module, Node, 0u, 1u, RxFifoConfig->FilterId1, RxFifoConfig->FilterId2);
    }
    SetNodeWriteProtection(Module, Node, TRUE);
}

FUNC(Std_ReturnType, CAN_CODE) Can_LLD_SetBaudrate
(
    P2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    VAR(uint16, AUTOMATIC) BaudRateConfigID
)
{
    CONST(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    CONST(uint8, AUTOMATIC) Node = Controller->ControllerNode;
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanNbtp = (volatile uint32*)(CAN_BASE_ADDR(Controller->ControllerModule) | CAN_NBTP_OFFSET(Controller->ControllerNode));
    SetNodeWriteProtection(Module, Node, FALSE); // Disable write protection
    *CanNbtp = Controller->ControllerBaudrateConfigsPtr[BaudRateConfigID].ControlRegister;
    SetNodeWriteProtection(Module, Node, TRUE); // Enable write protection
    return E_OK;
}

FUNC(void, CAN_CODE) Can_LLD_SetRxBufferInterrupt
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    VAR(uint8, AUTOMATIC) InterruptGroup
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanGrint2 = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_GRINT2_OFFSET(Node));
    SetNodeWriteProtection(Module, Node, FALSE);
    // Routing
    *CanGrint2 &= ~(0xF);
    *CanGrint2 |= (InterruptGroup & 0xFu);
    SetNodeWriteProtection(Module, Node, TRUE);
}


FUNC(void, CAN_CODE) Can_LLD_SetTxBufferInterrupt
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    VAR(uint8, AUTOMATIC) InterruptGroup
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanGrint2 = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_GRINT2_OFFSET(Node));
    SetNodeWriteProtection(Module, Node, FALSE);
    *CanGrint2 &= ~(0xF << 28);
    *CanGrint2 |= ((InterruptGroup & 0xFu) << 28);
    SetNodeWriteProtection(Module, Node, TRUE);
}

FUNC(void, CAN_CODE) Can_LLD_DisableInterrupts
(
    VAR(uint8, AUTOMATIC) Module,
    VAR(uint8, AUTOMATIC) Node
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanIe = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_IE_OFFSET(Node));
    SetNodeWriteProtection(Module, Node, FALSE);
    *CanIe = 0u; // Disable all interrupts
    SetNodeWriteProtection(Module, Node, TRUE);
}

FUNC(void, CAN_CODE) Can_LLD_EnableInterrupts
(
    VAR(uint8, AUTOMATIC) Module,
    VAR(uint8, AUTOMATIC) Node,
    VAR(boolean, AUTOMATIC) rxBuffer,
    VAR(boolean, AUTOMATIC) txBuffer
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanIe = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_IE_OFFSET(Node));
    SetNodeWriteProtection(Module, Node, FALSE);
    *CanIe = (rxBuffer << 19 | txBuffer << 9);
    SetNodeWriteProtection(Module, Node, TRUE);
}


FUNC(void, CAN_CODE) Can_LLD_AddTransceiverBuffer
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanTxbtie = (volatile uint32*)(CAN_BASE_ADDR(Module) + CAN_TXBTIE_OFFSET(Node));
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanTxbc = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_TXBC_OFFSET(Node));
    
    VAR(uint8, AUTOMATIC) bufferSize = ((*CanTxbc >> 16) & 0xFFu);

    SetNodeWriteProtection(Module, Node, FALSE); // Disable write protection
    *CanTxbtie |= (1u << bufferSize); // Enable interrupt for the new buffer
    *CanTxbc = (CAN_TXBUFFER_START_ADDRESS + ((bufferSize + 1) << 16));
    SetNodeWriteProtection(Module, Node, TRUE); // Enable write protection
}


FUNC(void, CAN_CODE) Can_LLD_SetRxBuffer
(
    VAR(uint8, AUTOMATIC) Module,
    VAR(uint8, AUTOMATIC) Node,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer
)
{
    CAN_LLD_AddFilter(Module, Node, 0u, 0x7u, MessageBuffer->CanId, MessageBuffer->BufferOffset);
}



FUNC(void, CAN_CODE) Can_LLD_ControllerInit
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller
)
{
    VAR(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    VAR(uint8, AUTOMATIC) Node = Controller->ControllerNode;

    Can_LLD_EnableModuleClock(Module);
    Can_LLD_SupplyClockToNode(Module, Node);

    Can_LLD_SetBaudrate(Controller, (uint16)Controller->DefaultBaudRateIndex);
    Can_LLD_SetRxSel(Module, Node, Controller->ControllerRxSel);
    Can_LLD_SetFIFO0(Module, Node, &Controller->RxFifo0Config);

    if(Controller->RxBufferProcessingGroup != CAN_POLLING)
    {
        Can_LLD_SetRxBufferInterrupt(Module, Node, Controller->RxBufferProcessingGroup);

    }
    if(Controller->TxProcessingGroup != CAN_POLLING)
    {
        Can_LLD_SetTxBufferInterrupt(Module, Node, Controller->TxProcessingGroup);
    }
}


FUNC(Std_ReturnType, CAN_CODE) Can_LLD_Write
(
    P2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    P2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer,
    P2CONST(Can_PduType, AUTOMATIC, CAN_APPL_CONST) PduInfo
)
{
    VAR(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    VAR(uint8, AUTOMATIC) Node = Controller->ControllerNode;
    VAR(volatile uint32*, AUTOMATIC) CanTxbrp = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_TXBRP_OFFSET(Node));
    VAR(volatile uint32*, AUTOMATIC) CanTxBuffer = (volatile uint32*) (CAN_BASE_ADDR(Module) + CAN_TXBUFFER_START_ADDRESS + (MessageBuffer->BufferOffset * 16u));
    VAR(volatile uint32*, AUTOMATIC) CanTxbar = (volatile uint32*)(CAN_BASE_ADDR(Module)  | CAN_TXBAR_OFFSET(Node));
    VAR(uint32, AUTOMATIC) txDataL = 0U;
    VAR(uint32, AUTOMATIC) txDataH = 0U;

    /* @implements SWS_Can_00213 */
    if ((*CanTxbrp) & 0x1u)
    {
        return CAN_BUSY;
    }

    /* Tx Buffer 0 */
    *(CanTxBuffer + 0) = (PduInfo->id) << 18; /* Standard ID: [28:18], Extended ID: [28:0]  */
    *(CanTxBuffer + 1) = (PduInfo->length & 0xF) << 16; // Set Data Length Code

    switch (PduInfo->length)
    {
        case 8: txDataH |= ((uint32)PduInfo->sdu[7] << 24);
        case 7: txDataH |= ((uint32)PduInfo->sdu[6] << 16);
        case 6: txDataH |= ((uint32)PduInfo->sdu[5] << 8);
        case 5: txDataH |= ((uint32)PduInfo->sdu[4]);
        case 4: txDataL |= ((uint32)PduInfo->sdu[3] << 24);
        case 3: txDataL |= ((uint32)PduInfo->sdu[2] << 16);
        case 2: txDataL |= ((uint32)PduInfo->sdu[1] << 8);
        case 1: txDataL |= ((uint32)PduInfo->sdu[0]);
        default: break;
    }

    *(CanTxBuffer + 2) = txDataL;
    *(CanTxBuffer + 3) = txDataH;

    *CanTxbar |= 0x1u;
    return E_OK;
}


FUNC(Std_ReturnType, CAN_CODE) Can_LLD_ReadBuffer
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer,
    P2VAR(Can_IdType, AUTOMATIC, CAN_APPL_DATA) RxId,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxDlc,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxData
)
{
    VAR(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    VAR(uint8, AUTOMATIC) Node = Controller->ControllerNode;
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) Ndat1 = (uint32*)(CAN_BASE_ADDR(Module) | CAN_NDAT1_OFFSET(Node));
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) Ndat2 = (uint32*)(CAN_BASE_ADDR(Module) | CAN_NDAT2_OFFSET(Node));
    
    if(((MessageBuffer->BufferOffset < 32u) && (((*Ndat1) & (1u << MessageBuffer->BufferOffset)) == 0u)) ||
       ((MessageBuffer->BufferOffset >= 32u) && (((*Ndat2) & (1u << (MessageBuffer->BufferOffset - 32u))) == 0u)))
    {
        return E_NOT_OK; // No new message
    }
    
    CONSTP2CONST(volatile uint32, AUTOMATIC, CAN_VAR) CanBufferMsg = (volatile uint32*) (
        CAN_BASE_ADDR(Module) + CAN_RXBUFFER_START_ADDRESS + MessageBuffer->BufferOffset * 16u
    );

    *RxId = (*(CanBufferMsg + 0) >> 18) & 0x7FFu;
    *RxDlc = (*(CanBufferMsg + 1) >> 16) & 0x0Fu;
    switch(*RxDlc)
    {
        case 8: RxData[7] = (uint8)((*(CanBufferMsg + 3) >> 24) & 0xFFu);
        case 7: RxData[6] = (uint8)((*(CanBufferMsg + 3) >> 16) & 0xFFu);
        case 6: RxData[5] = (uint8)((*(CanBufferMsg + 3) >> 8) & 0xFFu);
        case 5: RxData[4] = (uint8)(*(CanBufferMsg + 3) & 0xFFu);
        case 4: RxData[3] = (uint8)((*(CanBufferMsg + 2) >> 24) & 0xFFu);
        case 3: RxData[2] = (uint8)((*(CanBufferMsg + 2) >> 16) & 0xFFu);
        case 2: RxData[1] = (uint8)((*(CanBufferMsg + 2) >> 8) & 0xFFu);
        case 1: RxData[0] = (uint8)(*(CanBufferMsg + 2) & 0xFFu);
        default: break;
    }

    if(MessageBuffer->BufferOffset < 32u)
    {
        *Ndat1 = (1u << MessageBuffer->BufferOffset);
    }
    else
    {
        *Ndat2 = (1u << (MessageBuffer->BufferOffset - 32u));
    }
    return E_OK;
}

FUNC(Std_ReturnType, CAN_CODE) Can_LLD_ReadFifo
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    P2VAR(Can_IdType, AUTOMATIC, CAN_APPL_DATA) RxId,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxDlc,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxData
)
{
    VAR(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    VAR(uint8, AUTOMATIC) Node = Controller->ControllerNode;
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) rxf0s = (uint32*)(CAN_BASE_ADDR(Module) | CAN_RXF0S_OFFSET(Node));
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) rxf0a = (uint32*)(CAN_BASE_ADDR(Module) | CAN_RXF0A_OFFSET(Node));
    VAR(uint8, AUTOMATIC) getIndex = (*rxf0s >> 8) & 0x3Fu;
    VAR(uint8, AUTOMATIC) loopCount;    
    P2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanFifoMsg = (volatile uint32*) (
        CAN_BASE_ADDR(Module) + CAN_RXFIFO0_START_ADDRESS + (getIndex * 16u)
    );

    if((*rxf0s & 0x7Fu) == 0u)
    {
        return E_NOT_OK; // No new message
    }

    *RxId = (*(CanFifoMsg + 0) >> 18) & 0x7FFu;
    *RxDlc = (*(CanFifoMsg + 1) >> 16) & 0x0Fu;
    switch(*RxDlc)
    {
        case 8: RxData[7] = (uint8)((*(CanFifoMsg + 3) >> 24) & 0xFFu);
        case 7: RxData[6] = (uint8)((*(CanFifoMsg + 3) >> 16) & 0xFFu);
        case 6: RxData[5] = (uint8)((*(CanFifoMsg + 3) >> 8) & 0xFFu);
        case 5: RxData[4] = (uint8)(*(CanFifoMsg + 3) & 0xFFu);
        case 4: RxData[3] = (uint8)((*(CanFifoMsg + 2) >> 24) & 0xFFu);
        case 3: RxData[2] = (uint8)((*(CanFifoMsg + 2) >> 16) & 0xFFu);
        case 2: RxData[1] = (uint8)((*(CanFifoMsg + 2) >> 8) & 0xFFu);
        case 1: RxData[0] = (uint8)(*(CanFifoMsg + 2) & 0xFFu);
        default: break;
    }
    *rxf0a = getIndex;

    return E_OK;
}


FUNC(Std_ReturnType, CAN_CODE) Can_LLD_MainFunction_Write
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer
)
{
    VAR(uint8, AUTOMATIC) Module = Controller->ControllerModule;
    VAR(uint8, AUTOMATIC) Node = Controller->ControllerNode;
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanTxbrp = (volatile uint32*)(CAN_BASE_ADDR(Module) | CAN_TXBRP_OFFSET(Node));
    CONSTP2VAR(volatile uint32, AUTOMATIC, CAN_VAR) CanTxbto = (volatile uint32*)(CAN_BASE_ADDR(Module)  | CAN_TXBTO_OFFSET(Node));

    if ((STD_OFF == (*CanTxbrp) & (1u << MessageBuffer->BufferOffset)) &&
        (STD_ON == (*CanTxbto & (1u << MessageBuffer->BufferOffset))))
    {
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

#define CAN_STOP_SEC_CODE
#include "MemMap.h"