/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/

#include "Pwm_LLD.h"
#include "RegLock_LLD.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PWM_VENDOR_ID_LLD_C                      0x0000
#define PWM_MODULE_ID_LLD_C                      121

#define PWM_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define PWM_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define PWM_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define PWM_SW_MAJOR_VERSION_LLD_C               1
#define PWM_SW_MINOR_VERSION_LLD_C               0
#define PWM_SW_PATCH_VERSION_LLD_C               0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if ((PWM_AR_RELEASE_MAJOR_VERSION_LLD_C != PWM_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (PWM_AR_RELEASE_MINOR_VERSION_LLD_C != PWM_AR_RELEASE_MINOR_VERSION_LLD) || \
     (PWM_AR_RELEASE_REVISION_VERSION_LLD_C != PWM_AR_RELEASE_REVISION_VERSION_LLD) )
     #error "AUTOSAR Version Numbers of Pwm_LLD.c and Pwm_LLD.h are different"
#endif

#if ((PWM_SW_MAJOR_VERSION_LLD_C != PWM_SW_MAJOR_VERSION_LLD) || \
     (PWM_SW_PATCH_VERSION_LLD_C != PWM_SW_PATCH_VERSION_LLD) || \
     (PWM_SW_MINOR_VERSION_LLD_C != PWM_SW_MINOR_VERSION_LLD))
    #error "Software Version Numbers of Pwm_LLD.c and Pwm_LLD.h are different"
#endif

#if (PWM_VENDOR_ID_LLD_C != PWM_VENDOR_ID_LLD)
    #error "VENDOR ID for Pwm_LLD.c and Pwm_LLD.h is different"
#endif

/*==================================================================================================
* LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

typedef union
{
    struct{
        uint32 MODE: 2;
        uint32 Not_used: 1;
        uint32 ARU_EN: 1;
        uint32 ADL: 2;
        uint32 BITREV: 1;
        uint32 SR0_TRIG: 1;
        uint32 Not_used1: 3;
        uint32 SL: 1;
        uint32 CLK_SRC_SR: 4;
        uint32 ECLK_SRC: 1;
        uint32 Not_used2: 1;
        uint32 TRIG_PULSE: 1;
        uint32 UDMODE: 2;
        uint32 RST_CCU0: 1;
        uint32 OSM_TRIG: 1;
        uint32 EXT_TRIG: 1;
        uint32 EXTTRIGOUT: 1;
        uint32 TRIGOUT: 1;
        uint32 Not_used3: 1;
        uint32 OSM: 1;
        uint32 Not_used4: 1;
        uint32 Resered: 1;
        uint32 EXT_FUPD: 1;
        uint32 Not_used5: 1;
        uint32 FREEZE: 1;
    } B;
    uint32 U;
} Gtm_AtomChCtrlSompReg;

/*==================================================================================================
* LOCAL MACROS
==================================================================================================*/

#define GTM_BASE_ADDR           0xF0100000u
#define GTM_REG(offset)         (*(volatile uint32*)(GTM_BASE_ADDR + (offset)))

/* Global Registers */
#define GTM_CLC_OFFSET          0x09FD00u
#define GTM_CLS_CLK_CFG_OFFSET  0x0000B0u
#define GTM_CMU_CLK_EN_OFFSET   0x000300u
#define GTM_CMU_CLK_CTRL_OFFSET(clk) (0x00030C + (clk * 4u))

/* ATOM Registers */
#define GTM_ATOM_CH_ADDR(atom, ch, reg) (0xE8000u + ((uint32)(atom) * 0x800u) + ((uint32)(ch) * 0x80u) + (reg))
#define GTM_ATOM_CTRL_OFFSET    0x04u
#define GTM_ATOM_SR0_OFFSET     0x08u
#define GTM_ATOM_SR1_OFFSET     0x0Cu
#define GTM_ATOM_CM0_OFFSET     0x10u
#define GTM_ATOM_CM1_OFFSET     0x14u

