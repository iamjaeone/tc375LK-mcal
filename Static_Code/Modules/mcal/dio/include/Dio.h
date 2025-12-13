#ifndef DIO_H
#define DIO_H

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define DIO_VENDOR_ID                      0x0000
#define DIO_MODULE_ID                      120

#define DIO_AR_RELEASE_MAJOR_VERSION       4
#define DIO_AR_RELEASE_MINOR_VERSION       11
#define DIO_AR_RELEASE_REVISION_VERSION    0

#define DIO_SW_MAJOR_VERSION               1
#define DIO_SW_MINOR_VERSION               0
#define DIO_SW_PATCH_VERSION               0

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

#include "Dio_Cfg.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (DIO_VENDOR_ID != DIO_VENDOR_ID_CFG)
#error "Dio.h and Dio_Cfg.h have different vendor ids"
#endif

#if ((DIO_AR_RELEASE_MAJOR_VERSION    != DIO_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (DIO_AR_RELEASE_MINOR_VERSION    != DIO_AR_RELEASE_MINOR_VERSION_CFG) || \
     (DIO_AR_RELEASE_REVISION_VERSION != DIO_AR_RELEASE_REVISION_VERSION_CFG))
#error "AutoSar Version Numbers of Dio.h and Dio_Cfg.h are different"
#endif

#if ((DIO_SW_MAJOR_VERSION != DIO_SW_MAJOR_VERSION_CFG) || \
     (DIO_SW_MINOR_VERSION != DIO_SW_MINOR_VERSION_CFG) || \
     (DIO_SW_PATCH_VERSION != DIO_SW_PATCH_VERSION_CFG))
#error "Software Version Numbers of Dio.h and Dio_Cfg.h are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/* Development error codes */
#define DIO_INSTANCE_ID                         ((uint8)0x00)

#define DIO_E_PARAM_INVALID_CHANNEL_ID          ((uint8)0x0A)
#define DIO_E_PARAM_CONFIG                      ((uint8)0x10)
#define DIO_E_PARAM_INVALID_PORT_ID             ((uint8)0x14)
#define DIO_E_PARAM_INVALID_GROUP_ID            ((uint8)0x1F)
#define DIO_E_PARAM_POINTER                     ((uint8)0x20)

/* Standard Service IDs [SWS_Dio_00133] ~ [SWS_Dio_00300] */
#define DIO_READCHANNEL_ID              ((uint8)0x00)
#define DIO_WRITECHANNEL_ID             ((uint8)0x01)
#define DIO_READPORT_ID                 ((uint8)0x02)
#define DIO_WRITEPORT_ID                ((uint8)0x03)
#define DIO_READCHANNELGROUP_ID         ((uint8)0x04)
#define DIO_WRITECHANNELGROUP_ID        ((uint8)0x05)

/* Optional Service IDs */
#define DIO_FLIPCHANNEL_ID              ((uint8)0x11)
#define DIO_GETVERSIONINFO_ID           ((uint8)0x12)
#define DIO_MASKEDWRITEPORT_ID          ((uint8)0x13)


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef uint16 Dio_ChannelType;
typedef uint8 Dio_PortType;

typedef struct
{
    VAR(uint16, DIO_VAR) mask;
    VAR(uint8, DIO_VAR) offset;
    VAR(Dio_PortType, DIO_VAR) port;
} Dio_ChannelGroupType;

typedef uint8 Dio_LevelType;
typedef uint16 Dio_PortLevelType;


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define DIO_START_SEC_CODE
#include "MemMap.h"


FUNC(Dio_LevelType, DIO_CODE) Dio_ReadChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
);


FUNC(void, DIO_CODE) Dio_WriteChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId,
    CONST(Dio_LevelType, AUTOMATIC) Level
);


FUNC(Dio_PortLevelType, DIO_CODE) Dio_ReadPort
(
    CONST(Dio_PortType, AUTOMATIC) PortId
);

FUNC(void, DIO_CODE) Dio_WritePort
(
    CONST(Dio_PortType, AUTOMATIC) PortId,
    CONST(Dio_PortLevelType, AUTOMATIC) Level
);


FUNC(Dio_PortLevelType, DIO_CODE) Dio_ReadChannelGroup
(
  P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr
);

FUNC(void, DIO_CODE) Dio_WriteChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr,
    CONST(Dio_PortLevelType, AUTOMATIC) Level
);


#if DIO_VERSION_INFO_API == STD_ON
FUNC(void, DIO_CODE) Dio_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, DIO_APPL_DATA) versioninfo
);
#endif /* DIO_VERSION_INFO_API == STD_ON */


#if DIO_FLIP_CHANNEL_API == STD_ON
FUNC(Dio_LevelType, DIO_CODE) Dio_FlipChannel
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
);
#endif /* DIO_FLIP_CHANNEL_API == STD_ON */




#if (DIO_MASKED_WRITE_PORT_API == STD_ON)
FUNC(void, DIO_CODE) Dio_MaskedWritePort
(
    CONST(Dio_PortType, AUTOMATIC) PortId,
    CONST(Dio_PortLevelType, AUTOMATIC) Level,
    CONST(Dio_PortLevelType, AUTOMATIC) Mask
);
#endif /* DIO_MASKED_WRITE_PORT_API == STD_ON */

#define DIO_STOP_SEC_CODE
#include "MemMap.h"

#endif /* DIO_H */