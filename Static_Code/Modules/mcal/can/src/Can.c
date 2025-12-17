/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Can.h"
#include "Can_LLD.h"

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_VENDOR_ID_C                      0x0000
#define CAN_MODULE_ID_C                      80

#define CAN_AR_RELEASE_MAJOR_VERSION_C       4
#define CAN_AR_RELEASE_MINOR_VERSION_C       11
#define CAN_AR_RELEASE_REVISION_VERSION_C    0

#define CAN_SW_MAJOR_VERSION_C               1
#define CAN_SW_MINOR_VERSION_C               0
#define CAN_SW_PATCH_VERSION_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (CAN_VENDOR_ID_CFG != CAN_VENDOR_ID_C)
    #error "Can.c and Can_Cfg.h have different vendor ids"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_CFG    != CAN_AR_RELEASE_MAJOR_VERSION_C) || \
     (CAN_AR_RELEASE_MINOR_VERSION_CFG    != CAN_AR_RELEASE_MINOR_VERSION_C) || \
     (CAN_AR_RELEASE_REVISION_VERSION_CFG != CAN_AR_RELEASE_REVISION_VERSION_C))
    #error "AutoSar Version Numbers of Can.c and Can_Cfg.h are different"
#endif

#if ((CAN_SW_MAJOR_VERSION_CFG != CAN_SW_MAJOR_VERSION_C) || \
     (CAN_SW_MINOR_VERSION_CFG != CAN_SW_MINOR_VERSION_C) || \
     (CAN_SW_PATCH_VERSION_CFG != CAN_SW_PATCH_VERSION_C))
    #error "Software Version Numbers of Can.c and Can_Cfg.h are different"
#endif

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    #if ((CAN_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
         (CAN_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
         (CAN_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Can.c and Det.h are different"
    #endif
#endif

/*==================================================================================================
* LOCAL MACROS
==================================================================================================*/

#define CAN_MAX_BAUDRATE_CONFIGS   (2U)
#define CAN_BAUDRATE_500KBPS      (0U)
#define CAN_BAUDRATE_1MBPS      (1U)

/*==================================================================================================
* LOCAL TYPEDEFS
==================================================================================================*/

typedef struct
{
    VAR(uint8, TYPEDEF) SyncJumpWidth;
    VAR(uint16, TYPEDEF) Prescaler;
    VAR(uint8, TYPEDEF) TimeSegment1;
    VAR(uint8, TYPEDEF) TimeSegment2;
} Can_BaudrateConfigType;


typedef enum
{
    CAN_UNINIT = 0U,
    CAN_READY
} Can_StatusType;


typedef enum
{
    CAN_TX_COMPLETED = 0U,
    CAN_TX_REQUESTED,
} Can_TxMbStateType;

/*==================================================================================================
* LOCAL VARIABLES
==================================================================================================*/
#define CAN_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

static VAR(Can_StatusType, CAN_VAR) Can_DriverStatus = CAN_UNINIT;
static P2CONST(Can_ConfigType, CAN_VAR, CAN_APPL_CONST) Can_ConfigPtr = NULL_PTR;
static VAR(Can_TxMbStateType, CAN_VAR) Can_TxMbState[CAN_MAXOBJCOUNT] = {CAN_TX_COMPLETED};
static VAR(sint8, CAN_VAR) Can_DisableCount[CAN_MAXCONTROLLERCOUNT] = {0U};

#define CAN_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*==================================================================================================
* FUNCTIONS DEFINITION
==================================================================================================*/

#define CAN_START_SEC_CODE
#include "MemMap.h"

/* @implements SWS_Can_00223 */
FUNC(void, CAN_CODE) Can_Init
(
    CONSTP2CONST(Can_ConfigType, AUTOMATIC, CAN_APPL_CONST) Config
)
{
    VAR(uint8, AUTOMATIC) controllerId;
    VAR(uint8, AUTOMATIC) Module;
    VAR(uint8, AUTOMATIC) Node;
    VAR(uint8, AUTOMATIC) i;

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* @implements SWS_Can_00174 */
    if (CAN_UNINIT != Can_DriverStatus)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_INIT_ID, CAN_E_TRANSITION);
        return;
    }
#endif /* CAN_DEV_ERROR_DETECT == STD_ON */
    Can_ConfigPtr = Config;
    for(i = 0; i < Can_ConfigPtr->Can_ControllersConfigured; i++)
    {
        Can_LLD_ControllerInit(&Can_ConfigPtr->ControllerConfigsPtr[i]);
    }

    for(i = 0; i < Can_ConfigPtr->ObjConfigContainer.ObjectConfigCount; i++)
    {
        if(CAN_TRANSMIT == Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[i].ObjType)
        {
            controllerId = Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[i].ControllerId;
            Module = Can_ConfigPtr->ControllerConfigsPtr[controllerId].ControllerModule;
            Node = Can_ConfigPtr->ControllerConfigsPtr[controllerId].ControllerNode;
            Can_LLD_AddTransceiverBuffer(Module, Node);
        }
        else if(CAN_RECEIVE_BUFFER == Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[i].ObjType)
        {
            controllerId = Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[i].ControllerId;
            Module = Can_ConfigPtr->ControllerConfigsPtr[controllerId].ControllerModule;
            Node = Can_ConfigPtr->ControllerConfigsPtr[controllerId].ControllerNode;
            Can_LLD_SetRxBuffer(Module, Node, &Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[i]);
        }
    }
    
    Can_DriverStatus = CAN_READY;
}


