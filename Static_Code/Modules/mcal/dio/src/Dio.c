
/*==================================================================================================
*                                       Include Files
==================================================================================================*/

#include "Dio.h"
#include "Dio_LLD.h"

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define DIO_VENDOR_ID_C                      0x0000
#define DIO_MODULE_ID_C                      120

#define DIO_AR_RELEASE_MAJOR_VERSION_C       4
#define DIO_AR_RELEASE_MINOR_VERSION_C       11
#define DIO_AR_RELEASE_REVISION_VERSION_C    0

#define DIO_SW_MAJOR_VERSION_C               1
#define DIO_SW_MINOR_VERSION_C               0
#define DIO_SW_PATCH_VERSION_C               0

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (DIO_VENDOR_ID_C != DIO_VENDOR_ID)
    #error "Dio.c and Dio.h have different vendor ids"
#endif

#if ((DIO_AR_RELEASE_MAJOR_VERSION_C    != DIO_AR_RELEASE_MAJOR_VERSION) || \
     (DIO_AR_RELEASE_MINOR_VERSION_C    != DIO_AR_RELEASE_MINOR_VERSION) || \
     (DIO_AR_RELEASE_REVISION_VERSION_C != DIO_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Dio.c and Dio.h are different"
#endif

#if ((DIO_SW_MAJOR_VERSION_C != DIO_SW_MAJOR_VERSION) || \
     (DIO_SW_MINOR_VERSION_C != DIO_SW_MINOR_VERSION) || \
     (DIO_SW_PATCH_VERSION_C != DIO_SW_PATCH_VERSION))
    #error "Software Version Numbers of Dio.c and Dio.h are different"
#endif




#if (DIO_VENDOR_ID_C != DIO_VENDOR_ID_LLD)
    #error "Dio.c and Dio_LLD.h have different vendor ids"
#endif

#if ((DIO_AR_RELEASE_MAJOR_VERSION_C    != DIO_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (DIO_AR_RELEASE_MINOR_VERSION_C    != DIO_AR_RELEASE_MINOR_VERSION_LLD) || \
     (DIO_AR_RELEASE_REVISION_VERSION_C != DIO_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Dio.c and Dio_LLD.h are different"
#endif

#if ((DIO_SW_MAJOR_VERSION_C != DIO_SW_MAJOR_VERSION_LLD) || \
     (DIO_SW_MINOR_VERSION_C != DIO_SW_MINOR_VERSION_LLD) || \
     (DIO_SW_PATCH_VERSION_C != DIO_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Dio.c and Dio_LLD.h are different"
#endif



#if (DIO_DEV_ERROR_DETECT == STD_ON)
    #if ((DIO_AR_RELEASE_MAJOR_VERSION_C    != DET_AR_RELEASE_MAJOR_VERSION) || \
         (DIO_AR_RELEASE_MINOR_VERSION_C    != DET_AR_RELEASE_MINOR_VERSION) || \
         (DIO_AR_RELEASE_REVISION_VERSION_C != DET_AR_RELEASE_REVISION_VERSION))
        #error "AutoSar Version Numbers of Dio.c and Det.h are different"
    #endif
#endif



/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/



/*==================================================================================================
*                                      LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      FUNCTIONS DEFINITION
==================================================================================================*/

#define DIO_START_SEC_CODE
#include "MemMap.h"


#if (DIO_VERSION_INFO_API == STD_ON)
FUNC(void, DIO_CODE) Dio_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, DIO_APPL_DATA) versioninfo
)
{
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (NULL_PTR == versioninfo)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_GETVERSIONINFO_ID,
                        DIO_E_PARAM_POINTER);
    }
    else
#endif /* DIO_DEV_ERROR_DETECT == STD_ON */
    {
        versioninfo->vendorID = (uint16)DIO_VENDOR_ID;
        versioninfo->moduleID = (uint16)DIO_MODULE_ID;
        versioninfo->sw_major_version = (uint8)DIO_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)DIO_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)DIO_SW_PATCH_VERSION;
    }
}
#endif /* DIO_VERSION_INFO_API == STD_ON */


FUNC(Dio_LevelType, DIO_CODE) Dio_ReadChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
)
{
    VAR(Dio_LevelType, AUTOMATIC) value = (Dio_LevelType) STD_LOW;
    
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckChannelValid(ChannelId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_READCHANNEL_ID,DIO_E_PARAM_INVALID_CHANNEL_ID);
    }
    else
#endif /* DIO_DEV_ERROR_DETECT */
    {
        value = Dio_LLD_ReadChannel(ChannelId);
    }
    return value;
}

