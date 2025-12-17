/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Can.h"
#include "Can_Cfg.h"


/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_VENDOR_ID_PBCFG_C                      0x0000
#define CAN_MODULE_ID_PBCFG_C                      80

#define CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C       4
#define CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C       11
#define CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C    0

#define CAN_SW_MAJOR_VERSION_PBCFG_C               1
#define CAN_SW_MINOR_VERSION_PBCFG_C               0
#define CAN_SW_PATCH_VERSION_PBCFG_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if (CAN_VENDOR_ID_PBCFG_C != CAN_VENDOR_ID)
    #error "Can_PBcfg.c and Can.h have different vendor ids"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != CAN_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C    != CAN_AR_RELEASE_MINOR_VERSION) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can_PBcfg.c and Can.h are different"
#endif

#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_SW_MAJOR_VERSION) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_SW_MINOR_VERSION) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_SW_PATCH_VERSION))
    #error "Software Version Numbers of Can_PBcfg.c and Can.h are different"
#endif



#if (CAN_VENDOR_ID_PBCFG_C != CAN_VENDOR_ID_CFG)
    #error "Can_PBcfg.c and Can_Cfg.h have different vendor ids"
#endif

#if ((CAN_AR_RELEASE_MAJOR_VERSION_PBCFG_C    != CAN_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CAN_AR_RELEASE_MINOR_VERSION_PBCFG_C    != CAN_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CAN_AR_RELEASE_REVISION_VERSION_PBCFG_C != CAN_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Can_PBcfg.c and Can_Cfg.h are different"
#endif

#if ((CAN_SW_MAJOR_VERSION_PBCFG_C != CAN_SW_MAJOR_VERSION_CFG) || \
     (CAN_SW_MINOR_VERSION_PBCFG_C != CAN_SW_MINOR_VERSION_CFG) || \
     (CAN_SW_PATCH_VERSION_PBCFG_C != CAN_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Can_PBcfg.c and Can_Cfg.h are different"
#endif


/*==================================================================================================
* GLOBAL VARIABLES
==================================================================================================*/


#define SYNCJUMPWIDTH_SHIFT 25U
#define PRESCALER_SHIFT 16U
#define TSEG1_SHIFT 8U
#define TSEG2_SHIFT 0U


static CONST(Can_ObjectConfigType, CAN_CONST) ObjectConfigs_PB[CAN_MAXOBJCOUNT] =
{
    {
        .HWObjID       = CanConf_CanHwObj_OUT_HwObj_CAN00_TxBuffer,
        .ControllerId  = CanConf_CanController_CAN00,
        .ObjType       = CAN_TRANSMIT,
        .BufferOffset  = 0x0u,
        .CanId         = 0x111u
    },
    {
        .HWObjID        = CanConf_CanHwObj_OUT_HwObj_CAN00_RxBuffer,
        .ControllerId   = CanConf_CanController_CAN00,
        .ObjType        = CAN_RECEIVE_BUFFER,
        .BufferOffset   = 0x0u,
        .CanId          = 0x222u
    },
    {
        .HWObjID        = CanConf_CanHwObj_OUT_HwObj_CAN00_RxFifo,
        .ControllerId   = CanConf_CanController_CAN00,
        .ObjType        = CAN_RECEIVE_FIFO0,
        .BufferOffset   = CAN_USE_FIFO0,
        .CanId          = 0x333u
    }
};


static CONST(Can_ControllerBaudrateConfigType, CAN_CONST) ControllerBaudrateCfgSet[CAN_CFGSET_MAX_BAUDRATE] = 
{
    {
        .ControlRegister = ((uint32)(10U << SYNCJUMPWIDTH_SHIFT) |
                           (uint32)(0 << PRESCALER_SHIFT) |
                           (uint32)(139 << TSEG1_SHIFT) |
                           (uint32)(20 << TSEG2_SHIFT)),
        .ControllerBaudRate = 500U
    },
    {
        .ControlRegister = ((uint32)(5U << SYNCJUMPWIDTH_SHIFT) |
                           (uint32)(0 << PRESCALER_SHIFT) |
                           (uint32)(69 << TSEG1_SHIFT) |
                           (uint32)(10 << TSEG2_SHIFT)),
        .ControllerBaudRate = 1000U
    }
};


static CONST(Can_ControllerDescriptorType, CAN_CONST) ControlerDescriptors_PB[CAN_MAXCONTROLLERCOUNT] =
{
    {
        .ControllerModule               = 0U,
        .ControllerNode                 = 0U,
        .ControllerRxSel                = 1U,
        .DefaultBaudRateIndex           = 0U,
        .ControllerBaudrateConfigsPtr   = &ControllerBaudrateCfgSet[0],
        .RxFifo0Config = 
        {
            .RxFifoMode = CAN_RX_FIFO_BLOCKING,
            .FilterId1  = CAN_FILTER_NOT_USED,
            .FilterId2  = CAN_FILTER_NOT_USED
        },
        .RxBufferProcessingGroup                  = CAN_POLLING,
        .TxProcessingGroup                        = CAN_POLLING
    }
};


CONST(Can_ConfigType, CAN_CONST) CanConfigSet =
{
    .Can_ControllersConfigured = CAN_MAXCONTROLLERCOUNT,
    .ControllerConfigsPtr     = &ControlerDescriptors_PB[0],
    .ObjConfigContainer = 
    {
        .ObjectConfigsPtr = &ObjectConfigs_PB[0],
        .ObjectConfigCount = CAN_MAXOBJCOUNT
    }
};