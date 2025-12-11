#ifndef MCU_H
#define MCU_H

/*==================================================================================================
*                                    FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_VENDOR_ID                      0x0000
#define MCU_MODULE_ID                      101

#define MCU_AR_RELEASE_MAJOR_VERSION       4
#define MCU_AR_RELEASE_MINOR_VERSION       11
#define MCU_AR_RELEASE_REVISION_VERSION    0

#define MCU_SW_MAJOR_VERSION               1
#define MCU_SW_MINOR_VERSION               0
#define MCU_SW_PATCH_VERSION               0

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

#include "Mcu_Cfg.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (MCU_VENDOR_ID != MCU_VENDOR_ID_CFG)
#error "Mcu.h and Mcu_Cfg.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION    != MCU_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (MCU_AR_RELEASE_MINOR_VERSION    != MCU_AR_RELEASE_MINOR_VERSION_CFG) || \
     (MCU_AR_RELEASE_REVISION_VERSION != MCU_AR_RELEASE_REVISION_VERSION_CFG))
#error "AutoSar Version Numbers of Mcu.h and Mcu_Cfg.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION != MCU_SW_MAJOR_VERSION_CFG) || \
     (MCU_SW_MINOR_VERSION != MCU_SW_MINOR_VERSION_CFG) || \
     (MCU_SW_PATCH_VERSION != MCU_SW_PATCH_VERSION_CFG))
#error "Software Version Numbers of Mcu.h and Mcu_Cfg.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/* Service IDs */
#define MCU_INIT_ID                         ((uint8)0x00)
#define MCU_GET_RESET_REASON_ID             ((uint8)0x05)
#define MCU_GET_RESET_RAW_VALUE_ID          ((uint8)0x06)
#define MCU_PERFORM_RESET_ID                ((uint8)0x07)
#define MCU_GET_VERSION_INFO_ID             ((uint8)0x09)

/* Error Codes */
#define MCU_E_PARAM_CONFIG                  ((uint8) 0x0A)
#define MCU_E_PARAM_CLOCK                   ((uint8) 0x0B)      
#define MCU_E_PARAM_MODE                    ((uint8) 0x0C)
#define MCU_E_PARAM_RAMSECTION              ((uint8) 0x0D)
#define MCU_E_PLL_NOT_LOCKED                ((uint8) 0x0E)
#define MCU_E_UNINIT                        ((uint8) 0x0F)     
#define MCU_E_PARAM_POINTER                 ((uint8) 0x10)
#define MCU_E_INIT_FAILED                   ((uint8) 0x11)


#define MCU_RAW_RESET_DEFAULT               ((uint32)0xFFFFFFFFU)


/*==================================================================================================
*                                      TYPE DEFINITIONS
==================================================================================================*/

typedef enum
{
    MCU_POWER_ON_RESET,         // -- Power On Reset (default)
    MCU_WATCHDOG_RESET,         // -- Internal Watchdog Timer Reset
    MCU_SW_RESET,               // -- Software Reset
    MCU_RESET_UNDEFINED,        // -- Reset is undefined

    MCU_SYSTEM_RESET,           // TC375 Specific: System Reset
    MCU_APPLICATION_RESET       // TC375 Specific: Application Reset
} Mcu_ResetType;


typedef struct
{
    CONST(Mcu_ResetType, MCU_CONST) ResetTypeConfig;
} Mcu_ResetConfigType;


typedef struct
{
    P2CONST (Mcu_ResetConfigType, MCU_VAR, MCU_APPL_CONST) ResetTypeConfig;
} Mcu_ConfigType;


typedef enum
{
    MCU_PLL_LOCKED,
    MCU_PLL_UNLOCKED,
    MCU_PLL_STATUS_UNDEFINED
} Mcu_PllStatusType;


typedef uint32 Mcu_RawResetType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern CONST(Mcu_ConfigType, MCU_CONST) McuModuleConfiguration;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define MCU_START_SEC_CODE
#include "MemMap.h"


FUNC(void, MCU_CODE) Mcu_Init
(
    P2CONST(Mcu_ConfigType, AUTOMATIC, MCU_APPL_CONST) ConfigPtr
);

FUNC(Mcu_ResetType, MCU_CODE) Mcu_GetResetReason(void);
FUNC(Mcu_RawResetType, MCU_CODE) Mcu_GetResetRawValue(void);

#if (MCU_PERFORM_RESET_API == STD_ON)
FUNC(void, MCU_CODE) Mcu_PerformReset(void);
#endif /* MCU_PERFORM_RESET_API == STD_ON */


#if  (MCU_VERSION_INFO_API == STD_ON)
FUNC (void, MCU_CODE) Mcu_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, MCU_APPL_DATA) versioninfo
);
#endif /* MCU_VERSION_INFO_API == STD_ON */

#define MCU_STOP_SEC_CODE
#include "MemMap.h"

#endif /* MCU_H */