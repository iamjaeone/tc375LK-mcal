/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Mcu_LLD.h"
#include "RegLock_LLD.h"

/*==================================================================================================
*                                   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define MCU_VENDOR_ID_LLD_C                      0x0000
#define MCU_MODULE_ID_LLD_C                      101

#define MCU_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define MCU_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define MCU_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define MCU_SW_MAJOR_VERSION_LLD_C               1
#define MCU_SW_MINOR_VERSION_LLD_C               0
#define MCU_SW_PATCH_VERSION_LLD_C               0

/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/

#if (MCU_VENDOR_ID_LLD_C != MCU_VENDOR_ID_LLD)
    #error "Mcu_LLD.c and Mcu_LLD.h have different vendor ids"
#endif

#if ((MCU_AR_RELEASE_MAJOR_VERSION_LLD_C    != MCU_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (MCU_AR_RELEASE_MINOR_VERSION_LLD_C    != MCU_AR_RELEASE_MINOR_VERSION_LLD) || \
     (MCU_AR_RELEASE_REVISION_VERSION_LLD_C != MCU_AR_RELEASE_REVISION_VERSION_LLD))
    #error "AutoSar Version Numbers of Mcu_LLD.c and Mcu_LLD.h are different"
#endif

#if ((MCU_SW_MAJOR_VERSION_LLD_C != MCU_SW_MAJOR_VERSION_LLD) || \
     (MCU_SW_MINOR_VERSION_LLD_C != MCU_SW_MINOR_VERSION_LLD) || \
     (MCU_SW_PATCH_VERSION_LLD_C != MCU_SW_PATCH_VERSION_LLD))
    #error "Software Version Numbers of Mcu_LLD.c and Mcu_LLD.h are different"
#endif


/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

#define SCU_BASE_ADDR 0xF0036000u

/* Reset Registers */
#define SCU_RSTSTAT_OFFSET          0x0050u
#define SCU_RSTSTAT_PORST_MASK      (1u << 16)  
#define SCU_RSTSTAT_SW_MASK         (1u << 4) 
#define SCU_RSTSTAT_SMU_MASK        (1u << 3)

#define SCU_RSTCON_OFFSET           0x0058u
#define SCU_RSTCON_SW_SHIFT         8u
#define SCU_RSTCON_SW_MASK          (3u << SCU_RSTCON_SW_SHIFT)

#define SCU_RSTCON2_OFFSET          0x0064u
#define SCU_RSTCON2_CLRC_MASK       (1u << 1)

#define SCU_SWRSTCON_OFFSET        0x0060u
#define SCU_SWRSTCON_SWRSTREQ_MASK   (1u << 1)


/*==================================================================================================
*                                               ENUMS
==================================================================================================*/

/*==================================================================================================
*                                   STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                   GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/

static VAR(Mcu_RawResetType, MCU_VAR) Mcu_LLD_RawResetValue = (Mcu_RawResetType)MCU_RAW_RESET_DEFAULT;

/*==================================================================================================
*                                       FUNCTION PROTOTYPES
==================================================================================================*/
#define MCU_START_SEC_CODE
#include "MemMap.h"

FUNC(Mcu_RawResetType, MCU_CODE) Mcu_LLD_GetResetRawValue(void)
{
    if(Mcu_LLD_RawResetValue != (Mcu_RawResetType)MCU_RAW_RESET_DEFAULT)
    {
        return Mcu_LLD_RawResetValue;
    }
    else
    {
        CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR) rstStatPtr = 
            (CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR))(SCU_BASE_ADDR | SCU_RSTSTAT_OFFSET);
        CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR) rstCon2Ptr = 
            (CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR))(SCU_BASE_ADDR | SCU_RSTCON2_OFFSET);
        
        Mcu_LLD_RawResetValue = (Mcu_RawResetType)(*rstStatPtr);

        if(((SCU_RSTSTAT_PORST_MASK) & (*rstStatPtr)) != 0u)
        {
            RegLock_LLD_UnlockCpu();
            *rstCon2Ptr |= SCU_RSTCON2_CLRC_MASK;
            RegLock_LLD_LockCpu();
        }
        
        return Mcu_LLD_RawResetValue;
    }
}

FUNC(Mcu_ResetType, MCU_CODE) Mcu_LLD_GetResetReason(void)
{
    VAR(Mcu_ResetType, MCU_VAR) reason = MCU_RESET_UNDEFINED;
    
    if(Mcu_LLD_RawResetValue == (Mcu_RawResetType)MCU_RAW_RESET_DEFAULT)
    {
        (void)Mcu_LLD_GetResetRawValue();
    }
    
    if ((Mcu_LLD_RawResetValue & SCU_RSTSTAT_SMU_MASK) != 0u)
    {
        reason = MCU_WATCHDOG_RESET;
    }
    else if ((Mcu_LLD_RawResetValue & SCU_RSTSTAT_SW_MASK) != 0u)
    {
        reason = MCU_SW_RESET;
    }
    else if ((Mcu_LLD_RawResetValue & SCU_RSTSTAT_PORST_MASK) != 0u)
    {
        reason = MCU_POWER_ON_RESET;
    }

    return reason;
}



#if (MCU_PERFORM_RESET_API == STD_ON)

FUNC(void, MCU_CODE) Mcu_LLD_SetSWResetType(
    CONST(Mcu_ResetType, MCU_APPL_CONST) ResetType
)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR) rstConPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR))(SCU_BASE_ADDR | SCU_RSTCON_OFFSET);
    RegLock_LLD_UnlockSafety();
    *rstConPtr &= ~SCU_RSTCON_SW_MASK;
    switch (ResetType)
    {
        case MCU_SYSTEM_RESET:
            *rstConPtr |= (1u << SCU_RSTCON_SW_SHIFT);
            break;
        case MCU_APPLICATION_RESET:
            *rstConPtr |= (2u << SCU_RSTCON_SW_SHIFT);
            break;
        default:
            /* Do nothing */
            break;
    }
    RegLock_LLD_LockSafety();
}

FUNC(void, MCU_CODE) Mcu_LLD_SWReset(void)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR) swRstConPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, MCU_VAR))(SCU_BASE_ADDR | SCU_SWRSTCON_OFFSET);
    RegLock_LLD_UnlockCpu();
    *swRstConPtr |= SCU_SWRSTCON_SWRSTREQ_MASK;
}
#endif /* MCU_PERFORM_RESET_API == STD_ON */



#define MCU_STOP_SEC_CODE
#include "MemMap.h"
