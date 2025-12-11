#ifndef REGLOCK_LLD_H
#define REGLOCK_LLD_H

/* =========================================================================
 *                              INCLUDE FILES
 * ========================================================================= */
#include "Std_Types.h"

/* =========================================================================
 *                          MACRO DEFINITIONS
 * ========================================================================= */

#define SCU_BASE_ADDR           0xF0036000u

#define SEICON0_OFFSET        0x02B4u
#define EICON0_OFFSET        0x029Cu

#define EPW_SHIFT 2u
#define REL_SHIFT 16u
#define ENDINIT_SHIFT 1u
#define ENDINIT_BIT_MASK (0x1u << ENDINIT_SHIFT)
#define DEFAULT_ENDINIT_PASSWORD 0x3Cu
#define DEFAULT_REL_VALUE 0xFFFCu

#define UNLOCK_REGISTER_VALUE  ((STD_OFF << ENDINIT_SHIFT) | (DEFAULT_ENDINIT_PASSWORD << EPW_SHIFT) | (DEFAULT_REL_VALUE << REL_SHIFT))
#define LOCK_REGISTER_VALUE    ((STD_ON << ENDINIT_SHIFT) | (DEFAULT_ENDINIT_PASSWORD << EPW_SHIFT) | (DEFAULT_REL_VALUE << REL_SHIFT))


/* =========================================================================
 *                      FUNCTIONS
 * ========================================================================= */

LOCAL_INLINE FUNC(void, AUTOMATIC) RegLock_LLD_UnlockSafety(void)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC) seicon0RegPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC))
        (SCU_BASE_ADDR | SEICON0_OFFSET);
    
    *seicon0RegPtr = UNLOCK_REGISTER_VALUE;
    (void) *seicon0RegPtr;
    while(*seicon0RegPtr & ENDINIT_BIT_MASK) {}
}


LOCAL_INLINE FUNC(void, AUTOMATIC) RegLock_LLD_LockSafety(void)
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC) seicon0RegPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC))
        (SCU_BASE_ADDR | SEICON0_OFFSET);
    
    *seicon0RegPtr =   LOCK_REGISTER_VALUE;
    
    while(!(*seicon0RegPtr & ENDINIT_BIT_MASK)) {}
}


LOCAL_INLINE FUNC(void, AUTOMATIC) RegLock_LLD_UnlockCpu()
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC) eicon0RegPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC)) (SCU_BASE_ADDR | EICON0_OFFSET);
    *eicon0RegPtr = UNLOCK_REGISTER_VALUE;
    (void) *eicon0RegPtr;
    while(*eicon0RegPtr & ENDINIT_BIT_MASK) {}
}


LOCAL_INLINE FUNC(void, AUTOMATIC) RegLock_LLD_LockCpu()
{
    CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC) eicon0RegPtr =
        (CONSTP2VAR(volatile uint32, AUTOMATIC, AUTOMATIC)) (SCU_BASE_ADDR | EICON0_OFFSET);
    *eicon0RegPtr = LOCK_REGISTER_VALUE;
    

    while(!(*eicon0RegPtr & ENDINIT_BIT_MASK)) {}
}



#endif /* REGLOCK_LLD_H */