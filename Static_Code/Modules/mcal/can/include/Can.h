#ifndef CAN_H
#define CAN_H

/*==================================================================================================
* FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_VENDOR_ID                       0x0000
#define CAN_MODULE_ID                       80

#define CAN_AR_RELEASE_MAJOR_VERSION        4
#define CAN_AR_RELEASE_MINOR_VERSION        11
#define CAN_AR_RELEASE_REVISION_VERSION     0

#define CAN_SW_MAJOR_VERSION                1
#define CAN_SW_MINOR_VERSION                0
#define CAN_SW_PATCH_VERSION                0



/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "Can_GeneralTypes.h"
#include "Can_Cfg.h"

#if (CAN_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


/*==================================================================================================
* VERSION CHECKS
==================================================================================================*/
#if ((CAN_AR_RELEASE_MAJOR_VERSION_CFG != CAN_GENERAL_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_CFG != CAN_GENERAL_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_CFG != CAN_GENERAL_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can.h and Can_GeneralTypes.h are different"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_CFG != CAN_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CAN_AR_RELEASE_MINOR_VERSION_CFG != CAN_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CAN_AR_RELEASE_REVISION_VERSION_CFG != CAN_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Can.h and Can_Cfg.h are different"
#endif

/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/

/* Service IDs */
#define CAN_INIT_ID                         ((uint8)0x00)
#define CAN_MAINFUNCTION_WRITE_ID           ((uint8)0x01)
#define CAN_SETCONTROLLERMODE_ID            ((uint8)0x03)
#define CAN_DISABLECONTROLLERINTERRUPTS_ID  ((uint8)0x04)
#define CAN_ENABLECONTROLLERINTERRUPTS_ID   ((uint8)0x05)
#define CAN_WRITE_ID                        ((uint8)0x06)
#define CAN_GETVERSIONINFO_ID               ((uint8)0x07)
#define CAN_MAINFUNCTION_READ_ID            ((uint8)0x08)
#define CAN_MAINFUNCTION_BUSOFF_ID          ((uint8)0x09)
#define CAN_MAINFUNCTION_WAKEUP_ID          ((uint8)0x0A)
#define CAN_CHECKWAKEUP_ID                  ((uint8)0x0B)
#define CAN_MAINFUNCTION_MODE_ID            ((uint8)0x0C)
#define CAN_SETBAUDRATE_ID                  ((uint8)0x0F)
#define CAN_DEINIT_ID                       ((uint8)0x10)
#define CAN_GETCONTROLLERERRORSTATE_ID      ((uint8)0x11)
#define CAN_GETCONTROLLERMODE_ID            ((uint8)0x12)

/* Error Codes */
#define CAN_E_PARAM_POINTER                 ((uint8)0x01)
#define CAN_E_PARAM_HANDLE                  ((uint8)0x02)
#define CAN_E_PARAM_DATA_LENGTH             ((uint8)0x03)
#define CAN_E_PARAM_CONTROLLER              ((uint8)0x04)
#define CAN_E_UNINIT                        ((uint8)0x05)
#define CAN_E_TRANSITION                    ((uint8)0x06)
#define CAN_E_PARAM_BAUDRATE                ((uint8)0x07)
#define CAN_E_INIT_FAILED                   ((uint8)0x09)
#define CAN_E_DATALOST                      ((uint8)0x01)


#define CAN_FILTER_NOT_USED         ((Can_IdType)0xFFFFFFFFu)
#define CAN_USE_FIFO0               ((uint8) 0xFFu)
#define CAN_POLLING                 ((uint8) 0xFFu)

/*==================================================================================================
* TYPE DEFINITIONS
==================================================================================================*/

typedef enum
{
    CAN_RX_FIFO_BLOCKING = 0U,
    CAN_RX_FIFO_OVERWRITE = 1U
} Can_RxFifoModeType;

typedef enum
{
    CAN_RECEIVE_BUFFER = 0U,
    CAN_RECEIVE_FIFO0,
    CAN_TRANSMIT
} Can_ObjType;



typedef struct
{
    CONST(uint32, CAN_CONST) ControlRegister;
    CONST(uint16, CAN_CONST) ControllerBaudRate;
} Can_ControllerBaudrateConfigType;


typedef struct
{
    CONST(Can_RxFifoModeType, CAN_CONST) RxFifoMode;
    VAR(Can_IdType, CAN_VAR) FilterId1;
    VAR(Can_IdType, CAN_VAR) FilterId2;
} Can_RxFifoConfigType;

