/*==================================================================================================
*                                       INCLUDE FILES       
==================================================================================================*/

#include "Pwm.h"
#include "Pwm_LLD.h"

#if (PWM_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PWM_VENDOR_ID_C                      0x0000
#define PWM_MODULE_ID_C                      121

#define PWM_AR_RELEASE_MAJOR_VERSION_C       4
#define PWM_AR_RELEASE_MINOR_VERSION_C       11
#define PWM_AR_RELEASE_REVISION_VERSION_C    0

#define PWM_SW_MAJOR_VERSION_C               1
#define PWM_SW_MINOR_VERSION_C               0
#define PWM_SW_PATCH_VERSION_C               0

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/

#if (PWM_VENDOR_ID_C != PWM_VENDOR_ID)
    #error "Pwm.c and Pwm.h have different vendor ids"
#endif

#if ((PWM_AR_RELEASE_MAJOR_VERSION_C    != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C    != PWM_AR_RELEASE_MINOR_VERSION) || \
     (PWM_AR_RELEASE_REVISION_VERSION_C != PWM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Pwm.c and Pwm.h are different"
#endif

#if ((PWM_SW_MAJOR_VERSION_C != PWM_SW_MAJOR_VERSION) || \
     (PWM_SW_MINOR_VERSION_C != PWM_SW_MINOR_VERSION) || \
     (PWM_SW_PATCH_VERSION_C != PWM_SW_PATCH_VERSION))
    #error "Software Version Numbers of Pwm.c and Pwm.h are different"
#endif


#if(PWM_VENDOR_ID_C != PWM_VENDOR_ID_LLD)
    #error "Pwm.c and Pwm_LLD.h have different vendor ids"
#endif

#if ((PWM_AR_RELEASE_MAJOR_VERSION_C    != PWM_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (PWM_AR_RELEASE_MINOR_VERSION_C    != PWM_AR_RELEASE_MINOR_VERSION_LLD) || \
     (PWM_AR_RELEASE_REVISION_VERSION_C != PWM_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Pwm.c and Pwm_LLD.h are different"
#endif

#if ((PWM_SW_MAJOR_VERSION_C != PWM_SW_MAJOR_VERSION_LLD) || \
     (PWM_SW_MINOR_VERSION_C != PWM_SW_MINOR_VERSION_LLD) || \
     (PWM_SW_PATCH_VERSION_C != PWM_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Pwm.c and Pwm_LLD.h are different"
#endif



#if (PWM_DEV_ERROR_DETECT == STD_ON)
    #if ((PWM_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
         (PWM_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
         (PWM_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Pwm.c and Det.h are different"
    #endif
#endif

/*==================================================================================================
*                           LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                           LOCAL MACROS
==================================================================================================*/

#define PWM_INIT_STATUS_UNINIT   (0)
#define PWM_INIT_STATUS_INIT     (1)

/*==================================================================================================
*                                           LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                           LOCAL VARIABLES
==================================================================================================*/
#define PWM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/* Module Initialization Status */
static VAR(uint8, PWM_VAR) Pwm_InitStatus = PWM_INIT_STATUS_UNINIT;
/* Configuration Pointer Storage */
static P2CONST(Pwm_ConfigType, PWM_VAR, PWM_APPL_CONST) Pwm_ConfigPtr = NULL_PTR;

#define PWM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*==================================================================================================
*                                      GLOBAL CONSTANTS  
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTIONS DEFINITION
==================================================================================================*/

#define PWM_START_SEC_CODE
#include "MemMap.h"


FUNC(void, PWM_CODE) Pwm_Init
(
    CONSTP2CONST(Pwm_ConfigType, AUTOMATIC, PWM_APPL_CONST) ConfigPtr
)
{
    VAR(uint8, AUTOMATIC) loopIndex;

#if (PWM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError((uint16)PWM_MODULE_ID, PWM_INSTANCE_ID,
                        PWM_INIT_ID, PWM_E_INIT_FAILED);
    }
    if(PWM_INIT_STATUS_INIT == Pwm_InitStatus)
    {
        Det_ReportError((uint16)PWM_MODULE_ID, PWM_INSTANCE_ID,
                        PWM_INIT_ID, PWM_E_ALREADY_INITIALIZED);
    }
    else
#endif /* PWM_DEV_ERROR_DETECT == STD_ON */
    {
        Pwm_ConfigPtr = ConfigPtr;
        Pwm_LLD_Init(ConfigPtr);
        Pwm_InitStatus = PWM_INIT_STATUS_INIT;
    }
}



#if (PWM_SET_DUTY_CYCLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetDutyCycle
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber,
    VAR(uint16, AUTOMATIC) DutyCycle
)
{
    Pwm_LLD_SetDutyCycle(&Pwm_ConfigPtr->ChannelsPtr[ChannelNumber], DutyCycle);
}
#endif

#if (PWM_SET_PERIOD_AND_DUTY_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetPeriodAndDuty
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber,
    VAR(Pwm_PeriodType, AUTOMATIC) Period,
    VAR(uint16, AUTOMATIC) DutyCycle
)
{
    Pwm_LLD_SetPeriodAndDuty(&Pwm_ConfigPtr->ChannelsPtr[ChannelNumber], Period, DutyCycle);
}
#endif


#if (PWM_SET_OUTPUT_TO_IDLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_SetOutputToIdle
(
    VAR(Pwm_ChannelType, AUTOMATIC) ChannelNumber
)
{
    Pwm_LLD_SetOutputToIdle(&Pwm_ConfigPtr->ChannelsPtr[ChannelNumber]);
}
#endif


#if (PWM_VERSION_INFO_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, PWM_APPL_DATA) versioninfo
)
{
    #if (PWM_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        Det_ReportError((uint16)PWM_MODULE_ID, PWM_INSTANCE_ID,
                        PWM_INIT_ID, PWM_E_PARAM_POINTER);
    }
    else
    #endif /* PWM_DEV_ERROR_DETECT == STD_ON */
    {
        versioninfo->vendorID = (uint16)PWM_VENDOR_ID;
        versioninfo->moduleID = (uint16)PWM_MODULE_ID;
        versioninfo->sw_major_version = (uint8)PWM_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)PWM_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)PWM_SW_PATCH_VERSION;
    }
}

#endif /* PWM_VERSION_INFO_API == STD_ON */


#define PWM_STOP_SEC_CODE
#include "MemMap.h"