#if (CAN_VERSION_INFO_API == STD_ON)
/* @implements SWS_Can_00224 */
FUNC(void, CAN_CODE) Can_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, CAN_APPL_DATA) versioninfo
)
{
    /* @implements SWS_Can_00177 */
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_GETVERSIONINFO_ID, CAN_E_PARAM_POINTER);
        return;
    }
#endif /* CAN_DEV_ERROR_DETECT == STD_ON */

    versioninfo->vendorID = (uint16)CAN_VENDOR_ID_C;
    versioninfo->moduleID = (uint16)CAN_MODULE_ID_C;
    versioninfo->sw_major_version = (uint8)CAN_SW_MAJOR_VERSION_C;
    versioninfo->sw_minor_version = (uint8)CAN_SW_MINOR_VERSION_C;
    versioninfo->sw_patch_version = (uint8)CAN_SW_PATCH_VERSION_C;
}
#endif


/* @implements SWS_CAN_00491 */
#if (CAN_SET_BAUDRATE_API == STD_ON)
FUNC(Std_ReturnType, CAN_CODE) Can_SetBaudrate
(
    VAR(uint8, AUTOMATIC) Controller,
    VAR(uint16, AUTOMATIC) BaudRateConfigID
)
{
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* @implements SWS_Can_00492 */
    if (CAN_UNINIT == Can_DriverStatus)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_SETBAUDRATE_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }

    /* @implements SWS_Can_00493 */
    if (BaudRateConfigID >= CAN_CFGSET_MAX_BAUDRATE)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_SETBAUDRATE_ID, CAN_E_PARAM_BAUDRATE);
        return E_NOT_OK;
    }

    /* @implements SWS_Can_00494 */
    if (Controller >= CAN_MAXCONTROLLERCOUNT)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_SETBAUDRATE_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }
#endif
    Can_LLD_SetBaudrate(&Can_ConfigPtr->ControllerConfigsPtr[Controller], BaudRateConfigID);
    return E_OK;
}
#endif

/* @implements SWS_Can_00231 */
FUNC(void, CAN_CODE) Can_DisableControllerInterrupts
(
    VAR(uint8, AUTOMATIC) Controller
)
{
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* @implements SWS_Can_00205 */
    if (CAN_UNINIT == Can_DriverStatus)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_DISABLECONTROLLERINTERRUPTS_ID, CAN_E_UNINIT);
        return;
    }

    /* @implements SWS_Can_00206 */
    if (Controller >= CAN_MAXCONTROLLERCOUNT)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_DISABLECONTROLLERINTERRUPTS_ID, CAN_E_PARAM_CONTROLLER);
        return;
    }
