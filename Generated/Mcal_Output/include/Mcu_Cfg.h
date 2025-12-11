#ifndef MCU_CFG_H
#define MCU_CFG_H


/*==================================================================================================
*                                    FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_VENDOR_ID_CFG                      0x0000
#define MCU_MODULE_ID_CFG                      101

#define MCU_AR_RELEASE_MAJOR_VERSION_CFG       4
#define MCU_AR_RELEASE_MINOR_VERSION_CFG       11
#define MCU_AR_RELEASE_REVISION_VERSION_CFG    0

#define MCU_SW_MAJOR_VERSION_CFG               1
#define MCU_SW_MINOR_VERSION_CFG               0
#define MCU_SW_PATCH_VERSION_CFG               0

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/

#include "Std_Types.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/


#if ((MCU_AR_RELEASE_MAJOR_VERSION_CFG    != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_CFG    != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_CFG != STD_TYPES_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Mcu_Cfg.h and Std_Types.h are different"
#endif


/*==================================================================================================
*                                          Type Definitions
==================================================================================================*/




/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


#define MCU_DEV_ERROR_DETECT                 (STD_ON)
#define MCU_PERFORM_RESET_API                (STD_ON)
#define MCU_VERSION_INFO_API                 (STD_ON)

#endif /* MCU_CFG_H */