#ifndef PORT_H
#define PORT_H

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"
#include "Port_Cfg.h"

/*==================================================================================================
*                                    SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define PORT_VENDOR_ID                    0x0000
#define PORT_MODULE_ID                    124
#define PORT_AR_RELEASE_MAJOR_VERSION     4
#define PORT_AR_RELEASE_MINOR_VERSION     11
#define PORT_AR_RELEASE_REVISION_VERSION  0

#define PORT_SW_MAJOR_VERSION             1
#define PORT_SW_MINOR_VERSION             0
#define PORT_SW_PATCH_VERSION             0

/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/
#if (PORT_VENDOR_ID != STD_TYPES_VENDOR_ID)
    #error "Port.h and Std_Types.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
     (PORT_AR_RELEASE_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
     (PORT_AR_RELEASE_REVISION_VERSION != STD_TYPES_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Port.h and Std_Types.h are different"
#endif


#if (PORT_VENDOR_ID != PORT_VENDOR_ID_CFG)
    #error "Port.h and Port_Cfg.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (PORT_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION_CFG) || \
     (PORT_AR_RELEASE_REVISION_VERSION != PORT_AR_RELEASE_REVISION_VERSION_CFG))
     #error "AutoSar Version Numbers of Port.h and Port_Cfg.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION_CFG) || \
     (PORT_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION_CFG) || \
     (PORT_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION_CFG))
  #error "Software Version Numbers of Port.h and Port_Cfg.h are different"
#endif

/*==================================================================================================
*                                        CONSTANTS
==================================================================================================*/
#define PORT_INSTANCE_ID                (uint8)0x0

/* Service IDs */
#define PORT_INIT_ID                    (uint8)0x00
#define PORT_SETPINDIRECTION_ID         (uint8)0x01
#define PORT_REFRESHPINDIRECTION_ID     (uint8)0x02
#define PORT_GETVERSIONINFO_ID          (uint8)0x03
#define PORT_SETPINMODE_ID              (uint8)0x04

/* DET Error Codes */
#define PORT_E_PARAM_PIN                (uint8)0x0A
#define PORT_E_DIRECTION_UNCHANGEABLE   (uint8)0x0B
#define PORT_E_INIT_FAILED              (uint8)0x0C
#define PORT_E_PARAM_INVALID_MODE       (uint8)0x0D
#define PORT_E_MODE_UNCHANGEABLE        (uint8)0x0E
#define PORT_E_UNINIT                   (uint8)0x0F
#define PORT_E_PARAM_POINTER            (uint8)0x10


/* PIN Modes */
/* 1. Input Modes (0XXXXB) */
#define PORT_PIN_MODE_INPUT_TRISTATE    (Port_PinModeType)0x00 /* 00000B: No pull device, tri-state */
#define PORT_PIN_MODE_INPUT_PULLDOWN    (Port_PinModeType)0x01 /* 00001B: Pull-down device connected */
#define PORT_PIN_MODE_INPUT_PULLUP      (Port_PinModeType)0x02 /* 00010B: Pull-up device connected */
#define PORT_PIN_MODE_INPUT_TRISTATE1    (Port_PinModeType)0x03 /* 00011B: No pull device, tri-state */

/* 2. Output Modes - Push-Pull (10XXXB) */
#define PORT_PIN_MODE_OUTPUT_PP_GPIO    (Port_PinModeType)0x10 /* 10000B: General-purpose output */
#define PORT_PIN_MODE_OUTPUT_PP_ALT1    (Port_PinModeType)0x11 /* 10001B: Alternate output function 1 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT2    (Port_PinModeType)0x12 /* 10010B: Alternate output function 2 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT3    (Port_PinModeType)0x13 /* 10011B: Alternate output function 3 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT4    (Port_PinModeType)0x14 /* 10100B: Alternate output function 4 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT5    (Port_PinModeType)0x15 /* 10101B: Alternate output function 5 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT6    (Port_PinModeType)0x16 /* 10110B: Alternate output function 6 */
#define PORT_PIN_MODE_OUTPUT_PP_ALT7    (Port_PinModeType)0x17 /* 10111B: Alternate output function 7 */

/* 3. Output Modes - Open-Drain (11XXXB) */
#define PORT_PIN_MODE_OUTPUT_OD_GPIO    (Port_PinModeType)0x18 /* 11000B: General-purpose output */
#define PORT_PIN_MODE_OUTPUT_OD_ALT1    (Port_PinModeType)0x19 /* 11001B: Alternate output function 1 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT2    (Port_PinModeType)0x1A /* 11010B: Alternate output function 2 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT3    (Port_PinModeType)0x1B /* 11011B: Alternate output function 3 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT4    (Port_PinModeType)0x1C /* 11100B: Alternate output function 4 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT5    (Port_PinModeType)0x1D /* 11101B: Alternate output function 5 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT6    (Port_PinModeType)0x1E /* 11110B: Alternate output function 6 */
#define PORT_PIN_MODE_OUTPUT_OD_ALT7    (Port_PinModeType)0x1F /* 11111B: Alternate output function 7 */


/* PIN Levels */
#define PORT_PIN_LEVEL_LOW              ((uint8)0x00)
#define PORT_PIN_LEVEL_HIGH             ((uint8)0x01)


/*==================================================================================================
*                               STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

typedef uint16 Port_PinType;
typedef uint8 Port_PinModeType;

typedef enum
{
    PORT_PIN_IN = 0,
    PORT_PIN_OUT = 1
} Port_PinDirectionType;

typedef struct
{
    VAR(Port_PinDirectionType, AUTOMATIC) PinDirection;
    VAR(boolean, AUTOMATIC) PinDirectionChangeable;
    VAR(Port_PinType, AUTOMATIC) PinId;                     /* Port * 16 + Pin */
    VAR(Port_PinModeType, AUTOMATIC) PinInitialMode;
    VAR(uint8, AUTOMATIC) PinLevelValue;
    VAR(boolean, AUTOMATIC) PinModeChangeable;
} Port_PinConfigType;


typedef struct
{
    P2CONST(Port_PinConfigType, AUTOMATIC, PORT_APPL_CONST) PinsConfigPtr;
    VAR(uint16, AUTOMATIC) NumOfPortPins;
} Port_ConfigType;


/*==================================================================================================
*                                    GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

extern CONST(Port_ConfigType, PORT_CONST) PortConfigSet;


/*==================================================================================================
* FUNCTION PROTOTYPES
==================================================================================================*/
#define PORT_START_SEC_CODE
#include "MemMap.h"

/* [SWS_Port_00140] */
FUNC(void, PORT_CODE) Port_Init
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
);

/* [SWS_Port_00141] */
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
FUNC(void, PORT_CODE) Port_SetPinDirection
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinDirectionType, AUTOMATIC) Direction
);
#endif

/* [SWS_Port_00142] */
FUNC(void, PORT_CODE) Port_RefreshPortDirection(void);

/* [SWS_Port_00145] */
#if (PORT_SET_PIN_MODE_API == STD_ON)
FUNC(void, PORT_CODE) Port_SetPinMode
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinModeType, AUTOMATIC) Mode
);
#endif

/* [SWS_Port_00143] */
#if  (PORT_VERSION_INFO_API == STD_ON)
FUNC (void, PORT_CODE) Port_GetVersionInfo
(
    P2VAR(Std_VersionInfoType, AUTOMATIC, PORT_APPL_DATA) versioninfo
);
#endif

#define PORT_STOP_SEC_CODE
#include "MemMap.h"

#endif /* PORT_H */