/* ATOM AGC Registers */
#define GTM_ATOM_AGC_ADDR(atom, reg) (0xE8000u + ((uint32)(atom) * 0x800u) + (reg))
#define GTM_ATOM_AGC_GLB_CTRL   0x40u
#define GTM_ATOM_AGC_ENDIS_CTRL 0x44u
#define GTM_ATOM_AGC_ENDIS_STAT 0x48u
#define GTM_ATOM_AGC_OUTEN_CTRL 0x50u
#define GTM_ATOM_AGC_OUTEN_STAT 0x54u


/* TOUTSEL Registers */
#define GTM_TOUTSEL_OFFSET(n)      (0x9FD60 + (n) * 0x4u)

/* Bit Field Shift */
#define GTM_CMU_CLK_CTRL_CLK_SEL_SHIFT    24u
#define GTM_ATOM_AGC_GLB_UPEN_CTRL_SHIFT(ch)  (16u + 2u * (ch))

#define GTM_TOUTSEL_SHIFT(x) (4u * (x))

/* Masks */
#define GTM_CLC_DISR_MASK       (1u)
#define GTM_CLC_DISS_MASK       (2u)

#define GTM_CLS0_CLK_EN_MASK    (3u)

#define GTM_CMU_CLK_EN_MASK     (2u)

#define GTOM_ATOM_AGC_GLB_UPEN_CTRL_EN_MASK(ch) (2u << GTM_ATOM_AGC_GLB_UPEN_CTRL_SHIFT(ch))


#define GTM_TOUTSEL_MASK(x) (0xFu << GTM_TOUTSEL_SHIFT(x))

/*  */
#define GTM_ATOM_CHANNEL_MODE_SOMP 2u



/*==================================================================================================
* LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
* LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
* GLOBAL CONSTANTS
==================================================================================================*/


#define PWM_START_SEC_CODE
#include "MemMap.h"


/*==================================================================================================
* FUNCTION DEFINITIONS
==================================================================================================*/

static FUNC(void, PWM_CODE) Pwm_LLD_GTMClockEnable()
{
    RegLock_LLD_UnlockCpu();
    GTM_REG(GTM_CLC_OFFSET) &= ~(GTM_CLC_DISR_MASK);
    RegLock_LLD_LockCpu();
    while(STD_ON == (GTM_REG(GTM_CLC_OFFSET) & GTM_CLC_DISS_MASK)) {}
}