#endif
    /* @implements SWS_Can_00202 */
    Can_DisableCount[Controller]++;
    if(1U == Can_DisableCount[Controller])
    {
        CONST(uint8, AUTOMATIC) Module = Can_ConfigPtr->ControllerConfigsPtr[Controller].ControllerModule;
        CONST(uint8, AUTOMATIC) Node = Can_ConfigPtr->ControllerConfigsPtr[Controller].ControllerNode;
        
        Can_LLD_DisableInterrupts(Module, Node);
    }
}


/* @implements SWS_Can_00232 */
FUNC(void, CAN_CODE) Can_EnableControllerInterrupts
(
    VAR(uint8, AUTOMATIC) Controller
)
{
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* @implements SWS_Can_00209 */
    if (CAN_UNINIT == Can_DriverStatus)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_ENABLECONTROLLERINTERRUPTS_ID, CAN_E_UNINIT);
        return;
    }

    /* @implements SWS_Can_00210 */
    if (Controller >= CAN_MAXCONTROLLERCOUNT)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_ENABLECONTROLLERINTERRUPTS_ID, CAN_E_PARAM_CONTROLLER);
        return;
    }
#endif
    /* @implements SWS_Can_00208 */
    if(Can_DisableCount[Controller] > 0U)
    {
        Can_DisableCount[Controller]--;

        /* @implements SWS_Can_00202 */
        if(0U == Can_DisableCount[Controller])
        {
            CONST(uint8, AUTOMATIC) Module = Can_ConfigPtr->ControllerConfigsPtr[Controller].ControllerModule;
            CONST(uint8, AUTOMATIC) Node = Can_ConfigPtr->ControllerConfigsPtr[Controller].ControllerNode;

            if(CAN_POLLING != Can_ConfigPtr->ControllerConfigsPtr[Controller].RxBufferProcessingGroup)
            {
                Can_LLD_SetRxBufferInterrupt(Module, Node, Can_ConfigPtr->ControllerConfigsPtr[Controller].RxBufferProcessingGroup);
            }
            if(CAN_POLLING != Can_ConfigPtr->ControllerConfigsPtr[Controller].TxProcessingGroup)
            {
                Can_LLD_SetTxBufferInterrupt(Module, Node, Can_ConfigPtr->ControllerConfigsPtr[Controller].TxProcessingGroup);
            }
        }
    }
}

/* @implements SWS_Can_00233 */
FUNC(Std_ReturnType, CAN_CODE) Can_Write
(
    VAR(Can_HwHandleType, AUTOMATIC) Hth,
    P2CONST(Can_PduType, AUTOMATIC, CAN_APPL_CONST) PduInfo
)
{
    VAR(uint8, AUTOMATIC) ctrlRef;
    VAR(Std_ReturnType, AUTOMATIC) retVal = E_NOT_OK;
#if (CAN_DEV_ERROR_DETECT == STD_ON)
    /* @implements SWS_Can_00216 */
    if (CAN_UNINIT == Can_DriverStatus)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_WRITE_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }
    /* @implements SWS_Can_00217 */
    if (Hth >= CAN_MAXOBJCOUNT)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_WRITE_ID, CAN_E_PARAM_HANDLE);
        return E_NOT_OK;
    }

    /* @implements SWS_Can_00219 */
    if (NULL_PTR == PduInfo)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_WRITE_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    /* @implements SWS_Can_00218 */
    if(PduInfo -> length > 8)
    {
        Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE,
                        CAN_WRITE_ID, CAN_E_PARAM_DATA_LENGTH);
        return E_NOT_OK;
    }

    // /* @implements SWS_Can_00505 */
    // if(FALSE == Can_ConfigPtr->CanHardwareObjectConfig[Hth].CanTriggerTransmitEnable && PduInfo->sdu == NULL_PTR)
    // {
    //     Det_ReportError(CAN_MODULE_ID_C, CAN_INSTANCE_ID,
    //                     CAN_WRITE_ID, CAN_E_PARAM_POINTER);
    //     return E_NOT_OK;
    // }
