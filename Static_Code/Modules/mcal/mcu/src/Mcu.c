/*==================================================================================================
*                                    FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_VENDOR_ID_C                      0x0000
#define MCU_MODULE_ID_C                      101

#define MCU_AR_RELEASE_MAJOR_VERSION_C       4
#define MCU_AR_RELEASE_MINOR_VERSION_C       11
#define MCU_AR_RELEASE_REVISION_VERSION_C    0

#define MCU_SW_MAJOR_VERSION_C               1
#define MCU_SW_MINOR_VERSION_C               0
#define MCU_SW_PATCH_VERSION_C               0

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

#include "Mcu.h"
#include "Mcu_LLD.h"

#if (MCU_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif /* MCU_DEV_ERROR_DETECT == STD_ON */

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (MCU_VENDOR_ID_C != MCU_VENDOR_ID)
#error "Mcu.h and Mcu.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION_C    != MCU_AR_RELEASE_MAJOR_VERSION) || \
     (MCU_AR_RELEASE_MINOR_VERSION_C    != MCU_AR_RELEASE_MINOR_VERSION) || \
     (MCU_AR_RELEASE_REVISION_VERSION_C != MCU_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Mcu.h and Mcu.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION_C != MCU_SW_MAJOR_VERSION) || \
     (MCU_SW_MINOR_VERSION_C != MCU_SW_MINOR_VERSION) || \
     (MCU_SW_PATCH_VERSION_C != MCU_SW_PATCH_VERSION))
#error "Software Version Numbers of Mcu.h and Mcu.h are different"
#endif


#if (MCU_VENDOR_ID_C != MCU_VENDOR_ID_LLD)
    #error "Mcu.c and Mcu_LLD.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION_C    != MCU_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (MCU_AR_RELEASE_MINOR_VERSION_C    != MCU_AR_RELEASE_MINOR_VERSION_LLD) || \
     (MCU_AR_RELEASE_REVISION_VERSION_C != MCU_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Mcu.c and Mcu_LLD.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION_C != MCU_SW_MAJOR_VERSION_LLD) || \
     (MCU_SW_MINOR_VERSION_C != MCU_SW_MINOR_VERSION_LLD) || \
     (MCU_SW_PATCH_VERSION_C != MCU_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Mcu.c and Mcu_LLD.h are different"  
#endif


#if (MCU_DEV_ERROR_DETECT == STD_ON)
    #if ((MCU_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
        (MCU_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION) || \
        (MCU_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Mcu.c and Det.h are different"
    #endif
#endif /* MCU_DEV_ERROR_DETECT == STD_ON */


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                          LOCAL MACROS
==================================================================================================*/

#define MCU_INIT_STATUS_UNINIT    ((uint8)0x00)
#define MCU_INIT_STATUS_INIT      ((uint8)0x01)


/*==================================================================================================
*                                      TYPE DEFINITIONS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                LOCAL VARIABLE DECLARATIONS
==================================================================================================*/

#define MCU_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

static VAR(uint8, MCU_VAR) Mcu_InitStatus = MCU_INIT_STATUS_UNINIT;
static P2CONST(Mcu_ConfigType, MCU_VAR, MCU_APPL_CONST) Mcu_ConfigPtr = NULL_PTR;

#define MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define MCU_START_SEC_CODE
#include "MemMap.h"


FUNC(void, MCU_CODE) Mcu_Init
(
    P2CONST(Mcu_ConfigType, AUTOMATIC, MCU_APPL_CONST) ConfigPtr
)
{
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError((uint16)MCU_MODULE_ID, 0, MCU_INIT_ID, MCU_E_INIT_FAILED);
    }
    else
#endif /* MCU_DEV_ERROR_DETECT == STD_ON */
    {
        Mcu_ConfigPtr = ConfigPtr;
        
        #if (MCU_PERFORM_RESET_API == STD_ON)
        Mcu_LLD_SetSWResetType(Mcu_ConfigPtr->ResetTypeConfig->ResetTypeConfig);
        #endif /* MCU_PERFORM_RESET_API == STD_ON */

        Mcu_InitStatus = MCU_INIT_STATUS_INIT;
    }
}

FUNC(Mcu_RawResetType, MCU_CODE) Mcu_GetResetRawValue(void)
{
    VAR(Mcu_RawResetType, MCU_VAR) rawResetValue = 0u;

    if (Mcu_InitStatus == MCU_INIT_STATUS_UNINIT)
    {
        #if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError((uint16)MCU_MODULE_ID, 0, MCU_GET_RESET_RAW_VALUE_ID, MCU_E_UNINIT);
        #endif /* MCU_DEV_ERROR_DETECT == STD_ON */
        return (Mcu_RawResetType) MCU_RAW_RESET_DEFAULT;
    }
    else
    {
        rawResetValue = (Mcu_RawResetType) Mcu_LLD_GetResetRawValue();
        return rawResetValue;
    }
}


FUNC(Mcu_ResetType, MCU_CODE) Mcu_GetResetReason(void)
{
    if (Mcu_InitStatus == MCU_INIT_STATUS_UNINIT)
    {
        #if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError((uint16)MCU_MODULE_ID, 0, MCU_GET_RESET_REASON_ID, MCU_E_UNINIT);
        #endif /* MCU_DEV_ERROR_DETECT == STD_ON */
        return MCU_RESET_UNDEFINED;
    }
    else
    {
        return Mcu_LLD_GetResetReason();
    }
}


FUNC(void, MCU_CODE) Mcu_PerformReset(void)
{
    // Implementation of system reset can be added here
#if (MCU_DEV_ERROR_DETECT == STD_ON)
    if (Mcu_InitStatus == MCU_INIT_STATUS_UNINIT)
    {
        Det_ReportError((uint16)MCU_MODULE_ID, 0, MCU_PERFORM_RESET_ID, MCU_E_UNINIT);
    }
    else
#endif /* MCU_DEV_ERROR_DETECT == STD_ON */
    {
        Mcu_LLD_SWReset();
    }
}


#if  (MCU_VERSION_INFO_API == STD_ON)
FUNC (void, MCU_CODE) Mcu_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, MCU_APPL_DATA) versioninfo
)
{
    if (versioninfo != NULL_PTR)
    {
        versioninfo->vendorID = (uint16)MCU_VENDOR_ID;
        versioninfo->moduleID = (uint16)MCU_MODULE_ID;
        versioninfo->sw_major_version = (uint8)MCU_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)MCU_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)MCU_SW_PATCH_VERSION;
    }
    else
    {
        #if (MCU_DEV_ERROR_DETECT == STD_ON)
        Det_ReportError((uint16)MCU_MODULE_ID, 0, MCU_GET_VERSION_INFO_ID, MCU_E_PARAM_POINTER);
        #endif /* MCU_DEV_ERROR_DETECT == STD_ON */
    }
}
#endif /* MCU_VERSION_INFO_API == STD_ON */


#define MCU_STOP_SEC_CODE
#include "MemMap.h"