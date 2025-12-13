#ifndef ADC_CFG_H
#define ADC_CFG_H

/*==================================================================================================
* FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID_CFG                      0x0000
#define ADC_MODULE_ID_CFG                      123

#define ADC_AR_RELEASE_MAJOR_VERSION_CFG       4
#define ADC_AR_RELEASE_MINOR_VERSION_CFG       11
#define ADC_AR_RELEASE_REVISION_VERSION_CFG    0

#define ADC_SW_MAJOR_VERSION_CFG               1
#define ADC_SW_MINOR_VERSION_CFG               0
#define ADC_SW_PATCH_VERSION_CFG               0

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Std_Types.h"

/* =================================================================================================
* VERSION CHECKS
==================================================================================================*/

#if(ADC_VENDOR_ID_CFG != STD_TYPES_VENDOR_ID)
    #error "Vendor IDs of Adc_Cfg.h and Std_Types.h are different"
#endif

#if((ADC_AR_RELEASE_MAJOR_VERSION_CFG != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (ADC_AR_RELEASE_MINOR_VERSION_CFG != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (ADC_AR_RELEASE_REVISION_VERSION_CFG != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Adc_Cfg.h and Std_Types.h are different"
#endif

/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/
#define ADC_DEINIT_API                          (STD_OFF)
#define ADC_DEV_ERROR_DETECT                    (STD_ON)
#define ADC_ENABLE_LIMIT_CHECK                  (STD_OFF)
#define ADC_ENABLE_QUEUING                      (STD_OFF)
#define ADC_ENABLE_START_STOP_GROUP_API         (STD_ON)
#define ADC_GRP_NOTIF_CAPABILITY                (STD_OFF)
#define ADC_HW_TRIGGER_API                      (STD_OFF)
#define ADC_LOW_POWER_STATES_SUPPORT            (STD_OFF)
#define ADC_POWER_STATE_ASYNCH_TRANSITION_MODE  (STD_OFF)
#define ADC_READ_GROUP_API                      (STD_ON)
#define ADC_VERSION_INFO_API                    (STD_ON)

#define ADC_PRIORITY_NONE                       0x00
#define ADC_PRIORITY_HW                         0x01
#define ADC_PRIORITY_HW_SW                      0x02

#define ADC_ALIGN_LEFT                          0x00
#define ADC_ALIGN_RIGHT                         0x01


#define ADC_NUMBER_OF_GROUPS            (1u)

#define ADC_NUMBER_OF_GROUP0_CHANNELS          (1u)
#define AdcConf_AdcChannel_GROUP_0_Channel_0    (0u)




/*==================================================================================================
* TYPE DEFINITIONS
==================================================================================================*/

/*==================================================================================================
* GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* ADC_CFG_H */