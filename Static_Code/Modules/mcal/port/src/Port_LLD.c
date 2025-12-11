/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Port_LLD.h"

/*==================================================================================================
*                                   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PORT_VENDOR_ID_LLD_C                      0x0000
#define PORT_MODULE_ID_LLD_C                      124

#define PORT_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define PORT_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define PORT_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define PORT_SW_MAJOR_VERSION_LLD_C               1
#define PORT_SW_MINOR_VERSION_LLD_C               0
#define PORT_SW_PATCH_VERSION_LLD_C               0

/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/

#if ((PORT_AR_RELEASE_MAJOR_VERSION_LLD_C != PORT_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (PORT_AR_RELEASE_MINOR_VERSION_LLD_C != PORT_AR_RELEASE_MINOR_VERSION_LLD) || \
     (PORT_AR_RELEASE_REVISION_VERSION_LLD_C != PORT_AR_RELEASE_REVISION_VERSION_LLD) )
     #error "AUTOSAR Version Numbers of Port_LLD.c and Port_LLD.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION_LLD_C != PORT_SW_MAJOR_VERSION_LLD) || \
     (PORT_SW_PATCH_VERSION_LLD_C != PORT_SW_PATCH_VERSION_LLD) || \
     (PORT_SW_MINOR_VERSION_LLD_C != PORT_SW_MINOR_VERSION_LLD))
    #error "Software Version Numbers of Port_LLD.c and Port_LLD.h are different"
#endif

#if (PORT_VENDOR_ID_LLD_C != PORT_VENDOR_ID_LLD)
    #error "VENDOR ID for Port_LLD.c and Port_LLD.h is different"
#endif

/*==================================================================================================
*                             LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

#define PORT_BASE_ADDR(port)        ((uint32)(0xF003A000u | ((uint32)(port) << 8u)))

#define PORT_OMR_OFFSET             (0x004u)
#define PORT_IOCR_OFFSET(pin)       (0x010u + (((uint32)(pin) >> 2u) << 2u))
#define PORT_IOCR_PC_MASK           (0x1Fu) 
#define PORT_IOCR_PC_SHIFT(pin)     ((((uint32)(pin) & 0x03u) << 3u) + 3u)


/*==================================================================================================
*                                   LOCAL CONSTANTS
==================================================================================================*/

#define PORT_PIN_INTERVALS 2

/*==================================================================================================
*                                   LOCAL VARIABLES
==================================================================================================*/

#if (PORT_DEV_ERROR_DETECT == STD_ON)

#define PORT_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

static CONST(Port_PinType, PORT_CONST) validPortRanges[PORT_PIN_INTERVALS] =
{
    (Port_PinType) (0 * 0x10 + 0),
    (Port_PinType) (4 * 0x10 + 15)
};

#define PORT_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

#endif /* PORT_DEV_ERROR_DETECT == STD_ON */

/*==================================================================================================
*                                     GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                     GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   FUNCTION DEFINITIONS
==================================================================================================*/
#define PORT_START_SEC_CODE
#include "MemMap.h"

FUNC(void, PORT_CODE) Port_LLD_SetPinMode
(
    CONST(Port_PinType, AUTOMATIC) Pin,
    CONST(Port_PinModeType, AUTOMATIC) Mode
)
{
    P2VAR(uint32, AUTOMATIC, PORT_APPL_PTR) iocrReg;
    VAR(uint32, AUTOMATIC) regVal;
    VAR(uint32, AUTOMATIC) mask;
    VAR(uint32, AUTOMATIC) shift;
    VAR(uint8, AUTOMATIC) pinNum = (uint8)(Pin & 0x0Fu);

    iocrReg = (P2VAR(uint32, AUTOMATIC, PORT_APPL_PTR))(PORT_BASE_ADDR((Pin >> 4u)) + PORT_IOCR_OFFSET(pinNum));

    shift = PORT_IOCR_PC_SHIFT(pinNum);
    mask  = (uint32)(PORT_IOCR_PC_MASK << shift);

    regVal = *iocrReg;
    regVal &= ~mask;
    regVal |= (uint32)((uint32)Mode << shift);
    *iocrReg = regVal;
}


#if (PORT_DEV_ERROR_DETECT == STD_ON)
FUNC(boolean, PORT_CODE) Port_LLD_CheckPinValid
(
    CONST(Port_PinType, AUTOMATIC) Pin
)
{
    VAR(boolean, AUTOMATIC) resp = (boolean) FALSE;
    VAR(uint8, AUTOMATIC) i;

    for (i = 0; i < PORT_PIN_INTERVALS; i += (uint8)2u)
    {
        if ((validPortRanges[i] <= Pin) &&
            Pin <= validPortRanges[i + (uint8)1])
        {
            resp = (boolean) TRUE;
            break;
        }
    }
    return resp;
}

FUNC(boolean, PORT_CODE) Port_LLD_CheckPinModeValid
(
    CONST(Port_PinModeType, AUTOMATIC) Mode
)
{
    VAR(boolean, AUTOMATIC) resp = (boolean)FALSE;
    if (Mode <= 0x1F)
    {
        resp = (boolean)TRUE;
    }
    return resp;
}
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */


FUNC(void, PORT_CODE) Port_LLD_Init
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
)
{
    VAR(uint16, AUTOMATIC) i;
    VAR(uint8, AUTOMATIC) pinNo;
    P2CONST(Port_PinConfigType, AUTOMATIC, PORT_APPL_CONST) pinConfig;
    P2VAR(uint32, AUTOMATIC, PORT_APPL_PTR) portOmrReg;

    for (i = 0; i < ConfigPtr->NumOfPortPins; i++)
    {
        pinConfig = &ConfigPtr->PinsConfigPtr[i];
        pinNo = (uint8)(pinConfig->PinId & 0x0F);
        portOmrReg = (P2VAR(uint32, AUTOMATIC, PORT_APPL_PTR))(PORT_BASE_ADDR(pinConfig->PinId >> 4) + PORT_OMR_OFFSET);
        
        if (PORT_PIN_LEVEL_HIGH == pinConfig->PinLevelValue)
        {
            *portOmrReg = (uint32)(1U << pinNo);
        }
        else
        {
            *portOmrReg = (uint32)(1U << (pinNo + 16U));
        }

        Port_LLD_SetPinMode(pinConfig->PinId, pinConfig->PinInitialMode);
    }
}


#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
FUNC(void, PORT_CODE) Port_LLD_SetPinDirection
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinDirectionType, AUTOMATIC) Direction
)
{
    if (PORT_PIN_IN == Direction)
    {
        Port_LLD_SetPinMode(Pin, PORT_PIN_MODE_INPUT_PULLDOWN);
    }
    else
    {
        Port_LLD_SetPinMode(Pin, PORT_PIN_MODE_OUTPUT_PP_GPIO);
    }
}
#endif /* PORT_SET_PIN_DIRECTION_API == STD_ON */


FUNC(void, PORT_CODE) Port_LLD_RefreshPortDirection
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
)
{
    VAR(uint16, AUTOMATIC) i;
    P2CONST(Port_PinConfigType, AUTOMATIC, PORT_APPL_CONST) pinConfig;

    for (i = 0; i < ConfigPtr->NumOfPortPins; i++)
    {
        pinConfig = &ConfigPtr->PinsConfigPtr[i];

        if (FALSE == pinConfig->PinDirectionChangeable)
        {   
            Port_LLD_SetPinMode(pinConfig->PinId, pinConfig->PinInitialMode);
        }
    }
}

#define PORT_STOP_SEC_CODE
#include "MemMap.h"