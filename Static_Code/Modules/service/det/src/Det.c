/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Det.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

#define DET_VENDOR_ID_C                      0x0000
#define DET_MODULE_ID_C                      15

#define DET_AR_RELEASE_MAJOR_VERSION_C       4
#define DET_AR_RELEASE_MINOR_VERSION_C       11
#define DET_AR_RELEASE_REVISION_VERSION_C    0

#define DET_SW_MAJOR_VERSION_C               1
#define DET_SW_MINOR_VERSION_C               0
#define DET_SW_PATCH_VERSION_C               0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (DET_VENDOR_ID_C != DET_VENDOR_ID)
    #error "Det.c and Det.h have different vendor ids"
#endif

#if ((DET_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
     (DET_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION) || \
     (DET_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Det.c and Det.h are different"
#endif

#if ((DET_SW_MAJOR_VERSION_C != DET_SW_MAJOR_VERSION) || \
     (DET_SW_MINOR_VERSION_C != DET_SW_MINOR_VERSION) || \
     (DET_SW_PATCH_VERSION_C != DET_SW_PATCH_VERSION))
    #error "Software Version Numbers of Det.c and Det.h are different"
#endif



/*******************************************************************************
**                      Type Definitions                                      **
*******************************************************************************/

typedef struct
{
    VAR(uint16, DET_VAR) ModuleId;
    VAR(uint8, DET_VAR) InstanceId;
    VAR(uint8, DET_VAR) ApiId;
    VAR(uint8, DET_VAR) ErrorId;
} Det_ErrorType;

/*******************************************************************************
 *                           Variable Definitions                              *
 * *****************************************************************************/

#define DET_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

VAR(Det_ErrorType, DET_VAR_CLEARED) Det_LastError;
    
#define DET_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"


/*******************************************************************************
 *                      Function Definitions                                  *
 ******************************************************************************/

#define DET_START_SEC_CODE
#include "MemMap.h"

/* SWS_Det_00010 */
FUNC(void, DET_CODE) Det_Init
(
    P2CONST(Det_ConfigType, AUTOMATIC, DET_APPL_CONST) ConfigPtr
)
{
    Det_LastError.ModuleId = 0;
    Det_LastError.InstanceId = 0;
    Det_LastError.ApiId = 0;
    Det_LastError.ErrorId = 0;
    (void)ConfigPtr;
}


/* SWS_Det_00010 */
FUNC(void, DET_CODE) Det_Start(void)
{
    /* Empty Function */
}


/* SWS_Det_01001 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportRuntimeError
(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId
)
{
    Det_LastError.ModuleId = ModuleId;
    Det_LastError.InstanceId = InstanceId;
    Det_LastError.ApiId      = ApiId;
    Det_LastError.ErrorId    = ErrorId;

    return E_OK;
}

/* SWS_Det_01003 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportTransientFault
(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId
)
{
    Det_LastError.ModuleId = ModuleId;
    Det_LastError.InstanceId = InstanceId;
    Det_LastError.ApiId      = ApiId;
    Det_LastError.ErrorId    = ErrorId;

    return E_OK;
}


/* SWS_Det_00011*/
FUNC(Std_ReturnType, DET_CODE) Det_ReportError
(
    VAR(uint16, DET_VAR) ModuleId,
    VAR(uint8, DET_VAR) InstanceId,
    VAR(uint8, DET_VAR) ApiId,
    VAR(uint8, DET_VAR) ErrorId
)
{
    Det_LastError.ModuleId = ModuleId;
    Det_LastError.InstanceId = InstanceId;
    Det_LastError.ApiId      = ApiId;
    Det_LastError.ErrorId    = ErrorId;

    return E_OK;
}

/* SWS_Det_00011*/
FUNC(void, DET_CODE) Det_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, DET_APPL_DATA) versioninfo
)
{
    if(versioninfo != NULL_PTR)
    {
        versioninfo->vendorID = DET_VENDOR_ID;
        versioninfo->moduleID = DET_MODULE_ID;
        versioninfo->sw_major_version = DET_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = DET_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = DET_SW_PATCH_VERSION;
    }
    else
    {
        Det_ReportError((uint16) DET_MODULE_ID, 0U, DET_SID_GET_VERSION_INFO, DET_E_PARAM_POINTER);
    }
}

#define DET_STOP_SEC_CODE
#include "MemMap.h"