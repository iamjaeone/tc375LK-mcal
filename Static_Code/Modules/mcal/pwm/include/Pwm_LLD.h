#ifndef PWM_LLD_H
#define PWM_LLD_H

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Pwm.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PWM_VENDOR_ID_LLD                      0x0000
#define PWM_MODULE_ID_LLD                      121 /* AUTOSAR PWM Module ID */

#define PWM_AR_RELEASE_MAJOR_VERSION_LLD       4
#define PWM_AR_RELEASE_MINOR_VERSION_LLD       11
#define PWM_AR_RELEASE_REVISION_VERSION_LLD    0

#define PWM_SW_MAJOR_VERSION_LLD               1
#define PWM_SW_MINOR_VERSION_LLD               0
#define PWM_SW_PATCH_VERSION_LLD               0


/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if (PWM_VENDOR_ID_LLD != PWM_VENDOR_ID)
    #error "Pwm_LLD.h and Pwm.h have different vendor ids"
#endif

#if ((PWM_AR_RELEASE_MAJOR_VERSION_LLD    != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION_LLD    != PWM_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION_LLD != PWM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm_LLD.h and Pwm.h are different"
#endif

#if ((PWM_SW_MAJOR_VERSION_LLD != PWM_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION_LLD != PWM_SW_MINOR_VERSION) || \
     (PWM_SW_PATCH_VERSION_LLD != PWM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm_LLD.h and Pwm.h are different"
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
#define PWM_START_SEC_CODE
#include "MemMap.h"

FUNC(void, PWM_CODE) Pwm_LLD_Init
(
    P2CONST(Pwm_ConfigType, AUTOMATIC, PWM_APPL_CONST) ConfigPtr
);

#if (PWM_SET_DUTY_CYCLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_LLD_SetDutyCycle
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr,
    VAR(uint16, AUTOMATIC) DutyCycle
);
#endif

#if (PWM_SET_PERIOD_AND_DUTY_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_LLD_SetPeriodAndDuty
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr,
    VAR(Pwm_PeriodType, AUTOMATIC) Period,
    VAR(uint16, AUTOMATIC) DutyCycle
);
#endif

#if (PWM_SET_OUTPUT_TO_IDLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_LLD_SetOutputToIdle
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr
);
#endif

#define PWM_STOP_SEC_CODE
#include "MemMap.h"

#endif /* PWM_LLD_H */