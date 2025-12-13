#ifndef ADC_LLD_H
#define ADC_LLD_H

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Adc.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID_LLD                      0x0000
#define ADC_MODULE_ID_LLD                      123

#define ADC_AR_RELEASE_MAJOR_VERSION_LLD       4
#define ADC_AR_RELEASE_MINOR_VERSION_LLD       11
#define ADC_AR_RELEASE_REVISION_VERSION_LLD    0

#define ADC_SW_MAJOR_VERSION_LLD               1
#define ADC_SW_MINOR_VERSION_LLD               0
#define ADC_SW_PATCH_VERSION_LLD               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if (ADC_VENDOR_ID_LLD != ADC_VENDOR_ID)
    #error "Adc_LLD.h and Adc.h have different vendor ids"
#endif

#if ((ADC_AR_RELEASE_MAJOR_VERSION_LLD    != ADC_AR_RELEASE_MAJOR_VERSION) || \
     (ADC_AR_RELEASE_MINOR_VERSION_LLD    != ADC_AR_RELEASE_MINOR_VERSION) || \
     (ADC_AR_RELEASE_REVISION_VERSION_LLD != ADC_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Adc_LLD.h and Adc.h are different"
#endif

#if ((ADC_SW_MAJOR_VERSION_LLD != ADC_SW_MAJOR_VERSION) || \
     (ADC_SW_MINOR_VERSION_LLD != ADC_SW_MINOR_VERSION) || \
     (ADC_SW_PATCH_VERSION_LLD != ADC_SW_PATCH_VERSION))
    #error "Software Version Numbers of Adc_LLD.h and Adc.h are different"
#endif

/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/
#define ADC_START_SEC_CODE
#include "MemMap.h"

FUNC(void, ADC_CODE) Adc_LLD_Init
(
    P2CONST(Adc_ConfigType, AUTOMATIC, ADC_APPL_CONST) ConfigPtr
);

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_LLD_StartGroupConversion
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr
);

FUNC(void, ADC_CODE) Adc_LLD_StopGroupConversion
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr
);
#endif

#if (ADC_READ_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_LLD_ReadGroup
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
);
#endif

#define ADC_STOP_SEC_CODE
#include "MemMap.h"

#endif /* ADC_LLD_H */