typedef struct
{
    CONST(uint8, CAN_CONST) ControllerId;
    CONST(uint8, CAN_CONST) ControllerModule;
    CONST(uint8, CAN_CONST) ControllerNode;
    CONST(uint8, CAN_CONST) ControllerRxSel;
    CONST(uint8, CAN_CONST) DefaultBaudRateIndex;
    CONSTP2CONST(Can_ControllerBaudrateConfigType, CAN_CONST, CAN_APPL_CONST) ControllerBaudrateConfigsPtr;
    CONST(Can_RxFifoConfigType, CAN_CONST) RxFifo0Config;
    CONST(uint8, CAN_CONST) RxBufferProcessingGroup;
    CONST(uint8, CAN_CONST) TxProcessingGroup;
} Can_ControllerDescriptorType;


typedef struct
{
    CONST(uint32, CAN_CONST) HWObjID;
    CONST(uint8, CAN_CONST) ControllerId;
    VAR(Can_ObjType, CAN_VAR) ObjType;
    CONST(uint8, CAN_CONST) BufferOffset;
    VAR(Can_IdType, CAN_VAR) CanId;
} Can_ObjectConfigType;


typedef struct
{
    CONSTP2CONST(Can_ObjectConfigType, CAN_CONST, CAN_APPL_CONST) ObjectConfigsPtr;
    CONST(Can_HwHandleType, CAN_CONST) ObjectConfigCount;
} Can_ObjConfigContainerType;

typedef struct
{
    VAR(uint8, CAN_VAR) Can_ControllersConfigured;
    CONSTP2CONST(Can_ControllerDescriptorType, CAN_CONST, CAN_APPL_CONST) ControllerConfigsPtr;
    CONST(Can_ObjConfigContainerType, CAN_CONST) ObjConfigContainer;
} Can_ConfigType;


/*==================================================================================================
* GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern CONST(Can_ConfigType, CAN_CONST) CanConfigSet;


/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/

#define CAN_START_SEC_CODE
#include "MemMap.h"


FUNC(void, CAN_CODE) Can_Init
(
    CONSTP2CONST(Can_ConfigType, AUTOMATIC, CAN_APPL_CONST) Config
);



#if (CAN_VERSION_INFO_API == STD_ON)
FUNC(void, CAN_CODE) Can_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, CAN_APPL_DATA) versioninfo
);
#endif



#if (CAN_SET_BAUDRATE_API == STD_ON)
FUNC(Std_ReturnType, CAN_CODE) Can_SetBaudrate
(
    VAR(uint8, AUTOMATIC) Controller,
    VAR(uint16, AUTOMATIC) BaudRateConfigID
);
#endif


FUNC(void, CAN_CODE) Can_DisableControllerInterrupts
(
    VAR(uint8, AUTOMATIC) Controller
);

FUNC(void, CAN_CODE) Can_EnableControllerInterrupts
(
    VAR(uint8, AUTOMATIC) Controller
);


FUNC(Std_ReturnType, CAN_CODE) Can_Write
(
    VAR(Can_HwHandleType, AUTOMATIC) Hth,
    P2CONST(Can_PduType, AUTOMATIC, CAN_APPL_CONST) PduInfo
);

FUNC(void, CAN_CODE) Can_MainFunction_Write(void);
FUNC(void, CAN_CODE) Can_MainFunction_Read(void);
FUNC(void, CAN_CODE) Can_MainFunction_BusOff(void);
FUNC(void, CAN_CODE) Can_MainFunction_Wakeup(void);
FUNC(void, CAN_CODE) Can_MainFunction_Mode(void);

FUNC(Std_ReturnType, CAN_CODE) Can_CheckWakeup
(
    VAR(uint8, AUTOMATIC) Controller
);

FUNC(Std_ReturnType, CAN_CODE) Can_GetControllerErrorState
(
    VAR(uint8, AUTOMATIC) ControllerId,
    P2VAR(Can_ErrorStateType, AUTOMATIC, CAN_APPL_DATA) ErrorStatePtr
);

FUNC(Std_ReturnType, CAN_CODE) Can_GetControllerMode
(
    VAR(uint8, AUTOMATIC) Controller,
    P2VAR(Can_ControllerStateType, AUTOMATIC, CAN_APPL_DATA) ControllerModePtr
);

#define CAN_STOP_SEC_CODE
#include "MemMap.h"

#endif /* CAN_H */