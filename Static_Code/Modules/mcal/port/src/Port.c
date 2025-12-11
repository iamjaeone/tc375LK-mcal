/*==================================================================================================
*                                       INCLUDE FILES       
==================================================================================================*/

#include "Port.h"
#include "Port_LLD.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PORT_VENDOR_ID_C                      0x0000
#define PORT_MODULE_ID_C                      124

#define PORT_AR_RELEASE_MAJOR_VERSION_C       4
#define PORT_AR_RELEASE_MINOR_VERSION_C       11
#define PORT_AR_RELEASE_REVISION_VERSION_C    0

#define PORT_SW_MAJOR_VERSION_C               1
#define PORT_SW_MINOR_VERSION_C               0
#define PORT_SW_PATCH_VERSION_C               0

/*==================================================================================================
*                                    FILE VERSION CHECKS
==================================================================================================*/

#if (PORT_VENDOR_ID_C != PORT_VENDOR_ID)
    #error "Port.c and Port.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION_C    != PORT_AR_RELEASE_MAJOR_VERSION) || \
     (PORT_AR_RELEASE_MINOR_VERSION_C    != PORT_AR_RELEASE_MINOR_VERSION) || \
     (PORT_AR_RELEASE_REVISION_VERSION_C != PORT_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Port.c and Port.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION_C != PORT_SW_MAJOR_VERSION) || \
     (PORT_SW_MINOR_VERSION_C != PORT_SW_MINOR_VERSION) || \
     (PORT_SW_PATCH_VERSION_C != PORT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Port.c and Port.h are different"
#endif


#if (PORT_VENDOR_ID_C != PORT_VENDOR_ID_LLD)
    #error "Port.c and Port_LLD.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION_C    != PORT_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (PORT_AR_RELEASE_MINOR_VERSION_C    != PORT_AR_RELEASE_MINOR_VERSION_LLD) || \
     (PORT_AR_RELEASE_REVISION_VERSION_C != PORT_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Port.c and Port_LLD.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION_C != PORT_SW_MAJOR_VERSION_LLD) || \
     (PORT_SW_MINOR_VERSION_C != PORT_SW_MINOR_VERSION_LLD) || \
     (PORT_SW_PATCH_VERSION_C != PORT_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Port.c and Port_LLD.h are different"
#endif


#if (PORT_DEV_ERROR_DETECT == STD_ON)
    #if ((PORT_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
         (PORT_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
         (PORT_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Port.c and Det.h are different"
    #endif
#endif

/*==================================================================================================
*                           LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                           LOCAL MACROS
==================================================================================================*/
#define PORT_INIT_STATUS_UNINIT   (0)
#define PORT_INIT_STATUS_INIT     (1)

/*==================================================================================================
*                                           LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                           LOCAL VARIABLES
==================================================================================================*/
#define PORT_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/* Module Initialization Status */
static VAR(uint8, PORT_VAR) Port_InitStatus = PORT_INIT_STATUS_UNINIT;

/* Configuration Pointer Storage */
static P2CONST(Port_ConfigType, PORT_VAR, PORT_APPL_CONST) Port_ConfigPtr = NULL_PTR;

#define PORT_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*==================================================================================================
*                                      GLOBAL CONSTANTS  
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                  LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTIONS DEFINITION
==================================================================================================*/

#define PORT_START_SEC_CODE
#include "MemMap.h"


FUNC(void, PORT_CODE) Port_Init
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
)
{
    /* [SWS_Port_00140] Port_Init */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_INIT_ID, PORT_E_INIT_FAILED);
    }
    else
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */
    {
        Port_ConfigPtr = ConfigPtr;
        Port_LLD_Init(ConfigPtr);
        Port_InitStatus = PORT_INIT_STATUS_INIT;
    }
}


#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
FUNC(void, PORT_CODE) Port_SetPinDirection
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinDirectionType, AUTOMATIC) Direction
)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (PORT_INIT_STATUS_UNINIT == Port_InitStatus)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINDIRECTION_ID, PORT_E_UNINIT);
    }
    else if (Port_LLD_CheckPinValid(Pin) == FALSE)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINDIRECTION_ID, PORT_E_PARAM_PIN);
    }
    else if (FALSE == Port_ConfigPtr->PinsConfigPtr[Pin].PinDirectionChangeable)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINDIRECTION_ID, PORT_E_DIRECTION_UNCHANGEABLE);
    }
    else
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */
    {
        Port_LLD_SetPinDirection(Pin, Direction);
    }
}
#endif /* PORT_SET_PIN_DIRECTION_API == STD_ON */


FUNC(void, PORT_CODE) Port_RefreshPortDirection(void)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (PORT_INIT_STATUS_UNINIT == Port_InitStatus)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_REFRESHPINDIRECTION_ID, PORT_E_UNINIT);
    }
    else
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */
    {
        Port_LLD_RefreshPortDirection(Port_ConfigPtr);
    }
}


#if (PORT_VERSION_INFO_API == STD_ON)
FUNC(void, PORT_CODE) Port_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, PORT_APPL_DATA) versioninfo
)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_GETVERSIONINFO_ID, PORT_E_PARAM_POINTER);
    }
    else
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */
    {
        versioninfo->vendorID = (uint16)PORT_VENDOR_ID;
        versioninfo->moduleID = (uint16)PORT_MODULE_ID;
        versioninfo->sw_major_version = (uint8)PORT_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)PORT_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)PORT_SW_PATCH_VERSION;
    }
}
#endif /* PORT_VERSION_INFO_API == STD_ON */


#if (PORT_SET_PIN_MODE_API == STD_ON)
FUNC(void, PORT_CODE) Port_SetPinMode
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinModeType, AUTOMATIC) Mode
)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    if (PORT_INIT_STATUS_UNINIT == Port_InitStatus)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINMODE_ID, PORT_E_UNINIT);
    }
    else if (Port_LLD_CheckPinValid(Pin) == FALSE)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINMODE_ID, PORT_E_PARAM_PIN);
    }
    else if (FALSE == Port_ConfigPtr->PinsConfigPtr[Pin].PinModeChangeable)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINMODE_ID, PORT_E_MODE_UNCHANGEABLE);
    }
    
    else if (Port_LLD_CheckPinModeValid(Mode) == FALSE)
    {
        Det_ReportError((uint16)PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SETPINMODE_ID, PORT_E_PARAM_INVALID_MODE);
    }
    else
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */
    {
        Port_LLD_SetPinMode(Pin, Mode);
    }
}
#endif /* PORT_SET_PIN_MODE_API == STD_ON */


#define PORT_STOP_SEC_CODE
#include "MemMap.h"