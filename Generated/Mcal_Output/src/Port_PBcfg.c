/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Port.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PORT_VENDOR_ID_PBCFG_C                      0x0000
#define PORT_MODULE_ID_PBCFG_C                      124

#define PORT_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define PORT_AR_RELEASE_MINOR_VERSION_PBCFG_C       11
#define PORT_AR_RELEASE_REVISION_VERSION_PBCFG_C    0

#define PORT_SW_MAJOR_VERSION_PBCFG_C               1
#define PORT_SW_MINOR_VERSION_PBCFG_C               0
#define PORT_SW_PATCH_VERSION_PBCFG_C               0
/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (PORT_VENDOR_ID_PBCFG_C != PORT_VENDOR_ID)
    #error "Port_PBcfg.c and Port.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != PORT_AR_RELEASE_MAJOR_VERSION) || \
     (PORT_AR_RELEASE_MINOR_VERSION_PBCFG_C    != PORT_AR_RELEASE_MINOR_VERSION) || \
     (PORT_AR_RELEASE_REVISION_VERSION_PBCFG_C != PORT_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Port_PBcfg.c and Port.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION_PBCFG_C != PORT_SW_MAJOR_VERSION) || \
     (PORT_SW_MINOR_VERSION_PBCFG_C != PORT_SW_MINOR_VERSION) || \
     (PORT_SW_PATCH_VERSION_PBCFG_C != PORT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Port_PBcfg.c and Port.h are different"
#endif

/*==================================================================================================
* GLOBAL VARIABLES
==================================================================================================*/

#define PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

static CONST(Port_PinConfigType, PORT_CONST) Port_PinConfigPB[PORT_NUMBER_OF_PORT_PINS] =
{
    {
        .PinId                  = PortConf_PortPin_PortContainer_0_PortPin_5,
        .PinDirection           = PORT_PIN_OUT,                     
        .PinInitialMode         = PORT_PIN_MODE_OUTPUT_PP_GPIO,     
        .PinLevelValue          = PORT_PIN_LEVEL_HIGH,               
        .PinDirectionChangeable = (boolean)TRUE,                    
        .PinModeChangeable      = (boolean)TRUE                     
    },
    
    {
        .PinId                  = PortConf_PortPin_PortContainer_0_PortPin_6,            
        .PinDirection           = PORT_PIN_OUT,
        .PinInitialMode         = PORT_PIN_MODE_OUTPUT_PP_ALT1,
        .PinLevelValue          = PORT_PIN_LEVEL_HIGH,              
        .PinDirectionChangeable = (boolean)TRUE,
        .PinModeChangeable      = (boolean)TRUE
    },

    {
        .PinId = PortConf_PortPin_PortContainer_20_PortPin_8,
        .PinDirection           = PORT_PIN_OUT,
        .PinInitialMode         = PORT_PIN_MODE_OUTPUT_PP_ALT5,
        .PinLevelValue          = PORT_PIN_LEVEL_LOW,
        .PinDirectionChangeable = (boolean)TRUE,
        .PinModeChangeable      = (boolean)TRUE
    },

    {
        .PinId = PortConf_PortPin_PortContainer_20_PortPin_6,
        .PinDirection           = PORT_PIN_OUT,
        .PinInitialMode         = PORT_PIN_MODE_OUTPUT_PP_GPIO,
        .PinLevelValue          = PORT_PIN_LEVEL_LOW,
        .PinDirectionChangeable = (boolean)TRUE,
        .PinModeChangeable      = (boolean)TRUE
    }
};

CONST(Port_ConfigType, PORT_CONST) PortConfigSet =
{
    .PinsConfigPtr = &Port_PinConfigPB[0],
    .NumOfPortPins = PORT_NUMBER_OF_PORT_PINS
};

#define PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"