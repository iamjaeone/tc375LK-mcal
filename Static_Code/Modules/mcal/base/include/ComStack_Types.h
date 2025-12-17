#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

/*==================================================================================================
* INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
* SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define COMSTACKTYPE_VENDOR_ID                    0x0000
#define COMSTACKTYPE_MODULE_ID                    196

#define COMSTACKTYPE_AR_RELEASE_MAJOR_VERSION     4
#define COMSTACKTYPE_AR_RELEASE_MINOR_VERSION     11
#define COMSTACKTYPE_AR_RELEASE_REVISION_VERSION  0

#define COMSTACKTYPE_SW_MAJOR_VERSION             1
#define COMSTACKTYPE_SW_MINOR_VERSION             0
#define COMSTACKTYPE_SW_PATCH_VERSION             0

/*==================================================================================================
* FILE VERSION CHECKS
==================================================================================================*/
#if ((COMSTACKTYPE_AR_RELEASE_MAJOR_VERSION    != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (COMSTACKTYPE_AR_RELEASE_MINOR_VERSION    != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (COMSTACKTYPE_AR_RELEASE_REVISION_VERSION != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of ComStack_Types.h and Std_Types.h are different"
#endif

/*==================================================================================================
* DEFINES AND MACROS
==================================================================================================*/

#define NTFRSLT_OK           0x00
#define NTFRSLT_E_NOT_OK     0x01
#define NTFRSLT_E_TIMEOUT_A  0x02
#define NTFRSLT_E_TIMEOUT_BS 0x03
#define NTFRSLT_E_TIMEOUT_CR 0x04
#define NTFRSLT_E_WRONG_SN   0x05
#define NTFRSLT_E_INVALID_FS 0x06
#define NTFRSLT_E_UNEXP_PDU  0x07
#define NTFRSLT_E_WFT_OVRN   0x08
#define NTFRSLT_E_ABORT  0x09
#define NTFRSLT_E_NO_BUFFER  0x0A
#define NTFRSLT_E_CANCELATION_OK 0x0B
#define NTFRSLT_E_CANCELATION_NOT_OK 0x0C
#define NTFRSLT_PARAMETER_OK  0x0D
#define NTFRSLT_E_PARAMETER_NOT_OK  0x0E
#define NTFRSLT_E_RX_ON 0x0F
#define NTFRSLT_E_VALUE_NOT_OK 0x10

#define BUSTRCV_OK           0x00
#define BUSTRCV_E_ERROR      0x01

/*==================================================================================================
* ENUMS
==================================================================================================*/

typedef enum
{
    BUFREQ_OK = 0,
    BUFREQ_E_NOT_OK = 1,
    BUFREQ_E_BUSY = 2,
    BUFREQ_E_OVFL = 3
} BufReq_ReturnType;

typedef enum
{
    TP_DATACONF = 0,
    TP_DATARETRY = 1,
    TP_CONFPENDING = 2
} TpDataStateType;

typedef enum
{
    TP_STMIN = 0,
    TP_BS = 1,
    TP_BC = 2
} TPParameterType;

/*==================================================================================================
* STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef uint16 PduIdType;
typedef uint16 PduLengthType;

typedef uint8 NotifResultType;
typedef uint8 BusTrcvErrorType;
typedef uint8 NetworkHandleType;
typedef uint16 PNCHandleType;


typedef struct
{
    P2VAR(uint8, AUTOMATIC, AUTOSAR_COMSTACKDATA) SduDataPtr;
    PduLengthType  SduLength;
} PduInfoType;

typedef struct
{
    TpDataStateType TpDataState;
    PduLengthType  TxTpDataCnt;
} RetryInfoType;

typedef struct
{
    uint32 nanoseconds;
    uint32 seconds;
    uint16 secondsHi;
} TimeStampType;

typedef enum
{
    TIMESTAMP_VALID = 0,
    TIMESTAMP_INVALID = 1,
    TIMESTAMP_UNCERTAIN = 2
} TimeStampQualType;

typedef struct
{
    TimeStampType timestampClockValue;
    TimeStampType disciplinedClockValue;
    TimeStampQualType timeQuality;
} TimeTupleType;


#endif /* COMSTACK_TYPES_H */