/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Adc.h"
#include "Adc_LLD.h"

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID_C                      0x0000
#define ADC_MODULE_ID_C                      123

#define ADC_AR_RELEASE_MAJOR_VERSION_C       4
#define ADC_AR_RELEASE_MINOR_VERSION_C       11
#define ADC_AR_RELEASE_REVISION_VERSION_C    0

#define ADC_SW_MAJOR_VERSION_C               1
#define ADC_SW_MINOR_VERSION_C               0
#define ADC_SW_PATCH_VERSION_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if (ADC_VENDOR_ID_C != ADC_VENDOR_ID)
    #error "Adc.c and Adc.h have different vendor ids"
#endif

#if ((ADC_AR_RELEASE_MAJOR_VERSION_C    != ADC_AR_RELEASE_MAJOR_VERSION) || \
     (ADC_AR_RELEASE_MINOR_VERSION_C    != ADC_AR_RELEASE_MINOR_VERSION) || \
     (ADC_AR_RELEASE_REVISION_VERSION_C != ADC_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Adc.c and Adc.h are different"
#endif

#if ((ADC_SW_MAJOR_VERSION_C != ADC_SW_MAJOR_VERSION) || \
     (ADC_SW_MINOR_VERSION_C != ADC_SW_MINOR_VERSION) || \
     (ADC_SW_PATCH_VERSION_C != ADC_SW_PATCH_VERSION))
    #error "Software Version Numbers of Adc.c and Adc.h are different"
#endif


#if(ADC_VENDOR_ID_C != ADC_VENDOR_ID_LLD)
    #error "Adc.c and Adc_LLD.h have different vendor ids"
#endif

#if ((ADC_AR_RELEASE_MAJOR_VERSION_C    != ADC_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (ADC_AR_RELEASE_MINOR_VERSION_C    != ADC_AR_RELEASE_MINOR_VERSION_LLD) || \
     (ADC_AR_RELEASE_REVISION_VERSION_C != ADC_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Adc.c and Adc_LLD.h are different"
#endif

#if ((ADC_SW_MAJOR_VERSION_C != ADC_SW_MAJOR_VERSION_LLD) || \
     (ADC_SW_MINOR_VERSION_C != ADC_SW_MINOR_VERSION_LLD) || \
     (ADC_SW_PATCH_VERSION_C != ADC_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Adc.c and Adc_LLD.h are different"
#endif

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    #if ((ADC_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
         (ADC_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
         (ADC_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Adc.c and Det.h are different"
    #endif
#endif

/*==================================================================================================
* LOCAL MACROS
==================================================================================================*/

#define ADC_INIT_STATUS_UNINIT   (0)
#define ADC_INIT_STATUS_INIT     (1)

#define ADC_INSTANCE_ID          (0)

/*==================================================================================================
* LOCAL VARIABLES
==================================================================================================*/
#define ADC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

static VAR(uint8, ADC_VAR) Adc_InitStatus = ADC_INIT_STATUS_UNINIT;

static P2CONST(Adc_ConfigType, ADC_VAR, ADC_APPL_CONST) Adc_ConfigPtr = NULL_PTR;

static VAR(Adc_StatusType, ADC_VAR) Adc_GroupStatus[ADC_NUMBER_OF_GROUPS];

static P2VAR(Adc_ValueGroupType, ADC_VAR, ADC_APPL_DATA) Adc_ResultBufferPtr[ADC_NUMBER_OF_GROUPS];

#define ADC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*==================================================================================================
* FUNCTIONS DEFINITION
==================================================================================================*/

#define ADC_START_SEC_CODE
#include "MemMap.h"

FUNC(void, ADC_CODE) Adc_Init
(
    P2CONST(Adc_ConfigType, AUTOMATIC, ADC_APPL_CONST) ConfigPtr
)
{
    VAR(uint8, AUTOMATIC) GrpIdx;

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_INIT_ID, ADC_E_UNINIT);
    }
    else if(ADC_INIT_STATUS_INIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_INIT_ID, ADC_E_ALREADY_INITIALIZED);
    }
    else
#endif
    {
        Adc_ConfigPtr = ConfigPtr;
        
        for(GrpIdx = 0; GrpIdx < Adc_ConfigPtr->NumGroups; GrpIdx++)
        {
            Adc_GroupStatus[GrpIdx] = ADC_IDLE;
            Adc_ResultBufferPtr[GrpIdx] = NULL_PTR;
        }

        Adc_LLD_Init(ConfigPtr);
        Adc_InitStatus = ADC_INIT_STATUS_INIT;
    }
}

FUNC(Std_ReturnType, ADC_CODE) Adc_SetupResultBuffer
(
    VAR(Adc_GroupType, AUTOMATIC) Group,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
)
{
    VAR(Std_ReturnType, ADC_VAR) ReturnValue = E_OK;

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ADC_INIT_STATUS_UNINIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_SETUPRESULTBUFFER_ID, ADC_E_UNINIT);
        ReturnValue = E_NOT_OK;
    }
    else if (Group >= Adc_ConfigPtr->NumGroups)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_SETUPRESULTBUFFER_ID, ADC_E_PARAM_GROUP);
        ReturnValue = E_NOT_OK;
    }
    else if (NULL_PTR == DataBufferPtr)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_SETUPRESULTBUFFER_ID, ADC_E_PARAM_POINTER);
        ReturnValue = E_NOT_OK;
    }
    else
