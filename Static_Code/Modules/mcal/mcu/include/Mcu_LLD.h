#ifndef MCU_LLD_H
#define MCU_LLD_H

/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Mcu.h"

/*==================================================================================================
*                                   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_VENDOR_ID_LLD                      0x0000
#define MCU_MODULE_ID_LLD                      101

#define MCU_AR_RELEASE_MAJOR_VERSION_LLD       4
#define MCU_AR_RELEASE_MINOR_VERSION_LLD       11
#define MCU_AR_RELEASE_REVISION_VERSION_LLD    0

#define MCU_SW_MAJOR_VERSION_LLD               1
#define MCU_SW_MINOR_VERSION_LLD               0
#define MCU_SW_PATCH_VERSION_LLD               0


/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/

#if (MCU_VENDOR_ID_LLD != MCU_VENDOR_ID)
    #error "Mcu_LLD.h and Mcu.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION_LLD    != MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_LLD    != MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_LLD != MCU_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Mcu_LLD.h and Mcu.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION_LLD != MCU_SW_MAJOR_VERSION) || \
     (MCU_SW_MINOR_VERSION_LLD != MCU_SW_MINOR_VERSION) || \
     (MCU_SW_PATCH_VERSION_LLD != MCU_SW_PATCH_VERSION))
    #error "Software Version Numbers of Mcu_LLD.h and Mcu.h are different"
#endif


/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                               ENUMS
==================================================================================================*/

/*==================================================================================================
*                                   STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                   GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                       FUNCTION PROTOTYPES
==================================================================================================*/
#define MCU_START_SEC_CODE
#include "MemMap.h"

FUNC(Mcu_RawResetType, MCU_CODE) Mcu_LLD_GetResetRawValue(void);
FUNC(Mcu_ResetType, MCU_CODE) Mcu_LLD_GetResetReason(void);

#if (MCU_PERFORM_RESET_API == STD_ON)
FUNC(void, MCU_CODE) Mcu_LLD_SetSWResetType(
    CONST(Mcu_ResetType, MCU_APPL_CONST) ResetType
);
FUNC(void, MCU_CODE) Mcu_LLD_SWReset(void);
#endif /* MCU_PERFORM_RESET_API == STD_ON */

#define MCU_STOP_SEC_CODE
#include "MemMap.h"

#endif /* MCU_LLD_H */