/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Adc_LLD.h"
#include "RegLock_LLD.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define ADC_VENDOR_ID_LLD_C                      0x0000
#define ADC_MODULE_ID_LLD_C                      123

#define ADC_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define ADC_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define ADC_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define ADC_SW_MAJOR_VERSION_LLD_C               1
#define ADC_SW_MINOR_VERSION_LLD_C               0
#define ADC_SW_PATCH_VERSION_LLD_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if ((ADC_AR_RELEASE_MAJOR_VERSION_LLD_C != ADC_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (ADC_AR_RELEASE_MINOR_VERSION_LLD_C != ADC_AR_RELEASE_MINOR_VERSION_LLD) || \
     (ADC_AR_RELEASE_REVISION_VERSION_LLD_C != ADC_AR_RELEASE_REVISION_VERSION_LLD) )
     #error "AUTOSAR Version Numbers of Adc_LLD.c and Adc_LLD.h are different"
#endif

#if ((ADC_SW_MAJOR_VERSION_LLD_C != ADC_SW_MAJOR_VERSION_LLD) || \
     (ADC_SW_PATCH_VERSION_LLD_C != ADC_SW_PATCH_VERSION_LLD) || \
     (ADC_SW_MINOR_VERSION_LLD_C != ADC_SW_MINOR_VERSION_LLD))
    #error "Software Version Numbers of Adc_LLD.c and Adc_LLD.h are different"
#endif

#if (ADC_VENDOR_ID_LLD_C != ADC_VENDOR_ID_LLD)
    #error "VENDOR ID for Adc_LLD.c and Adc_LLD.h is different"
#endif

/*==================================================================================================
* LOCAL MACROS
==================================================================================================*/

#define EVADC_BASE_ADDR 0xF0020000u
#define EVADC_CLC_OFFSET 0x0000u
#define EVADC_GLOBCFG_OFFSET 0x0080u

#define EVADC_ARBITRATION_CONFIG_OFFSET(group) (0x0480u + ((group) * 0x400u))
#define EVADC_ARBITRATION_PRIORITY_OFFSET(group)   (0x0484u + ((group) * 0x400u))

#define EVADC_QUEUE_INPUT_OFFSET(group, queue) (0x0510u + ((group) * 0x400u) + ((queue) * 0x20u))

#define EVADC_GROUP_CHANNEL_CONTROL_OFFSET(group, channelId) (0x0600u + ((group) * 0x400u) + ((channelId) * 0x4u))

#define EVADC_QUEUE_MODE_OFFSET(group, queue) (0x0504u + ((group) * 0x400u) + ((queue) * 0x20u))

#define EVADC_GROUP_RESULT_OFFSET(group, resReg) (0x0700u + ((group) * 0x400u) + ((resReg) * 0x4u))

/*==================================================================================================
* LOCAL FUNCTIONS
==================================================================================================*/

static void Adc_LLD_ClockEnable(void)
{
    RegLock_LLD_UnlockCpu();
    volatile uint32 *EVADC_CLC = (uint32 *)(EVADC_BASE_ADDR | EVADC_CLC_OFFSET);
    *EVADC_CLC = 0u; /* Clear the DISR bit and EDIS */
    RegLock_LLD_LockCpu();
    while((*EVADC_CLC & 0x2u) != 0u) {}
}

static void Adc_LLD_SetArbiterConfig(int group, int queue)
{
    volatile uint32 *EVADC_ARBITRATION_CONFIG = (uint32 *)(EVADC_BASE_ADDR | EVADC_ARBITRATION_CONFIG_OFFSET(group));
    volatile uint32 *EVADC_ARBITRATION_PRIORITY = (uint32 *)(EVADC_BASE_ADDR | EVADC_ARBITRATION_PRIORITY_OFFSET(group));

    *EVADC_ARBITRATION_CONFIG = 0x3u; /* Set Group Analog Converter as Normal operation (permanently on) */
    *EVADC_ARBITRATION_PRIORITY |= (1u << (24 + queue)); /* Enable Queue Input Source */
}

static void Adc_LLD_SetResultRegister(int group, int channel, int resReg)
{
    volatile uint32 *EVADC_QUEUE_MODE = (uint32 *)(EVADC_BASE_ADDR | EVADC_GROUP_CHANNEL_CONTROL_OFFSET(group, channel));
    *EVADC_QUEUE_MODE &= ~(0xFu << 16);
    *EVADC_QUEUE_MODE |= ((resReg & 0xFu) << 16);
}

static void Adc_LLD_InputChannelToQueue(int group, int queue, int channelId, boolean refill)
{
    volatile uint32 *EVADC_QUEUE_INPUT = (uint32 *)(EVADC_BASE_ADDR | EVADC_QUEUE_INPUT_OFFSET(group, queue));
    *EVADC_QUEUE_INPUT = (channelId & 0x1Fu) | (refill ? (1u << 5) : 0u);
}

