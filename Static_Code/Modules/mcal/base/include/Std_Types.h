/* SWS_Std_00014 */
#ifndef STD_TYPES_H
#define STD_TYPES_H
/*==================================================================================================
*                                           FILE VERSION
==================================================================================================*/

#define STD_TYPES_VENDOR_ID                      0x0000
#define STD_TYPES_MODULE_ID                      197

#define STD_TYPES_AR_RELEASE_MAJOR_VERSION       4
#define STD_TYPES_AR_RELEASE_MINOR_VERSION       11
#define STD_TYPES_AR_RELEASE_REVISION_VERSION    0

#define STD_TYPES_SW_MAJOR_VERSION               1
#define STD_TYPES_SW_MINOR_VERSION               0
#define STD_TYPES_SW_PATCH_VERSION               0


/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Platform_Types.h"
#include "Compiler.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/


#if (STD_TYPES_VENDOR_ID != PLATFORM_TYPES_VENDOR_ID)
    #error "Std_Types.h and Platform_Types.h have different vendor ids"
#endif

#if ((STD_TYPES_AR_RELEASE_MAJOR_VERSION != PLATFORM_AR_RELEASE_MAJOR_VERSION) || \
     (STD_TYPES_AR_RELEASE_MINOR_VERSION != PLATFORM_AR_RELEASE_MINOR_VERSION) || \
     (STD_TYPES_AR_RELEASE_REVISION_VERSION != PLATFORM_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Std_Types.h and Platform_Types.h are different"
#endif


#if (STD_TYPES_VENDOR_ID != COMPILER_VENDOR_ID)
    #error "Std_Types.h and Compiler.h have different vendor ids"
#endif

#if (STD_TYPES_AR_RELEASE_MAJOR_VERSION != COMPILER_AR_RELEASE_MAJOR_VERSION)
    #error "AutoSar Major Version Numbers of Std_Types.h and Compiler.h are different"
#endif



/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

#ifndef STATUSTYPEDEFINED
#define STATUSTYPEDEFINED
#define E_OK 0x00u
typedef unsigned char StatusType; /* OSEK compliance */
#endif
#define E_NOT_OK 0x01u


#define STD_HIGH 0x01u /* Physical state 5V or 3.3V */
#define STD_LOW 0x00u /* Physical state 0V */

#define STD_ACTIVE 0x01u /* Logical state active */
#define STD_IDLE 0x00u /* Logical state idle */

#define STD_ON 0x01u
#define STD_OFF 0x00u

#define STD_TRANSFORMER_UNSPECIFIED 0x00 //  Transformer of a unspecified transformer class.
#define STD_TRANSFORMER_SERIALIZER 0x01 // Transformer of a serializer class.
#define STD_TRANSFORMER_SAFETY 0x02 // Transformer of a safety class.
#define STD_TRANSFORMER_SECURITY 0x03 // Transformer of a security class.
#define STD_TRANSFORMER_CUSTOM 0xFF // Transformer of a custom class not standardized by AUTOSAR.


#define STD_E_FORWARDCODE_OK 0x00 // No specific error to be injected.
#define STD_E_FORWARDCODE_STATUS_REP 0x01 // Repeat the last used sequence number.
#define STD_E_FORWARDCODE_STATUS_SEQ 0x02 // Generate a deliberately wrong CRC.
#define STD_E_FORWARDCODE_STATUS_ERR 0x03 // Use a wrong sequence number.


#define STD_MESSAGETYPE_REQUEST 0x00 // Message type for a request message
#define STD_MESSAGETYPE_RESPONSE 0x01 // Message type for a response message
#define STD_MESSAGETYPE_RESERVED_START 0x02 // Start of reserved range for future message types
#define STD_MESSAGETYPE_RESERVED_END 0x3F // End of reserved range for future message types

#define STD_MESSAGERESULT_OK 0x00 // Message result for a successful operation
#define STD_MESSAGERESULT_ERROR 0x01 // Message result for an ERROR response

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef VAR(uint8, TYPEDEF) Std_ReturnType;

typedef struct
{
    VAR(uint16, TYPEDEF) vendorID;
    VAR(uint16, TYPEDEF) moduleID;
    VAR(uint8, TYPEDEF) sw_major_version;
    VAR(uint8, TYPEDEF) sw_minor_version;
    VAR(uint8, TYPEDEF) sw_patch_version;
} Std_VersionInfoType;


typedef VAR(uint8, TYPEDEF) Std_TransformerErrorCode;
typedef VAR(uint8, TYPEDEF) Std_TransformerClass;

typedef struct
{
    VAR(Std_TransformerErrorCode, TYPEDEF) errorCode;
    VAR(Std_TransformerClass, TYPEDEF) transformerClass;
} Std_TransformerError;

typedef VAR(uint8, TYPEDEF) Std_TransformerForwardCode;
typedef VAR(uint8, TYPEDEF) Std_MessageTypeType;
typedef VAR(uint8, TYPEDEF) Std_MessageResultType;


// typedef Std_ReturnType (*Std_ExtractProtocolHeaderFieldsType)(
//     const uint8* buffer,
//     uint32 bufferLength,
//     Std_MessageTypeType* messageType,
//     Std_MessageResultType* messageResult
// );

typedef P2FUNC(Std_ReturnType, TYPEDEF, Std_InsertProtocolHeaderFieldsType)(
    P2VAR(uint8, TYPEDEF, AUTOMATIC) buffer,
    VAR(uint32, TYPEDEF) bufferLength,
    VAR(Std_MessageTypeType, TYPEDEF) messageType,
    VAR(Std_MessageResultType, TYPEDEF) messageResult
);


/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* #ifndef STD_TYPES_H */