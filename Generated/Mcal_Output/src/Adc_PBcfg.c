
/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define ADC_VENDOR_ID_PBCFG_C                      0x0000
#define ADC_MODULE_ID_PBCFG_C                      123

#define ADC_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define ADC_AR_RELEASE_MINOR_VERSION_PBCFG_C       11
#define ADC_AR_RELEASE_REVISION_VERSION_PBCFG_C    0

#define ADC_SW_MAJOR_VERSION_PBCFG_C               1
#define ADC_SW_MINOR_VERSION_PBCFG_C               0
#define ADC_SW_PATCH_VERSION_PBCFG_C               0

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Adc.h"

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (ADC_VENDOR_ID_PBCFG_C != ADC_VENDOR_ID)
    #error "Adc_PBcfg.c and Adc.h have different vendor ids"
#endif

#if ((ADC_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != ADC_AR_RELEASE_MAJOR_VERSION) || \
     (ADC_AR_RELEASE_MINOR_VERSION_PBCFG_C    != ADC_AR_RELEASE_MINOR_VERSION) || \
     (ADC_AR_RELEASE_REVISION_VERSION_PBCFG_C != ADC_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Adc_PBcfg.c and Adc.h are different"
#endif

#if ((ADC_SW_MAJOR_VERSION_PBCFG_C != ADC_SW_MAJOR_VERSION) || \
     (ADC_SW_MINOR_VERSION_PBCFG_C != ADC_SW_MINOR_VERSION) || \
     (ADC_SW_PATCH_VERSION_PBCFG_C != ADC_SW_PATCH_VERSION))
    #error "Software Version Numbers of Adc_PBcfg.c and Adc.h are different"
#endif

/*==================================================================================================
* GLOBAL VARIABLES
==================================================================================================*/

#define ADC_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

CONST(Adc_ChannelConfigType, ADC_CONST) AdcChannelConfig[ADC_NUMBER_OF_GROUP0_CHANNELS] =
{
    {
        .HwChannelId = 0,
        .HwQueueId = 0,
        .HwResultRegId = 0,
        .ConversionMode = ADC_CONV_MODE_CONTINUOUS
    }
};

CONST(Adc_GroupConfigType, ADC_CONST) AdcGroupConfig[ADC_NUMBER_OF_GROUPS] =
{
    {
        .HwGroupId = 0,
        .NumChannels = ADC_NUMBER_OF_GROUP0_CHANNELS,
        .ChannelConfigsPtr = &AdcChannelConfig[0]
    }
};

CONST(Adc_ConfigType, ADC_CONST) Adc_Config =
{
    .GroupConfigsPtr = &AdcGroupConfig[0],
    .NumGroups = ADC_NUMBER_OF_GROUPS
};

#define ADC_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"