static int Adc_LLD_GetResult(int group, int resReg)
{
    volatile uint32 *EVADC_RESULT = (uint32 *)(EVADC_BASE_ADDR | EVADC_GROUP_RESULT_OFFSET(group, resReg));
    return (int)(*EVADC_RESULT & 0xFFFu); /* Return the 12-bit result (default resolution) */
}

/*==================================================================================================
* GLOBAL FUNCTIONS
==================================================================================================*/

#define ADC_START_SEC_CODE
#include "MemMap.h"

FUNC(void, ADC_CODE) Adc_LLD_Init
(
    P2CONST(Adc_ConfigType, AUTOMATIC, ADC_APPL_CONST) ConfigPtr
)
{
    VAR(uint8, AUTOMATIC) GrpIdx;
    VAR(uint8, AUTOMATIC) ChIdx;
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupCfg;
    P2CONST(Adc_ChannelConfigType, AUTOMATIC, ADC_APPL_CONST) ChannelCfg;

    Adc_LLD_ClockEnable();

    for(GrpIdx = 0; GrpIdx < ConfigPtr->NumGroups; GrpIdx++)
    {
        GroupCfg = &ConfigPtr->GroupConfigsPtr[GrpIdx];

        for(ChIdx = 0; ChIdx < GroupCfg->NumChannels; ChIdx++)
        {
            ChannelCfg = &GroupCfg->ChannelConfigsPtr[ChIdx];
            Adc_LLD_SetArbiterConfig(GroupCfg->HwGroupId, ChannelCfg->HwQueueId);
            Adc_LLD_SetResultRegister(GroupCfg->HwGroupId, ChannelCfg->HwChannelId, ChannelCfg->HwResultRegId);
            if(ChannelCfg -> ConversionMode == ADC_CONV_MODE_CONTINUOUS)
            {
                Adc_LLD_InputChannelToQueue(GroupCfg->HwGroupId, ChannelCfg->HwQueueId, ChannelCfg->HwChannelId, TRUE);
            }
        }
    }
}

#if (ADC_ENABLE_START_STOP_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_LLD_StartGroupConversion
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr
)
{
    VAR(uint8, AUTOMATIC) ChIdx;
    P2CONST(Adc_ChannelConfigType, AUTOMATIC, ADC_APPL_CONST) ChannelCfg;

    for(ChIdx = 0; ChIdx < GroupPtr->NumChannels; ChIdx++)
    {
        ChannelCfg = &GroupPtr->ChannelConfigsPtr[ChIdx];
        volatile uint32 *EVADC_QUEUE_MODE = (uint32 *)(EVADC_BASE_ADDR | (EVADC_QUEUE_MODE_OFFSET(GroupPtr->HwGroupId, ChannelCfg->HwQueueId)));
        
        Adc_LLD_InputChannelToQueue(
            GroupPtr->HwGroupId,
            ChannelCfg->HwQueueId,
            ChannelCfg->HwChannelId,
            ((ChannelCfg -> ConversionMode == ADC_CONV_MODE_CONTINUOUS) ? TRUE : FALSE)
        );
        *EVADC_QUEUE_MODE = 0x1u;
    }
}

FUNC(void, ADC_CODE) Adc_LLD_StopGroupConversion
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr
)
{
    VAR(uint8, AUTOMATIC) ChIdx;
    P2CONST(Adc_ChannelConfigType, AUTOMATIC, ADC_APPL_CONST) ChannelCfg;

    for(ChIdx = 0; ChIdx < GroupPtr->NumChannels; ChIdx++)
    {
        ChannelCfg = &GroupPtr->ChannelConfigsPtr[ChIdx];
        volatile uint32 *EVADC_QUEUE_MODE = (uint32 *)(EVADC_BASE_ADDR | (EVADC_QUEUE_MODE_OFFSET(GroupPtr->HwGroupId, ChannelCfg->HwQueueId)));
        *EVADC_QUEUE_MODE = (0x0u | 1 << 10);
    }
}
#endif

#if (ADC_READ_GROUP_API == STD_ON)
FUNC(void, ADC_CODE) Adc_LLD_ReadGroup
(
    P2CONST(Adc_GroupConfigType, AUTOMATIC, ADC_APPL_CONST) GroupPtr,
    P2VAR(Adc_ValueGroupType, AUTOMATIC, ADC_APPL_DATA) DataBufferPtr
)
{
    VAR(uint8, AUTOMATIC) ChIdx;
    P2CONST(Adc_ChannelConfigType, AUTOMATIC, ADC_APPL_CONST) ChannelCfg;

    for(ChIdx = 0; ChIdx < GroupPtr->NumChannels; ChIdx++)
    {
        ChannelCfg = &GroupPtr->ChannelConfigsPtr[ChIdx];
        DataBufferPtr[ChIdx] = (Adc_ValueGroupType)Adc_LLD_GetResult(GroupPtr->HwGroupId, ChannelCfg->HwResultRegId);
    }
}
#endif


#define ADC_STOP_SEC_CODE
#include "MemMap.h"