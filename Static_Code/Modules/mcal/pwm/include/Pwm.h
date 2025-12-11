#ifndef PWM_H
#define PWM_H

/*==================================================================================================
*                                    FILE VERSION INFORMATION
==================================================================================================*/

#define PWM_VENDOR_ID                      0x0000
#define PWM_MODULE_ID                      121

#define PWM_AR_RELEASE_MAJOR_VERSION       4
#define PWM_AR_RELEASE_MINOR_VERSION       11
#define PWM_AR_RELEASE_REVISION_VERSION    0

#define PWM_SW_MAJOR_VERSION               1
#define PWM_SW_MINOR_VERSION               0
#define PWM_SW_PATCH_VERSION               0

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "Pwm_Cfg.h"

#if (PWM_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


/*==================================================================================================
*                              VERSION CHECKS
==================================================================================================*/
#if ((PWM_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.h and Std_Types.h are different"
#endif


#if(PWM_VENDOR_ID != PWM_VENDOR_ID_CFG)
    #error "Vendor IDs of Pwm.h and Pwm_Cfg.h are different"
#endif

#if((PWM_AR_RELEASE_MAJOR_VERSION != PWM_AR_RELEASE_MAJOR_VERSION_CFG) || \
    (PWM_AR_RELEASE_MINOR_VERSION != PWM_AR_RELEASE_MINOR_VERSION_CFG) || \
    (PWM_AR_RELEASE_REVISION_VERSION != PWM_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Pwm.h and Pwm_Cfg.h are different"
#endif

#if((PWM_SW_MAJOR_VERSION != PWM_SW_MAJOR_VERSION_CFG) || \
    (PWM_SW_MINOR_VERSION != PWM_SW_MINOR_VERSION_CFG) || \
    (PWM_SW_PATCH_VERSION != PWM_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Pwm.h and Pwm_Cfg.h are different"
#endif

#if(PWM_DEV_ERROR_DETECT == STD_ON)
    #if ((PWM_AR_RELEASE_MAJOR_VERSION != DET_AR_RELEASE_MAJOR_VERSION) || \
         (PWM_AR_RELEASE_MINOR_VERSION != DET_AR_RELEASE_MINOR_VERSION) || \
         (PWM_AR_RELEASE_REVISION_VERSION != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Pwm.h and Det.h are different"
    #endif
#endif


/*==================================================================================================
*                                         DEFINES AND MACROS
==================================================================================================*/
#define PWM_INSTANCE_ID                (uint8)0x0

/* Service IDs */
#define PWM_INIT_ID                     ((uint8)0x00)



/* Error Codes */
#define PWM_E_INIT_FAILED 0x10 // API Pwm_Init service called with wrong parameter 
#define PWM_E_UNINIT 0x11 // API service used without module initialization 
#define PWM_E_PARAM_CHANNEL 0x12 // API service used with an invalid channel Identifier
#define PWM_E_PERIOD_UNCHANGEABLE 0x13 // Usage of unauthorized PWM service on PWM channel configured a fixed period
#define PWM_E_ALREADY_INITIALIZED 0x14 // API Pwm_Init service called while the PWM driver has already been initialised
#define PWM_E_PARAM_POINTER 0x15 // API Pwm_GetVersionInfo is called with a NULL parameter.
#define PWM_E_POWER_STATE_NOT_SUPPORTED 0x17 // The requested power state is not supported by the PWM module.
#define PWM_E_TRANSITION_NOT_POSSIBLE 0x18 // The requested power state is not reachable from the current one
#define PWM_E_PERIPHERAL_NOT_PREPARED 0x19 // API Pwm_SetPowerState has been called without having called the API Pwm_PreparePowerState before.


/*==================================================================================================
*                                          TYPE DEFINITIONS
==================================================================================================*/

typedef uint8 Pwm_ChannelType;
typedef uint32 Pwm_PeriodType;

typedef enum
{
    PWM_HIGH = 0x00, /* The PWM channel is in high state */
    PWM_LOW  = 0x01  /* The PWM channel is in low state */
} Pwm_OutputStateType;

typedef enum
{
    PWM_RISING_EDGE  = 0x00,
    PWM_FALLING_EDGE = 0x01,
    PWM_BOTH_EDGES   = 0x02
} Pwm_EdgeNotificationType;

typedef enum
{
    PWM_VARIABLE_PERIOD     = 0x00, /* Duty and Period can be changed */
    PWM_FIXED_PERIOD        = 0x01, /* Only Duty can be changed */
    PWM_FIXED_PERIOD_SHIFTED= 0x02  /* Fixed shifted period */
} Pwm_ChannelClassType;

typedef struct 
{
    uint8  AtomModuleNo; 
    uint8  AtomChannelNo; 

    uint8   SourceClk;
    uint32  SourceClockDivider;
    uint8   CmuClk;
    
    Pwm_PeriodType       DefaultPeriod;
    uint16               DefaultDutyCycle; /* 0x0000 ~ 0x8000 */
    Pwm_OutputStateType  Polarity;         /* Start Polarity */
    Pwm_OutputStateType  IdleState;        /* State after DeInit */
    Pwm_ChannelClassType ChannelClass;

    uint8 Tout;
    uint8 ToutValue;
} Pwm_ChannelConfigType;

typedef struct
{
    CONST(Pwm_ChannelType,       PWM_CONST)   ChannelCount;
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr;
} Pwm_ConfigType;


/* ==================================================================================================
*                                      GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern CONST(Pwm_ConfigType, PWM_CONST) PwmConfigSet;


/*==================================================================================================
*                                      FUNCTION PROTOTYPES
==================================================================================================*/

#define PWM_START_SEC_CODE
#include "MemMap.h"


FUNC(void, PWM_CODE) Pwm_Init
(
    CONSTP2CONST(Pwm_ConfigType, AUTOMATIC, PWM_APPL_CONST) ConfigPtr
);


#if (PWM_DE_INIT_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_DeInit(void);
#endif

#if (PWM_SET_DUTY_CYCLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetDutyCycle
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber,
    VAR(uint16, AUTOMATIC) DutyCycle
);
#endif

#if (PWM_SET_PERIOD_AND_DUTY_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetPeriodAndDuty
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber,
    VAR(Pwm_PeriodType, AUTOMATIC) Period,
    VAR(uint16, AUTOMATIC) DutyCycle
);
#endif

#if (PWM_SET_OUTPUT_TO_IDLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetOutputToIdle
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber
);
#endif

#if (PWM_GET_OUTPUT_STATE_API == STD_ON)
FUNC(Pwm_OutputStateType, PWM_CODE) Pwm_GetOutputState
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber
);
#endif

#if (PWM_VERSION_INFO_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, PWM_APPL_DATA) versioninfo
);
#endif

#if (PWM_NOTIFICATION_SUPPORTED == STD_ON)
FUNC(void, PWM_CODE) Pwm_DisableNotification
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber
);
FUNC(void, PWM_CODE) Pwm_EnableNotification
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber,
    VAR(Pwm_EdgeNotificationType, AUTOMATIC) Notification
);
#endif

#define PWM_STOP_SEC_CODE
#include "MemMap.h"

#endif /* PWM_H */