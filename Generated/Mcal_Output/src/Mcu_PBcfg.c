/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Mcu.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define MCU_VENDOR_ID_PBCFG_C                      0x0000
#define MCU_MODULE_ID_PBCFG_C                      101

#define MCU_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define MCU_AR_RELEASE_MINOR_VERSION_PBCFG_C       11
#define MCU_AR_RELEASE_REVISION_VERSION_PBCFG_C    0

#define MCU_SW_MAJOR_VERSION_PBCFG_C               1
#define MCU_SW_MINOR_VERSION_PBCFG_C               0
#define MCU_SW_PATCH_VERSION_PBCFG_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (MCU_VENDOR_ID_PBCFG_C != MCU_VENDOR_ID)
    #error "Mcu_PBcfg.c and Mcu.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_PBCFG_C    != MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_PBCFG_C != MCU_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Mcu_PBcfg.c and Mcu.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION_PBCFG_C != MCU_SW_MAJOR_VERSION) || \
     (MCU_SW_MINOR_VERSION_PBCFG_C != MCU_SW_MINOR_VERSION) || \
     (MCU_SW_PATCH_VERSION_PBCFG_C != MCU_SW_PATCH_VERSION))
    #error "Software Version Numbers of Mcu_PBcfg.c and Mcu.h are different"
#endif

/*==================================================================================================
* GLOBAL VARIABLES
==================================================================================================*/

#define MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

CONST(Mcu_ResetConfigType, MCU_CONST) Mcu_ResetConfig0 =
{
    .ResetTypeConfig = MCU_SYSTEM_RESET
};

CONST(Mcu_ConfigType, MCU_CONST) McuModuleConfiguration = 
{
    .ResetTypeConfig = &Mcu_ResetConfig0
};

#define MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"