#ifndef DIO_LLD_H
#define DIO_LLD_H


/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

#include "Dio.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/


#define DIO_VENDOR_ID_LLD                      0x0000
#define DIO_MODULE_ID_LLD                      120

#define DIO_AR_RELEASE_MAJOR_VERSION_LLD       4
#define DIO_AR_RELEASE_MINOR_VERSION_LLD       11
#define DIO_AR_RELEASE_REVISION_VERSION_LLD    0

#define DIO_SW_MAJOR_VERSION_LLD               1
#define DIO_SW_MINOR_VERSION_LLD               0
#define DIO_SW_PATCH_VERSION_LLD               0


/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/


#if (DIO_VENDOR_ID_LLD != DIO_VENDOR_ID)
#error "Dio_LLD.h and Dio.h have different vendor ids"
#endif
#if ((DIO_AR_RELEASE_MAJOR_VERSION_LLD    != DIO_AR_RELEASE_MAJOR_VERSION) || \
     (DIO_AR_RELEASE_MINOR_VERSION_LLD    != DIO_AR_RELEASE_MINOR_VERSION) || \
     (DIO_AR_RELEASE_REVISION_VERSION_LLD != DIO_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Dio_LLD.h and Dio.h are different"
#endif
#if ((DIO_SW_MAJOR_VERSION_LLD != DIO_SW_MAJOR_VERSION) || \
     (DIO_SW_MINOR_VERSION_LLD != DIO_SW_MINOR_VERSION) || \
     (DIO_SW_PATCH_VERSION_LLD != DIO_SW_PATCH_VERSION))
#error "Software Version Numbers of Dio_LLD.h and Dio.h are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


#define DIO_CHANNEL_INTERVALS 2
#define DIO_PORT_INTERVALS 2

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define DIO_START_SEC_CODE
#include "MemMap.h"


#if (DIO_DEV_ERROR_DETECT == STD_ON)

FUNC(boolean, DIO_CODE) Dio_LLD_CheckChannelValid
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
);

FUNC(boolean, DIO_CODE) Dio_LLD_CheckPortValid
(
    CONST(Dio_PortType, AUTOMATIC) PortId
);
#endif /* DIO_DEV_ERROR_DETECT == STD_ON */


FUNC(Dio_LevelType, DIO_CODE) Dio_LLD_ReadChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId
);

FUNC(void, DIO_CODE) Dio_LLD_WriteChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId,
    CONST(Dio_LevelType, DIO_CONST) Level
);

#if DIO_FLIP_CHANNEL_API == STD_ON
FUNC(Dio_LevelType, DIO_CODE) Dio_LLD_FlipChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId
);
#endif /* DIO_FLIP_CHANNEL_API */

FUNC(Dio_PortLevelType, DIO_CODE) Dio_LLD_ReadPort
(
    CONST(Dio_PortType, DIO_CONST) PortId
);

FUNC(void, DIO_CODE) Dio_LLD_WritePort
(
    CONST(Dio_PortType, DIO_CONST) PortId,
    CONST(Dio_PortLevelType, DIO_CONST) Level
);

FUNC(Dio_PortLevelType, DIO_CODE) Dio_LLD_ReadChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr
);

FUNC(void, DIO_CODE) Dio_LLD_WriteChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr,
    CONST(Dio_PortLevelType, DIO_CONST) Level
);

#if DIO_MASKED_WRITE_PORT_API == STD_ON
FUNC(void, DIO_CODE) Dio_LLD_MaskedWritePort
(
    CONST(Dio_PortType, DIO_CONST) PortId,
    CONST(Dio_PortLevelType, DIO_CONST) Level,
    CONST(Dio_PortLevelType, DIO_CONST) Mask
);
#endif /* DIO_MASKED_WRITE_PORT_API */

#define DIO_STOP_SEC_CODE
#include "MemMap.h"

#endif /* DIO_LLD_H */
