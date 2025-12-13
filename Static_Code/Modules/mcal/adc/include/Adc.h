#ifndef ADC_H
#define ADC_H

/*==================================================================================================
* FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID                      0x0000
#define ADC_MODULE_ID                      123

#define ADC_AR_RELEASE_MAJOR_VERSION       4
#define ADC_AR_RELEASE_MINOR_VERSION       11
#define ADC_AR_RELEASE_REVISION_VERSION    0

#define ADC_SW_MAJOR_VERSION               1
#define ADC_SW_MINOR_VERSION               0
#define ADC_SW_PATCH_VERSION               0

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "Adc_Cfg.h"

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


/*==================================================================================================
* VERSION CHECKS
==================================================================================================*/
#if ((ADC_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (ADC_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (ADC_AR_RELEASE_REVISION_VERSION != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Adc.h and Std_Types.h are different"
#endif

#if(ADC_VENDOR_ID != ADC_VENDOR_ID_CFG)
    #error "Vendor IDs of Adc.h and Adc_Cfg.h are different"
#endif

#if((ADC_AR_RELEASE_MAJOR_VERSION != ADC_AR_RELEASE_MAJOR_VERSION_CFG) || \
    (ADC_AR_RELEASE_MINOR_VERSION != ADC_AR_RELEASE_MINOR_VERSION_CFG) || \
    (ADC_AR_RELEASE_REVISION_VERSION != ADC_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Adc.h and Adc_Cfg.h are different"
#endif

#if((ADC_SW_MAJOR_VERSION != ADC_SW_MAJOR_VERSION_CFG) || \
    (ADC_SW_MINOR_VERSION != ADC_SW_MINOR_VERSION_CFG) || \
    (ADC_SW_PATCH_VERSION != ADC_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Adc.h and Adc_Cfg.h are different"
#endif

#if(ADC_DEV_ERROR_DETECT == STD_ON)
    #if ((ADC_AR_RELEASE_MAJOR_VERSION != DET_AR_RELEASE_MAJOR_VERSION) || \
         (ADC_AR_RELEASE_MINOR_VERSION != DET_AR_RELEASE_MINOR_VERSION) || \
         (ADC_AR_RELEASE_REVISION_VERSION != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Adc.h and Det.h are different"
    #endif
#endif


/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/

#define ADC_INIT_ID                         0x00
#define ADC_DEINIT_ID                       0x01
#define ADC_STARTGROUPCONVERSION_ID         0x02
#define ADC_STOPGROUPCONVERSION_ID          0x03
#define ADC_READGROUP_ID                    0x04
#define ADC_ENABLEHARDWARETRIGGER_ID        0x05
#define ADC_DISABLEHARDWARETRIGGER_ID       0x06
#define ADC_ENABLEGROUPNOTIFICATION_ID      0x07
#define ADC_DISABLEGROUPNOTIFICATION_ID     0x08
#define ADC_GETGROUPSTATUS_ID               0x09
#define ADC_GETVERSIONINFO_ID               0x0A
#define ADC_GETSTREAMLASTPOINTER_ID         0x0B
#define ADC_SETUPRESULTBUFFER_ID            0x0C
#define ADC_SETPOWERSTATE_ID                0x10
#define ADC_GETCURRENTPOWERSTATE_ID         0x11
#define ADC_GETTARGETPOWERSTATE_ID          0x12
#define ADC_PREPAREPOWERSTATE_ID            0x13
#define ADC_MAIN_POWERTRANSITIONMANAGER_ID  0x14


#define ADC_E_UNINIT                        0x0A
#define ADC_E_ALREADY_INITIALIZED           0x0D
#define ADC_E_PARAM_POINTER                 0x14
#define ADC_E_PARAM_GROUP                   0x15
#define ADC_E_WRONG_CONV_MODE               0x16
#define ADC_E_WRONG_TRIGG_SRC               0x17
#define ADC_E_NOTIF_CAPABILITY              0x18
#define ADC_E_BUFFER_UNINIT                 0x19
#define ADC_E_POWER_STATE_NOT_SUPPORTED     0x1B
#define ADC_E_PERIPHERAL_NOT_PREPARED       0x1D


#define ADC_E_BUSY                          0x0B
#define ADC_E_IDLE                          0x0C
#define ADC_E_NOT_DISENGAGED                0x1A
#define ADC_E_TRANSITION_NOT_POSSIBLE       0x1C

/*==================================================================================================
* TYPE DEFINITIONS
==================================================================================================*/

typedef VAR(uint8, ADC_VAR) Adc_ChannelType;

typedef VAR(uint8, ADC_VAR) Adc_GroupType;

typedef VAR(uint16, ADC_VAR) Adc_ValueGroupType;

typedef VAR(uint8, ADC_VAR) Adc_PrescaleType;

typedef VAR(uint8, ADC_VAR) Adc_ConversionTimeType;

typedef VAR(uint8, ADC_VAR) Adc_SamplingTimeType;

typedef VAR(uint8, ADC_VAR) Adc_ResolutionType;

typedef enum
{
    ADC_IDLE              = 0x00,
    ADC_BUSY              = 0x01,
    ADC_COMPLETED         = 0x02,
    ADC_STREAM_COMPLETED  = 0x03
} Adc_StatusType;

typedef enum
{
    ADC_TRIGG_SRC_SW  = 0x00,
    ADC_TRIGG_SRC_HW  = 0x01
} Adc_TriggerSourceType;

typedef enum
{
    ADC_CONV_MODE_ONESHOT    = 0x00,
    ADC_CONV_MODE_CONTINUOUS = 0x01
} Adc_GroupConvModeType;


typedef VAR(uint8, ADC_VAR) Adc_GroupPriorityType;

typedef P2CONST(Adc_ChannelType, AUTOMATIC, ADC_APPL_CONST) Adc_GroupDefType;

typedef VAR(uint16, ADC_VAR) Adc_StreamNumSampleType;

typedef enum
{
    ADC_STREAM_BUFFER_LINEAR   = 0x00,
    ADC_STREAM_BUFFER_CIRCULAR = 0x01
} Adc_StreamBufferModeType;

typedef enum
{
    ADC_ACCESS_MODE_SINGLE    = 0x00,
    ADC_ACCESS_MODE_STREAMING = 0x01
} Adc_GroupAccessModeType;

typedef enum
{
    ADC_HW_TRIG_RISING_EDGE  = 0x00,
    ADC_HW_TRIG_FALLING_EDGE = 0x01,
    ADC_HW_TRIG_BOTH_EDGES   = 0x02
} Adc_HwTriggerSignalType;

typedef VAR(uint16, ADC_VAR) Adc_HwTriggerTimerType;

typedef enum
{
    ADC_GROUP_REPL_ABORT_RESTART  = 0x00,
    ADC_GROUP_REPL_SUSPEND_RESUME = 0x01
} Adc_GroupReplacementType;

typedef enum
{
    ADC_RANGE_UNDER_LOW     = 0x00,
    ADC_RANGE_BETWEEN       = 0x01,
    ADC_RANGE_OVER_HIGH     = 0x02,
    ADC_RANGE_ALWAYS        = 0x03,
    ADC_RANGE_NOT_UNDER_LOW = 0x04,
    ADC_RANGE_NOT_BETWEEN   = 0x05,
    ADC_RANGE_NOT_OVER_HIGH = 0x06
} Adc_ChannelRangeSelectType;

typedef VAR(uint8, ADC_VAR) Adc_PowerStateType;

typedef enum
{
    ADC_SERVICE_ACCEPTED       = 0,
    ADC_NOT_INIT               = 1,
    ADC_SEQUENCE_ERROR         = 2,
    ADC_HW_FAILURE             = 3,
    ADC_POWER_STATE_NOT_SUPP   = 4,
    ADC_TRANS_NOT_POSSIBLE     = 5
} Adc_PowerStateRequestResultType;


/* ========================================================================== */
/* Configuration Data Structures                                              */
/* ========================================================================== */

typedef struct 
{
    VAR(uint8, AUTOMATIC) HwChannelId; /* Group 0 ~ 7 => Channel 0 ~ 7 | Group 8 ~ 11 => Channel 0 ~ 15 */
    VAR(uint8, AUTOMATIC) HwQueueId; /* 0 ~ 2 */
    VAR(uint8, AUTOMATIC) HwResultRegId; /* 0 ~ 15 */
    VAR(Adc_GroupConvModeType, AUTOMATIC) ConversionMode;
} Adc_ChannelConfigType;

typedef struct 
{
    VAR(uint8, AUTOMATIC) HwGroupId; /* 0 ~ 11 */
    VAR(uint8, AUTOMATIC) NumChannels;
    P2CONST(Adc_ChannelConfigType, AUTOMATIC, ADC_APPL_CONST) ChannelConfigsPtr;
} Adc_GroupConfigType;

typedef struct
{
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupConfigsPtr;
    VAR(uint8, AUTOMATIC) NumGroups;
} Adc_ConfigType;


/* ==================================================================================================
* GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

extern CONST(Adc_ConfigType, ADC_CONST) Adc_Config;

#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"


/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/

#define ADC_START_SEC_CODE
#include "MemMap.h"

FUNC(void, ADC_CODE) Adc_Init
(
    P2CONST(Adc_ConfigType, AUTOMATIC, ADC_APPL_CONST) ConfigPtr
);

FUNC(Std_ReturnType, ADC_CODE) Adc_SetupResultBuffer
(
    VAR(Adc_GroupType, AUTOMATIC) Group,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
);

#if (ADC_DEINIT_API == STD_ON)
FUNC(void, ADC_CODE) Adc_DeInit(void);
#endif

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_StartGroupConversion
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_StopGroupConversion
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

#if (ADC_READ_GROUP_API == STD_ON)
FUNC(Std_ReturnType, ADC_CODE) Adc_ReadGroup
(
    VAR(Adc_GroupType, AUTOMATIC) Group,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
);
#endif

#if (ADC_HW_TRIGGER_API == STD_ON)
FUNC(void, ADC_CODE) Adc_EnableHardwareTrigger
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

#if (ADC_HW_TRIGGER_API == STD_ON)
FUNC(void, ADC_CODE) Adc_DisableHardwareTrigger
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

#if (ADC_GRP_NOTIF_CAPABILITY == STD_ON)
FUNC(void, ADC_CODE) Adc_EnableGroupNotification
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

#if (ADC_GRP_NOTIF_CAPABILITY == STD_ON)
FUNC(void, ADC_CODE) Adc_DisableGroupNotification
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);
#endif

FUNC(Adc_StatusType, ADC_CODE) Adc_GetGroupStatus
(
    VAR(Adc_GroupType, AUTOMATIC) Group
);

FUNC(Adc_StreamNumSampleType, ADC_CODE) Adc_GetStreamLastPointer
(
    VAR(Adc_GroupType, AUTOMATIC) Group,
    P2VAR(P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA), AUTOMATIC, ADC_APPL_DATA) PtrToSamplePtr
);

#if (ADC_VERSION_INFO_API == STD_ON)
FUNC(void, ADC_CODE) Adc_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, ADC_APPL_DATA) versioninfo
);
#endif


#if (ADC_LOW_POWER_STATES_SUPPORT == STD_ON)
FUNC(Std_ReturnType, ADC_CODE) Adc_SetPowerState
(
    P2VAR(Adc_PowerStateRequestResultType, AUTOMATIC, ADC_APPL_DATA) Result
);

FUNC(Std_ReturnType, ADC_CODE) Adc_GetCurrentPowerState
(
    P2VAR(Adc_PowerStateType, AUTOMATIC, ADC_APPL_DATA) CurrentPowerState,
    P2VAR(Adc_PowerStateRequestResultType, AUTOMATIC, ADC_APPL_DATA) Result
);

FUNC(Std_ReturnType, ADC_CODE) Adc_GetTargetPowerState
(
    P2VAR(Adc_PowerStateType, AUTOMATIC, ADC_APPL_DATA) TargetPowerState,
    P2VAR(Adc_PowerStateRequestResultType, AUTOMATIC, ADC_APPL_DATA) Result
);

FUNC(Std_ReturnType, ADC_CODE) Adc_PreparePowerState
(
    VAR(Adc_PowerStateType, AUTOMATIC) PowerState,
    P2VAR(Adc_PowerStateRequestResultType, AUTOMATIC, ADC_APPL_DATA) Result
);
#endif /* ADC_LOW_POWER_STATES_SUPPORT */

#define ADC_STOP_SEC_CODE
#include "MemMap.h"

#endif /* ADC_H */