FUNC(void, DIO_CODE) Dio_WriteChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId,
    CONST(Dio_LevelType, AUTOMATIC) Level
)
{
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckChannelValid(ChannelId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_WRITECHANNEL_ID,DIO_E_PARAM_INVALID_CHANNEL_ID);
    }
    else
#endif /* DIO_DEV_ERROR_DETECT */
    {
        Dio_LLD_WriteChannel(ChannelId, Level);
    }
}

#if (DIO_FLIP_CHANNEL_API == STD_ON)
FUNC(Dio_LevelType, DIO_CODE) Dio_FlipChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
)
{
    VAR(Dio_LevelType, AUTOMATIC) value = (Dio_LevelType) STD_LOW;

#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckChannelValid(ChannelId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_FLIPCHANNEL_ID,DIO_E_PARAM_INVALID_CHANNEL_ID);
    }
    else
#endif /* DIO_DEV_ERROR_DETECT */
    {
        value = Dio_LLD_FlipChannel(ChannelId);
    }
    return value;
}
#endif /* DIO_FLIP_CHANNEL_API == STD_ON */

FUNC(Dio_PortLevelType, DIO_CODE) Dio_ReadPort
(
    CONST(Dio_PortType, AUTOMATIC) PortId
)
{
    VAR(Dio_PortLevelType, AUTOMATIC) value = (Dio_PortLevelType) STD_LOW;
    
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckPortValid(PortId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_READPORT_ID,DIO_E_PARAM_INVALID_PORT_ID);
    }
    else
#endif
    {
        value = Dio_LLD_ReadPort(PortId);
    }
    return value;
}

FUNC(void, DIO_CODE) Dio_WritePort
(
    CONST(Dio_PortType, AUTOMATIC) PortId,
    CONST(Dio_PortLevelType, AUTOMATIC) Level
)
{
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckPortValid(PortId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_WRITEPORT_ID, DIO_E_PARAM_INVALID_PORT_ID);
    }
    else
#endif
    {
        Dio_LLD_WritePort(PortId, Level);
    }
}


FUNC(Dio_PortLevelType, DIO_CODE) Dio_ReadChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr
)
{
    VAR(Dio_PortLevelType, AUTOMATIC) value = (Dio_PortLevelType) STD_LOW;

#if DIO_DEV_ERROR_DETECT == STD_ON
    if (NULL_PTR == ChannelGroupIdPtr)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_READCHANNELGROUP_ID,
                        DIO_E_PARAM_INVALID_GROUP_ID);
    }
    /* Check Port ID */
    else
    {
        if (Dio_LLD_CheckPortValid((ChannelGroupIdPtr)->port) == FALSE)
        {
            Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                            DIO_READCHANNELGROUP_ID,
                            DIO_E_PARAM_INVALID_PORT_ID);
        }
        else
#endif
        {
            value = Dio_LLD_ReadChannelGroup(ChannelGroupIdPtr);
        }
#if DIO_DEV_ERROR_DETECT == STD_ON
    }
#endif
    return value;
}



FUNC(void, DIO_CODE) Dio_WriteChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr,
    CONST(Dio_PortLevelType,AUTOMATIC) Level
)
{
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (NULL_PTR == ChannelGroupIdPtr)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_WRITECHANNELGROUP_ID,
                        DIO_E_PARAM_INVALID_GROUP_ID);
    }
    else
    {
        if (Dio_LLD_CheckPortValid((ChannelGroupIdPtr)->port) == FALSE)
        {
            Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                            DIO_WRITECHANNELGROUP_ID,
                            DIO_E_PARAM_INVALID_PORT_ID);
        }
        else 
#endif
        {
            Dio_LLD_WriteChannelGroup(ChannelGroupIdPtr, Level);
        }
#if DIO_DEV_ERROR_DETECT == STD_ON
    }
#endif
}

#if (DIO_MASKED_WRITE_PORT_API == STD_ON)
FUNC(void, DIO_CODE) Dio_MaskedWritePort
(
    CONST(Dio_PortType, AUTOMATIC) PortId,
    CONST(Dio_PortLevelType, AUTOMATIC) Level,
    CONST(Dio_PortLevelType, AUTOMATIC) Mask
)
{
#if DIO_DEV_ERROR_DETECT == STD_ON
    if (Dio_LLD_CheckPortValid(PortId) == FALSE)
    {
        Det_ReportError((uint16) DIO_MODULE_ID, DIO_INSTANCE_ID,
                        DIO_MASKEDWRITEPORT_ID, DIO_E_PARAM_INVALID_PORT_ID);
    }
    else
#endif
    {
        Dio_LLD_MaskedWritePort(PortId, Level, Mask);
    }
}
#endif /* DIO_MASKED_WRITE_PORT_API == STD_ON */

#define DIO_STOP_SEC_CODE
#include "MemMap.h"
