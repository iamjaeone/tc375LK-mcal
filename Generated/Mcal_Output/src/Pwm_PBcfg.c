/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Pwm.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PWM_VENDOR_ID_PBCFG_C                      0x0000
#define PWM_MODULE_ID_PBCFG_C                      121

#define PWM_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define PWM_AR_RELEASE_MINOR_VERSION_PBCFG_C       11
#define PWM_AR_RELEASE_REVISION_VERSION_PBCFG_C    0

#define PWM_SW_MAJOR_VERSION_PBCFG_C               1
#define PWM_SW_MINOR_VERSION_PBCFG_C               0
#define PWM_SW_PATCH_VERSION_PBCFG_C               0
/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (PWM_VENDOR_ID_PBCFG_C != PWM_VENDOR_ID)
    #error "Pwm_PBcfg.c and Pwm.h have different vendor ids"
#endif

#if ((PWM_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION_PBCFG_C    != PWM_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION_PBCFG_C != PWM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm_PBcfg.c and Pwm.h are different"
#endif

#if ((PWM_SW_MAJOR_VERSION_PBCFG_C != PWM_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION_PBCFG_C != PWM_SW_MINOR_VERSION) || \
     (PWM_SW_PATCH_VERSION_PBCFG_C != PWM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm_PBcfg.c and Pwm.h are different"
#endif

/*==================================================================================================
* GLOBAL VARIABLES
==================================================================================================*/

#define PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

CONST(Pwm_ChannelConfigType, PWM_CONST) PwmChannelConfig[PWM_NUMBER_OF_CHANNELS] =
{
    {
        .AtomModuleNo        = 1u,
        .AtomChannelNo       = 5u,
        .SourceClk           = 0u,
        .SourceClockDivider  = 100u,
        .CmuClk              = 0u,
        .DefaultPeriod       = 500u,
        .DefaultDutyCycle    = 0x800u,
        .Polarity            = PWM_LOW,
        .IdleState           = PWM_HIGH,
        .ChannelClass        = PWM_VARIABLE_PERIOD,

        .Tout                = 15u,
        .ToutValue           = 3u
    }
};

CONST(Pwm_ConfigType, PWM_CONST) PwmConfigSet =
{
    .ChannelCount   = PWM_NUMBER_OF_CHANNELS,
    .ChannelsPtr = &PwmChannelConfig[0]
};

#define PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"