#endif
    {
        Adc_ResultBufferPtr[Group] = DataBufferPtr;
    }

    return ReturnValue;
}

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_StartGroupConversion
(
    VAR(Adc_GroupType, AUTOMATIC) Group
)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ADC_INIT_STATUS_UNINIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STARTGROUPCONVERSION_ID, ADC_E_UNINIT);
    }
    else if (Group >= Adc_ConfigPtr->NumGroups)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STARTGROUPCONVERSION_ID, ADC_E_PARAM_GROUP);
    }
    else if (ADC_IDLE != Adc_GroupStatus[Group])
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STARTGROUPCONVERSION_ID, ADC_E_BUSY);
    }
    else if (NULL_PTR == Adc_ResultBufferPtr[Group])
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STARTGROUPCONVERSION_ID, ADC_E_BUFFER_UNINIT);
    }
    else
#endif
    {
        Adc_GroupStatus[Group] = ADC_BUSY;
        Adc_LLD_StartGroupConversion(&Adc_ConfigPtr->GroupConfigsPtr[Group]);
    }
}

FUNC(void, ADC_CODE) Adc_StopGroupConversion
(
    VAR(Adc_GroupType, AUTOMATIC) Group
)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ADC_INIT_STATUS_UNINIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STOPGROUPCONVERSION_ID, ADC_E_UNINIT);
    }
    else if (Group >= Adc_ConfigPtr->NumGroups)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STOPGROUPCONVERSION_ID, ADC_E_PARAM_GROUP);
    }
    else if (ADC_IDLE == Adc_GroupStatus[Group])
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_STOPGROUPCONVERSION_ID, ADC_E_IDLE);
    }
    else
#endif
    {
        Adc_LLD_StopGroupConversion(&Adc_ConfigPtr->GroupConfigsPtr[Group]); 
        Adc_GroupStatus[Group] = ADC_IDLE;
    }
}
#endif



#if (ADC_READ_GROUP_API == STD_ON)
FUNC(Std_ReturnType, ADC_CODE) Adc_ReadGroup
(
    VAR(Adc_GroupType, AUTOMATIC) Group,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
)
{
    Std_ReturnType ReturnValue = E_OK;

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ADC_INIT_STATUS_UNINIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_READGROUP_ID, ADC_E_UNINIT);
        ReturnValue = E_NOT_OK;
    }
    else if (Group >= Adc_ConfigPtr->NumGroups)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_READGROUP_ID, ADC_E_PARAM_GROUP);
        ReturnValue = E_NOT_OK;
    }
    else if (NULL_PTR == DataBufferPtr)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_READGROUP_ID, ADC_E_PARAM_POINTER);
        ReturnValue = E_NOT_OK;
    }
    else if (NULL_PTR == Adc_ResultBufferPtr[Group])
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_READGROUP_ID, ADC_E_BUFFER_UNINIT);
        ReturnValue = E_NOT_OK;
    }
    else if (ADC_IDLE == Adc_GroupStatus[Group])
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_READGROUP_ID, ADC_E_IDLE);
        ReturnValue = E_NOT_OK;
    }
    else
#endif
    {
        Adc_LLD_ReadGroup(&Adc_ConfigPtr->GroupConfigsPtr[Group], DataBufferPtr);
    }
    return ReturnValue;
}
#endif



FUNC(Adc_StatusType, ADC_CODE) Adc_GetGroupStatus
(
    VAR(Adc_GroupType, AUTOMATIC) Group
)
{
    VAR(Adc_StatusType, ADC_VAR) Status = ADC_IDLE;

#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (ADC_INIT_STATUS_UNINIT == Adc_InitStatus)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_GETGROUPSTATUS_ID, ADC_E_UNINIT);
    }
    else if (Group >= Adc_ConfigPtr->NumGroups)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_GETGROUPSTATUS_ID, ADC_E_PARAM_GROUP);
    }
    else
#endif
    {
        Status = Adc_GroupStatus[Group];
    }

    return Status;
}

#if (ADC_VERSION_INFO_API == STD_ON)
FUNC(void, ADC_CODE) Adc_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, ADC_APPL_DATA) versioninfo
)
{
#if (ADC_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR == versioninfo)
    {
        Det_ReportError((uint16)ADC_MODULE_ID, ADC_INSTANCE_ID,
                        ADC_GETVERSIONINFO_ID, ADC_E_PARAM_POINTER);
    }
    else
#endif
    {
        versioninfo->vendorID = (uint16)ADC_VENDOR_ID;
        versioninfo->moduleID = (uint16)ADC_MODULE_ID;
        versioninfo->sw_major_version = (uint8)ADC_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)ADC_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)ADC_SW_PATCH_VERSION;
    }
}
#endif

#define ADC_STOP_SEC_CODE
#include "MemMap.h"