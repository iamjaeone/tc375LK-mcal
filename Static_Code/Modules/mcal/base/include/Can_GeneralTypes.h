#ifndef CAN_GENERAL_TYPES_H
#define CAN_GENERAL_TYPES_H


/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "ComStack_Types.h"
#include "Can_Cfg.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define CAN_GENERAL_TYPES_VENDOR_ID                   0x0000
#define CAN_GENERAL_TYPES_MODULE_ID                   80
#define CAN_GENERAL_TYPES_AR_RELEASE_MAJOR_VERSION    4
#define CAN_GENERAL_TYPES_AR_RELEASE_MINOR_VERSION    11
#define CAN_GENERAL_TYPES_AR_RELEASE_REVISION_VERSION 0
#define CAN_GENERAL_TYPES_SW_MAJOR_VERSION            1
#define CAN_GENERAL_TYPES_SW_MINOR_VERSION            0
#define CAN_GENERAL_TYPES_SW_PATCH_VERSION            0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/

#if ((CAN_GENERAL_TYPES_AR_RELEASE_MAJOR_VERSION != COMSTACKTYPE_AR_RELEASE_MAJOR_VERSION) || \
     (CAN_GENERAL_TYPES_AR_RELEASE_MINOR_VERSION != COMSTACKTYPE_AR_RELEASE_MINOR_VERSION) || \
     (CAN_GENERAL_TYPES_AR_RELEASE_REVISION_VERSION != COMSTACKTYPE_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Can_GeneralTypes.h and ComStack_Types.h are different"
#endif

/* Check against Can_Cfg.h (Fixed Macro Names) */
#if (CAN_GENERAL_TYPES_VENDOR_ID != CAN_VENDOR_ID_CFG)
    #error "Can_GeneralTypes.h and Can_Cfg.h have different vendor ids"
#endif
#if ((CAN_GENERAL_TYPES_AR_RELEASE_MAJOR_VERSION != CAN_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (CAN_GENERAL_TYPES_AR_RELEASE_MINOR_VERSION != CAN_AR_RELEASE_MINOR_VERSION_CFG) || \
     (CAN_GENERAL_TYPES_AR_RELEASE_REVISION_VERSION != CAN_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Can_GeneralTypes.h and Can_Cfg.h are different"
#endif
#if ((CAN_GENERAL_TYPES_SW_MAJOR_VERSION != CAN_SW_MAJOR_VERSION_CFG) || \
     (CAN_GENERAL_TYPES_SW_MINOR_VERSION != CAN_SW_MINOR_VERSION_CFG) || \
     (CAN_GENERAL_TYPES_SW_PATCH_VERSION != CAN_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Can_GeneralTypes.h and Can_Cfg.h are different" 
#endif

/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/

/* @implements SWS_Can_00039 */
#define CAN_BUSY   ((uint8)0x02)

/*==================================================================================================
* ENUMS
==================================================================================================*/
/* @implements SWS_Can_91003 */
typedef enum
{
    CAN_ERRORSTATE_ACTIVE,
    CAN_ERRORSTATE_PASSIVE,
    CAN_ERRORSTATE_BUSOFF
} Can_ErrorStateType;


/* @implements SWS_Can_91013 */
typedef enum
{
    CAN_CS_UNINIT = 0x00,
    CAN_CS_STARTED = 0x01,
    CAN_CS_STOPPED = 0x02,
    CAN_CS_SLEEP = 0x03
} Can_ControllerStateType;


/* @implements SWS_Can_91021*/
typedef enum
{
    CAN_ERROR_BIT_MONITORING1 = 0x01,
    CAN_ERROR_BIT_MONITORING0 = 0x02,
    CAN_ERROR_BIT = 0x03,
    CAN_ERROR_CHECK_ACK_FAILED = 0x04,
    CAN_ERROR_ACK_DELIMITER = 0x05,
    CAN_ERROR_ARBITRATION_LOST = 0x06,
    CAN_ERROR_OVERLOAD = 0x07,
    CAN_ERROR_CHECK_FORM_FAILED = 0x08,
    CAN_ERROR_CHECK_STUFFING_FAILED = 0x09,
    CAN_ERROR_CHECK_CRC_FAILED = 0x0A,
    CAN_ERROR_BUS_LOCK = 0x0B
} Can_ErrorType;

/*==================================================================================================
* STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/* @implements SWS_Can_00416 */
typedef uint32 Can_IdType;

/* @implements SWS_Can_00429 */
typedef uint8 Can_HwHandleType;

/* @implements SWS_Can_00415 */
typedef struct
{
    PduIdType swPduHandle;  
    uint8 length;
    Can_IdType id;
    uint8* sdu;
} Can_PduType;

/* @implements SWS_CAN_00496 */
typedef struct
{
    Can_IdType CanId;
    Can_HwHandleType Hoh;
    uint8 ControllerId;
} Can_HwType;

#endif /* CAN_GENERAL_TYPES_H */