#endif
    ctrlRef = Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[Hth].ControllerId;

    retVal = Can_LLD_Write(&Can_ConfigPtr->ControllerConfigsPtr[ctrlRef],
        &Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[Hth], 
    PduInfo);
    if(E_OK == retVal)
    {
        Can_TxMbState[Hth] = CAN_TX_REQUESTED;
    }
    return retVal;
}


FUNC(void, CAN_CODE) Can_MainFunction_Read(void)
{
    VAR(uint8, AUTOMATIC) ctrlRef;
    VAR(Can_HwHandleType, AUTOMATIC) canMbHrh;
    VAR(Can_HwType, AUTOMATIC) MailBox;
    VAR(PduInfoType, AUTOMATIC) PduInfo;
    VAR(uint8, AUTOMATIC) SduData[8];

    for(canMbHrh = 0; canMbHrh < Can_ConfigPtr->ObjConfigContainer.ObjectConfigCount; canMbHrh++)
    {
        ctrlRef = Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[canMbHrh].ControllerId;
        /* RxBuffer */
        if(CAN_POLLING == Can_ConfigPtr->ControllerConfigsPtr[ctrlRef].RxBufferProcessingGroup
        && CAN_RECEIVE_BUFFER == Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[canMbHrh].ObjType
        && E_OK == Can_LLD_ReadBuffer(
                &Can_ConfigPtr->ControllerConfigsPtr[ctrlRef],
                &Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[canMbHrh],
                &MailBox.CanId,
                &PduInfo.SduLength,
                SduData
        ))
        {
            MailBox.Hoh = canMbHrh;
            MailBox.ControllerId = ctrlRef;
            PduInfo.SduDataPtr = SduData;
            // CanIf_RxIndication(&MailBox, &PduInfo);
        }

        /* RxFIFO */
        else if(CAN_POLLING == Can_ConfigPtr->ControllerConfigsPtr[ctrlRef].RxBufferProcessingGroup
        &&  CAN_RECEIVE_FIFO0 == Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[canMbHrh].ObjType)
        {
            while(E_OK == Can_LLD_ReadFifo(
                &Can_ConfigPtr->ControllerConfigsPtr[ctrlRef],
                &MailBox.CanId,
                &PduInfo.SduLength,
                SduData
            ))
            {
                /* ID check? */
                MailBox.Hoh = canMbHrh;
                MailBox.ControllerId = ctrlRef;
                PduInfo.SduDataPtr = SduData;
                // CanIf_RxIndication(&MailBox, &PduInfo);
            }
        }
    }
}


FUNC(void, CAN_CODE) Can_MainFunction_Write(void)
{
    VAR(uint8, AUTOMATIC) ctrlRef;
    VAR(Can_HwHandleType, AUTOMATIC) hth;

    for(hth = 0; hth < Can_ConfigPtr->ObjConfigContainer.ObjectConfigCount; hth++)
    {
        ctrlRef = Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[hth].ControllerId;
        if(CAN_POLLING == Can_ConfigPtr->ControllerConfigsPtr[ctrlRef].TxProcessingGroup
             && CAN_TX_REQUESTED == Can_TxMbState[hth])
        {
            if(Can_LLD_MainFunction_Write(
                &Can_ConfigPtr->ControllerConfigsPtr[ctrlRef],
                &Can_ConfigPtr->ObjConfigContainer.ObjectConfigsPtr[hth]
            ))
            {
                // CanIf_TxConfirmation();
            }
            Can_TxMbState[hth] = CAN_TX_COMPLETED;
        }
    }
}




#define CAN_STOP_SEC_CODE
#include "MemMap.h"