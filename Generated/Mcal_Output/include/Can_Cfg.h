#ifndef CAN_CFG_H
#define CAN_CFG_H

/*==================================================================================================
* FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_VENDOR_ID_CFG                       0x0000
#define CAN_MODULE_ID_CFG                       80

#define CAN_AR_RELEASE_MAJOR_VERSION_CFG        4
#define CAN_AR_RELEASE_MINOR_VERSION_CFG        11
#define CAN_AR_RELEASE_REVISION_VERSION_CFG     0

#define CAN_SW_MAJOR_VERSION_CFG                1
#define CAN_SW_MINOR_VERSION_CFG                0
#define CAN_SW_PATCH_VERSION_CFG                0

/*==================================================================================================
* CONFIGURATION DEFINES
==================================================================================================*/
#define CAN_DEV_ERROR_DETECT                (STD_ON)
#define CAN_VERSION_INFO_API                (STD_ON)
#define CAN_SET_BAUDRATE_API                (STD_ON)
#define CAN_MULTIPLEXED_TRANSMISSION        (STD_OFF)
#define CAN_WAKEUP_SUPPORT                  (STD_OFF)
#define CAN_PUBLIC_ICOM_SUPPORT             (STD_OFF)

#define CAN_INSTANCE (0U)


#define CAN_MAXCONTROLLERCOUNT                       1U
#define CanConf_CanController_CAN00                 ((uint8)0U)

#define CAN_MAXOBJCOUNT                              3U
#define CanConf_CanHwObj_OUT_HwObj_CAN00_TxBuffer   (0U)
#define CanConf_CanHwObj_OUT_HwObj_CAN00_RxBuffer   (1U)
#define CanConf_CanHwObj_OUT_HwObj_CAN00_RxFifo     (2U)


#define CAN_CFGSET_MAX_BAUDRATE         2U

#define CAN_MAX_RXBUFFER_COUNT          64U
#define CAN_MAX_FILTER_COUNT            128U

#define CAN_FILTER_START_ADDRESS 0u
#define CAN_RXFIFO0_START_ADDRESS (CAN_FILTER_START_ADDRESS + CAN_MAX_FILTER_COUNT * 4u)
#define CAN_RXFIFO0_SIZE 2u
#define CAN_RXBUFFER_START_ADDRESS (CAN_RXFIFO0_START_ADDRESS + CAN_RXFIFO0_SIZE * 16u)
#define CAN_TXBUFFER_START_ADDRESS (CAN_RXBUFFER_START_ADDRESS + CAN_MAX_RXBUFFER_COUNT * 16u)


#endif /* CAN_CFG_H */