static FUNC(void, PWM_CODE) Pwm_LLD_SetupAtomChannel
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr
)
{   
    VAR(Gtm_AtomChCtrlSompReg, AUTOMATIC) regValue;
    regValue.U = 0;
	regValue.B.MODE = GTM_ATOM_CHANNEL_MODE_SOMP;       // Set SOMP mode
	regValue.B.SL = (ChannelsPtr->Polarity == PWM_HIGH) ? STD_HIGH : STD_LOW;         // Signal Level
	regValue.B.ECLK_SRC = 0;                            // CLK_SRC_SR set 1 selected
    regValue.B.CLK_SRC_SR = ChannelsPtr->CmuClk;   // CMU_CLK0 as clock source
	regValue.B.UDMODE = 0;                              // Up counting mode
	regValue.B.RST_CCU0 = 0;                            // Reset CN0 to 0 on matching with CM0
	regValue.B.OSM = 0;                                 // One Shot Mode disabled (Continuous mode)
    regValue.B.FREEZE = 0;                              // No Freeze


    RegLock_LLD_UnlockCpu();
    
    GTM_REG(GTM_CMU_CLK_CTRL_OFFSET(ChannelsPtr->CmuClk)) = (((uint32)ChannelsPtr->SourceClk << GTM_CMU_CLK_CTRL_CLK_SEL_SHIFT) | (ChannelsPtr->SourceClockDivider - 1));
    GTM_REG(GTM_CMU_CLK_EN_OFFSET) = (GTM_CMU_CLK_EN_MASK << (ChannelsPtr->SourceClk * 2u));
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_CTRL_OFFSET)) = regValue.U;
    
    GTM_REG(GTM_TOUTSEL_OFFSET((ChannelsPtr->Tout / 8))) &= ~(GTM_TOUTSEL_MASK(ChannelsPtr->Tout % 8));
    GTM_REG(GTM_TOUTSEL_OFFSET((ChannelsPtr->Tout / 8))) |= ((uint32)(ChannelsPtr->ToutValue) << GTM_TOUTSEL_SHIFT(ChannelsPtr->Tout % 8));

    
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR0_OFFSET)) = ChannelsPtr->DefaultPeriod;
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR1_OFFSET)) = (uint32)(((uint64)ChannelsPtr->DefaultPeriod * ChannelsPtr->DefaultDutyCycle) >> 15);
    
    GTM_REG(GTM_ATOM_AGC_ADDR(ChannelsPtr->AtomModuleNo, GTM_ATOM_AGC_OUTEN_STAT)) = (2u << (2 * ChannelsPtr->AtomChannelNo));
    GTM_REG(GTM_ATOM_AGC_ADDR(ChannelsPtr->AtomModuleNo, GTM_ATOM_AGC_GLB_CTRL)) = (GTOM_ATOM_AGC_GLB_UPEN_CTRL_EN_MASK(ChannelsPtr->AtomChannelNo));    

    GTM_REG(GTM_ATOM_AGC_ADDR(ChannelsPtr->AtomModuleNo, GTM_ATOM_AGC_ENDIS_STAT)) = (2u << (2 * ChannelsPtr->AtomChannelNo));
    RegLock_LLD_LockCpu();
}

FUNC(void, PWM_CODE) Pwm_LLD_SetDutyCycle
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr,
    VAR(uint16, AUTOMATIC) DutyCycle
)
{
    VAR(Pwm_PeriodType, AUTOMATIC) Period = GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_CM0_OFFSET));
    
    RegLock_LLD_UnlockCpu();
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR1_OFFSET)) = (uint32)(((uint64)Period * DutyCycle) >> 15);
    RegLock_LLD_LockCpu();
}

FUNC(void, PWM_CODE) Pwm_LLD_SetPeriodAndDuty
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr,
    VAR(Pwm_PeriodType, AUTOMATIC) Period,
    VAR(uint16, AUTOMATIC) DutyCycle
)
{
    RegLock_LLD_UnlockCpu();
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR0_OFFSET)) = Period;
    GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR1_OFFSET)) = (uint32)(((uint64)Period * DutyCycle) >> 15);
    RegLock_LLD_LockCpu();
}


FUNC(void, PWM_CODE) Pwm_LLD_Init
(
    P2CONST(Pwm_ConfigType, AUTOMATIC, PWM_APPL_CONST) ConfigPtr
)
{
    VAR(uint8, AUTOMATIC) i;
    Pwm_LLD_GTMClockEnable();

    for (i = 0; i < ConfigPtr->ChannelCount; i++)
    {
        Pwm_LLD_SetupAtomChannel(&ConfigPtr->ChannelsPtr[i]);
    }
}

#if (PWM_SET_OUTPUT_TO_IDLE_API == STD_ON)
FUNC(void, PWM_CODE) Pwm_LLD_SetOutputToIdle
(
    P2CONST(Pwm_ChannelConfigType, AUTOMATIC, PWM_APPL_CONST) ChannelsPtr
)
{
    RegLock_LLD_UnlockCpu();
    if(ChannelsPtr->IdleState ==  ChannelsPtr->Polarity)
    {
        GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR1_OFFSET)) =
            GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_CM0_OFFSET));
    }
    else
    {
        GTM_REG(GTM_ATOM_CH_ADDR(ChannelsPtr->AtomModuleNo, ChannelsPtr->AtomChannelNo, GTM_ATOM_SR1_OFFSET)) = 0u;
    }
    RegLock_LLD_LockCpu();
}
#endif

#define PWM_STOP_SEC_CODE
#include "MemMap.h"