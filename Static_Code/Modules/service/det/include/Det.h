#ifndef DET_H
#define DET_H

#include "Std_Types.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

#define DET_VENDOR_ID                      0x0000
#define DET_MODULE_ID                      15

#define DET_AR_RELEASE_MAJOR_VERSION       4
#define DET_AR_RELEASE_MINOR_VERSION       11
#define DET_AR_RELEASE_REVISION_VERSION    0

#define DET_SW_MAJOR_VERSION               1
#define DET_SW_MINOR_VERSION               0
#define DET_SW_PATCH_VERSION               0


/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if ((DET_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (DET_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (DET_AR_RELEASE_REVISION_VERSION != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Det.h and Std_Types.h are different"
#endif

/*******************************************************************************
 *                         Macro Definitions                                   *
 * ****************************************************************************/
/* API Service IDs */
#define DET_SID_INIT                    ((uint8)0x00U)
#define DET_SID_REPORT_ERROR            ((uint8)0x01U)
#define DET_SID_START                   ((uint8)0x02U)
#define DET_SID_GET_VERSION_INFO        ((uint8)0x03U)
#define DET_SID_REPORT_RUNTIME_ERROR    ((uint8)0x04U)
#define DET_SID_REPORT_TRANSIENT_FAULT  ((uint8)0x05U)

/* Error Codes */
#define DET_E_PARAM_POINTER             ((uint8)0x01U)

/*******************************************************************************
 *                     Type Definitions                                    *
 * *****************************************************************************/

/* SWS_Det_00210 */
typedef struct
{
    VAR(uint8, DET_VAR) dummy;
} Det_ConfigType;


/*******************************************************************************
 *                      Function Prototypes                                   *
 *******************************************************************************/

#define DET_START_SEC_CODE
#include "MemMap.h"

/* SWS_Det_00008 */
FUNC(void, DET_CODE) Det_Init
(
    P2CONST(Det_ConfigType, AUTOMATIC, DET_APPL_CONST) ConfigPtr
);

/* SWS_Det_00009 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportError
(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId
);

/* SWS_Det_00010 */
FUNC(void, DET_CODE) Det_Start(void);


/* SWS_Det_01001 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportRuntimeError
(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId
);

/* SWS_Det_01003 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportTransientFault
(
    VAR(uint16, AUTOMATIC) ModuleId,
    VAR(uint8, AUTOMATIC) InstanceId,
    VAR(uint8, AUTOMATIC) ApiId,
    VAR(uint8, AUTOMATIC) ErrorId
);

/* SWS_Det_00011*/
FUNC(void, DET_CODE) Det_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, DET_APPL_DATA) versioninfo
);

#define DET_STOP_SEC_CODE
#include "MemMap.h"

#endif /* DET_H */