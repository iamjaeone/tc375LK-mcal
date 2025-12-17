#ifndef PORT_CFG_H
#define PORT_CFG_H

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/

/*==================================================================================================
*                                 SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PORT_VENDOR_ID_CFG                      0x0000
#define PORT_MODULE_ID_CFG                      124

#define PORT_AR_RELEASE_MAJOR_VERSION_CFG       4
#define PORT_AR_RELEASE_MINOR_VERSION_CFG       11
#define PORT_AR_RELEASE_REVISION_VERSION_CFG    0

#define PORT_SW_MAJOR_VERSION_CFG               1
#define PORT_SW_MINOR_VERSION_CFG               0
#define PORT_SW_PATCH_VERSION_CFG               0

/*==================================================================================================
*                                  FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                                       Type Definitions
==================================================================================================*/

/*==================================================================================================
*                                       CONSTANTS
==================================================================================================*/

/* API Configuration */
#define PORT_DEV_ERROR_DETECT                   (STD_ON)
#define PORT_SET_PIN_DIRECTION_API              (STD_ON)
#define PORT_SET_PIN_MODE_API                   (STD_ON)
#define PORT_VERSION_INFO_API                   (STD_ON)

/* Port Pin Configuration */
#define PortConf_PortPin_PortContainer_0_PortPin_5 ((0x10 * 0 + 5))
#define PortConf_PortPin_PortContainer_0_PortPin_6 ((0x10 * 0 + 6))

// CAN pins
#define PortConf_PortPin_PortContainer_20_PortPin_8 ((0x10 * 20 + 8))
#define PortConf_PortPin_PortContainer_20_PortPin_6 ((0x10 * 20 + 6))


#define PORT_NUMBER_OF_PORT_PINS                (4u)


#endif /* PORT_CFG_H */