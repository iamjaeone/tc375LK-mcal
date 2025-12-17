#ifndef CAN_LLD_H
#define CAN_LLD_H

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Can.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define CAN_VENDOR_ID_LLD                      0x0000
#define CAN_MODULE_ID_LLD                      80 /* AUTOSAR CAN Module ID */

#define CAN_AR_RELEASE_MAJOR_VERSION_LLD       4
#define CAN_AR_RELEASE_MINOR_VERSION_LLD       11
#define CAN_AR_RELEASE_REVISION_VERSION_LLD    0

#define CAN_SW_MAJOR_VERSION_LLD               1
#define CAN_SW_MINOR_VERSION_LLD               0
#define CAN_SW_PATCH_VERSION_LLD               0


/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if (CAN_VENDOR_ID_LLD != CAN_VENDOR_ID)
    #error "Can_LLD.h and Can.h have different vendor ids"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_LLD    != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_LLD    != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_LLD != CAN_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can_LLD.h and Can.h are different"
#endif

#if ((CAN_SW_MAJOR_VERSION_LLD != CAN_SW_MAJOR_VERSION) || \
     (CAN_SW_MINOR_VERSION_LLD != CAN_SW_MINOR_VERSION) || \
     (CAN_SW_PATCH_VERSION_LLD != CAN_SW_PATCH_VERSION))
    #error "Software Version Numbers of Can_LLD.h and Can.h are different"
#endif


/*==================================================================================================
* CONSTANTS
==================================================================================================*/

/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
* ENUMS
==================================================================================================*/

/*==================================================================================================
* STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
* GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/
#define CAN_START_SEC_CODE
#include "MemMap.h"


FUNC(Std_ReturnType, CAN_CODE) Can_LLD_SetBaudrate
(
    P2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    VAR(uint16, AUTOMATIC) BaudRateConfigID
);

FUNC(void, CAN_CODE) Can_LLD_AddTransceiverBuffer
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node
);

FUNC(void, CAN_CODE) Can_LLD_SetRxBuffer
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer
);

FUNC(void, CAN_CODE) Can_LLD_SetRxBufferInterrupt
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    VAR(uint8, AUTOMATIC) InterruptGroup
);

FUNC(void, CAN_CODE) Can_LLD_SetTxBufferInterrupt
(
    VAR(uint8, AUTOMATIC) Module, 
    VAR(uint8, AUTOMATIC) Node,
    VAR(uint8, AUTOMATIC) InterruptGroup
);

FUNC(void, CAN_CODE) Can_LLD_DisableInterrupts
(
    VAR(uint8, AUTOMATIC) Module,
    VAR(uint8, AUTOMATIC) Node
);

FUNC(void, CAN_CODE) Can_LLD_ControllerInit
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller
);
FUNC(Std_ReturnType, CAN_CODE) Can_LLD_Write
(
    P2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    P2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer,
    P2CONST(Can_PduType, AUTOMATIC, CAN_APPL_CONST) PduInfo
);
FUNC(Std_ReturnType, CAN_CODE) Can_LLD_ReadBuffer
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer,
    P2VAR(Can_IdType, AUTOMATIC, CAN_APPL_DATA) RxId,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxDlc,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxData
);

FUNC(Std_ReturnType, CAN_CODE) Can_LLD_ReadFifo
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    P2VAR(Can_IdType, AUTOMATIC, CAN_APPL_DATA) RxId,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxDlc,
    P2VAR(uint8, AUTOMATIC, CAN_APPL_DATA) RxData
);

FUNC(Std_ReturnType, CAN_CODE) Can_LLD_MainFunction_Write
(
    CONSTP2CONST(Can_ControllerDescriptorType, AUTOMATIC, CAN_APPL_CONST) Controller,
    CONSTP2CONST(Can_ObjectConfigType, AUTOMATIC, CAN_APPL_CONST) MessageBuffer
);


#define CAN_STOP_SEC_CODE
#include "MemMap.h"

#endif /* CAN_LLD_H */