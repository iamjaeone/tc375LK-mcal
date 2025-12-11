#ifndef DIO_CFG_H
#define DIO_CFG_H


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define DIO_VENDOR_ID_CFG                      0x0000
#define DIO_MODULE_ID_CFG                      120

#define DIO_AR_RELEASE_MAJOR_VERSION_CFG       4
#define DIO_AR_RELEASE_MINOR_VERSION_CFG       11
#define DIO_AR_RELEASE_REVISION_VERSION_CFG    0

#define DIO_SW_MAJOR_VERSION_CFG               1
#define DIO_SW_MINOR_VERSION_CFG               0
#define DIO_SW_PATCH_VERSION_CFG               0

/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/

#include "Std_Types.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/


#if ((DIO_AR_RELEASE_MAJOR_VERSION_CFG    != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (DIO_AR_RELEASE_MINOR_VERSION_CFG    != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (DIO_AR_RELEASE_REVISION_VERSION_CFG != STD_TYPES_AR_RELEASE_REVISION_VERSION))
#error "AutoSar Version Numbers of Dio_Cfg.h and Std_Types.h are different"
#endif


/*==================================================================================================
*                                          Type Definitions
==================================================================================================*/

typedef uint16 Dio_ChannelType;

typedef uint8 Dio_PortType;



/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/* API Configuration */
#define DIO_DEV_ERROR_DETECT        (STD_ON)
#define DIO_VERSION_INFO_API        (STD_ON)
#define DIO_FLIP_CHANNEL_API        (STD_ON)
#define DIO_MASKED_WRITE_PORT_API     (STD_ON)

/* Port Configuration */
#define DioConf_DioPort_DioPort_0  (Dio_PortType)0x000

/* Channel Configuration */
#define DioConf_DioChannel_DioPort_0_DioPin_5 (Dio_ChannelType) (0x10 * 0 + 5)
#define DioConf_DioChannel_DioPort_0_DioPin_6 (Dio_ChannelType) (0x10 * 0 + 6)

#endif /* DIO_CFG_H */