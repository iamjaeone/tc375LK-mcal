#ifndef PWM_CFG_H
#define PWM_CFG_H
/*==================================================================================================
*                                        FILE VERSION INFORMATION
==================================================================================================*/
#define PWM_VENDOR_ID_CFG                       0x0000
#define PWM_MODULE_ID_CFG                       121

#define PWM_AR_RELEASE_MAJOR_VERSION_CFG        4
#define PWM_AR_RELEASE_MINOR_VERSION_CFG        11
#define PWM_AR_RELEASE_REVISION_VERSION_CFG     0

#define PWM_SW_MAJOR_VERSION_CFG                1
#define PWM_SW_MINOR_VERSION_CFG                0
#define PWM_SW_PATCH_VERSION_CFG                0

/*==================================================================================================
*                                      CONFIGURATION DEFINES
==================================================================================================*/

#define PWM_DEV_ERROR_DETECT                (STD_ON)
#define PWM_DUTY_CYCLE_UPDATED_END_PERIOD   (STD_OFF)
#define PWM_NOTIFICATION_SUPPORTED          (STD_OFF)
#define PWM_SET_DUTY_CYCLE_API              (STD_ON)
#define PWM_SET_PERIOD_AND_DUTY_API         (STD_ON)
#define PWM_SET_OUTPUT_TO_IDLE_API          (STD_ON)
#define PWM_GET_OUTPUT_STATE_API            (STD_OFF)
#define PWM_DE_INIT_API                     (STD_OFF)
#define PWM_VERSION_INFO_API                (STD_ON)

#define PwmConf_PwmChannel_ATOM_1_Channel_5 ((Pwm_ChannelType)0u)

#define PWM_NUMBER_OF_CHANNELS            (1u)


#endif /* PWM_CFG_H */