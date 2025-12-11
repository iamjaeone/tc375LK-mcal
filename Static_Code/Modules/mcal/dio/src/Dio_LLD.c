/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/

#include "Dio_LLD.h"

/*==================================================================================================
*                                   SOURCE FILE VERSION INFORMATION
==================================================================================================*/


#define DIO_VENDOR_ID_LLD_C                      0x0000
#define DIO_MODULE_ID_LLD_C                      120

#define DIO_AR_RELEASE_MAJOR_VERSION_LLD_C       4
#define DIO_AR_RELEASE_MINOR_VERSION_LLD_C       11
#define DIO_AR_RELEASE_REVISION_VERSION_LLD_C    0

#define DIO_SW_MAJOR_VERSION_LLD_C               1
#define DIO_SW_MINOR_VERSION_LLD_C               0
#define DIO_SW_PATCH_VERSION_LLD_C               0
/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/


#if ((DIO_AR_RELEASE_MAJOR_VERSION_LLD_C != DIO_AR_RELEASE_MAJOR_VERSION_LLD) || \
     (DIO_AR_RELEASE_MINOR_VERSION_LLD_C != DIO_AR_RELEASE_MINOR_VERSION_LLD) || \
     (DIO_AR_RELEASE_REVISION_VERSION_LLD_C != DIO_AR_RELEASE_REVISION_VERSION_LLD) )
     #error "AUTOSAR Version Numbers of Dio_LLD.c and Dio_LLD.h are different"
#endif

#if ((DIO_SW_MAJOR_VERSION_LLD_C != DIO_SW_MAJOR_VERSION_LLD) || \
     (DIO_SW_PATCH_VERSION_LLD_C != DIO_SW_PATCH_VERSION_LLD) || \
     (DIO_SW_MINOR_VERSION_LLD_C != DIO_SW_MINOR_VERSION_LLD))
    #error "Software Version Numbers of Dio_LLD.c and Dio_LLD.h are different"
#endif
#if (DIO_VENDOR_ID_LLD_C != DIO_VENDOR_ID_LLD)
    #error "VENDOR ID for Dio_LLD.c and Dio_LLD.h is different"
#endif


/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

#define PORT_BASE_ADDR(port) ((uint32)(0xF003A000 + ((uint32)(port) * 0x100u)))

#define PORT_IN_OFFSET      (0x024u)
#define PORT_OMR_OFFSET     (0x004u)

/*==================================================================================================
*                                   LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL VARIABLES
==================================================================================================*/

#if (DIO_DEV_ERROR_DETECT == STD_ON)

#define DIO_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

static CONST(Dio_PortType, DIO_CONST) validPortRanges[DIO_PORT_INTERVALS] =
{
    (Dio_PortType) 0,
    (Dio_PortType) 40
};

static CONST(Dio_ChannelType, DIO_CONST) validChannelRanges[DIO_CHANNEL_INTERVALS] =
{
    (Dio_ChannelType) (0x10 * 0 + 0),
    (Dio_ChannelType) (0x10 * 40 + 15)
};

#define DIO_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

#endif /* DIO_DEV_ERROR_DETECT == STD_ON */

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#define DIO_START_SEC_CODE
#include "MemMap.h"

#if (DIO_DEV_ERROR_DETECT == STD_ON)

FUNC(boolean, DIO_CODE) Dio_LLD_CheckChannelValid
(
    CONST(Dio_ChannelType, AUTOMATIC) ChannelId
)
{
    VAR(boolean, AUTOMATIC) resp = (boolean) FALSE;
    VAR(uint8, AUTOMATIC) i = (uint8)0;

    for (i = (uint8)0; i < DIO_CHANNEL_INTERVALS; i += (uint8)2)
    {
        if ((validChannelRanges[i] <= ChannelId) &&
            (ChannelId <= validChannelRanges[i + (uint8)1]))
        {
            resp = (boolean) TRUE;
            break;
        }
    }
    return resp;
}

FUNC(boolean, DIO_CODE) Dio_LLD_CheckPortValid
(
    CONST(Dio_PortType, AUTOMATIC) PortId
)
{
    VAR(boolean, AUTOMATIC) resp = (boolean) FALSE;
    VAR(uint8, AUTOMATIC) i = (uint8)0;

    for (i = (uint8)0; i < DIO_PORT_INTERVALS; i += (uint8)2)
    {
        if ((validPortRanges[i] <= PortId) &&
            (PortId <= validPortRanges[i + (uint8)1]))
        {
            resp = (boolean) TRUE;
            break;
         }
    }
    return resp;
}

#endif /* DIO_DEV_ERROR_DETECT == STD_ON */

FUNC(Dio_LevelType, DIO_CODE) Dio_LLD_ReadChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId
)
{
    VAR(Dio_PortType, AUTOMATIC) port;
    VAR(uint8, AUTOMATIC) pin;
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portInReg = NULL_PTR;
    VAR(Dio_LevelType, AUTOMATIC) value = (Dio_LevelType) STD_LOW;
    

    port = (Dio_PortType)(ChannelId >> 0x4);
    pin = (uint8)(ChannelId & (Dio_ChannelType)0xF);

    portInReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(port) | PORT_IN_OFFSET);
    if ( ((*portInReg) & ((uint32)1 << pin)) != 0u )
    {
        value = (Dio_LevelType) STD_HIGH;
    }
    else
    {
        value = (Dio_LevelType) STD_LOW;
    }
    
    return value;
}

FUNC(void, DIO_CODE) Dio_LLD_WriteChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId,
    CONST(Dio_LevelType, DIO_CONST) Level
)
{
    VAR(Dio_PortType, AUTOMATIC) port;
    VAR(uint8, AUTOMATIC) pin;
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portOmrReg = NULL_PTR;

    port = (Dio_PortType)(ChannelId >> 0x4);
    pin = (uint8)(ChannelId & (Dio_ChannelType)0xF);

    portOmrReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(port) | PORT_OMR_OFFSET);
    if ((Dio_LevelType) STD_HIGH == Level)
    {
        /* Set the pin */
        (*portOmrReg) = (((uint32)1 << pin));
    }
    else
    {
        /* Clear the pin */
        (*portOmrReg) = (((uint32)1 << (pin + 16u)));
    }
}

#if DIO_FLIP_CHANNEL_API == STD_ON
FUNC(Dio_LevelType, DIO_CODE) Dio_LLD_FlipChannel
(
    CONST(Dio_ChannelType, DIO_CONST) ChannelId
)
{
    VAR(Dio_PortType, AUTOMATIC) port;
    VAR(uint8, AUTOMATIC) pin;
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portOmrReg = NULL_PTR;
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portInReg = NULL_PTR;
    VAR(Dio_LevelType, AUTOMATIC) value = (Dio_LevelType) STD_LOW;

    port = (Dio_PortType)(ChannelId >> 0x4);
    pin = (uint8)(ChannelId & (Dio_ChannelType)0xF);

    portOmrReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(port) | PORT_OMR_OFFSET);
    /* Toggle the pin */
    (*portOmrReg) = (uint32)(1u << (pin + 16u)) | (1u << pin);

    /* Read the new level of the pin */
    portInReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(port) | PORT_IN_OFFSET);
    if ( ((*portInReg) & ((uint32)1 << pin)) != 0u )
    {
        value = (Dio_LevelType) STD_HIGH;
    }
    else
    {
        value = (Dio_LevelType) STD_LOW;
    }

    return value;
}
#endif /* DIO_FLIP_CHANNEL_API */

FUNC(Dio_PortLevelType, DIO_CODE) Dio_LLD_ReadPort
(
    CONST(Dio_PortType, DIO_CONST) PortId
)
{
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portInReg = NULL_PTR;
    VAR(Dio_PortLevelType, AUTOMATIC) value = (Dio_PortLevelType) STD_LOW;

    portInReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(PortId) | PORT_IN_OFFSET);
    value = (Dio_PortLevelType)(*portInReg & (uint32)0xFFFFu);
    return value;
}

FUNC(void, DIO_CODE) Dio_LLD_WritePort
(
    CONST(Dio_PortType, DIO_CONST) PortId,
    CONST(Dio_PortLevelType, DIO_CONST) Level
)
{
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portOmrReg = NULL_PTR;

    portOmrReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(PortId) | PORT_OMR_OFFSET);
    (*portOmrReg) = ((uint32)(Level & (Dio_PortLevelType)0xFFFFu) | ((uint32)((~Level) & (Dio_PortLevelType)0xFFFFu) << 16u));
}

FUNC(Dio_PortLevelType, DIO_CODE) Dio_LLD_ReadChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr
)
{
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portInReg = NULL_PTR;
    VAR(Dio_PortLevelType, AUTOMATIC) value = (Dio_PortLevelType) STD_LOW;
    VAR(Dio_PortLevelType, AUTOMATIC) maskedValue = (Dio_PortLevelType) STD_LOW;

    portInReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR((ChannelGroupIdPtr)->port) | PORT_IN_OFFSET);
    value = (Dio_PortLevelType)(*portInReg & (uint32)0xFFFFu);
    maskedValue = (Dio_PortLevelType)((value & (ChannelGroupIdPtr)->mask) >> (ChannelGroupIdPtr)->offset);

    return maskedValue;
}

FUNC(void, DIO_CODE) Dio_LLD_WriteChannelGroup
(
    P2CONST(Dio_ChannelGroupType, AUTOMATIC, DIO_APPL_CONST) ChannelGroupIdPtr,
    CONST(Dio_PortLevelType, DIO_CONST) Level
)
{
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portOmrReg = NULL_PTR;
    VAR(Dio_PortLevelType, AUTOMATIC) shiftedLevel = (Dio_PortLevelType) STD_LOW;
    VAR(Dio_PortLevelType, AUTOMATIC) clearData = (Dio_PortLevelType) STD_LOW;

    portOmrReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR((ChannelGroupIdPtr)->port) + PORT_OMR_OFFSET);
    
    shiftedLevel = (Dio_PortLevelType)( (Level << (ChannelGroupIdPtr)->offset) & (ChannelGroupIdPtr)->mask );
    clearData = (Dio_PortLevelType)( (~shiftedLevel) & (ChannelGroupIdPtr)->mask );

    (*portOmrReg) = ((uint32)(shiftedLevel) | ((uint32)(clearData) << 16u));
}

#if DIO_MASKED_WRITE_PORT_API == STD_ON
FUNC(void, DIO_CODE) Dio_LLD_MaskedWritePort
(
    CONST(Dio_PortType, DIO_CONST) PortId,
    CONST(Dio_PortLevelType, DIO_CONST) Level,
    CONST(Dio_PortLevelType, DIO_CONST) Mask
)
{
    P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR) portOmrReg = NULL_PTR;
    VAR(Dio_PortLevelType, AUTOMATIC) setBits = (Dio_PortLevelType) STD_LOW;
    VAR(Dio_PortLevelType, AUTOMATIC) clearBits = (Dio_PortLevelType) STD_LOW;

    portOmrReg = (P2VAR(uint32, AUTOMATIC, DIO_APPL_PTR))(PORT_BASE_ADDR(PortId) + PORT_OMR_OFFSET);
    
    setBits = (Dio_PortLevelType)(Level & Mask);
    clearBits = (Dio_PortLevelType)((~Level) & Mask);

    (*portOmrReg) = ((uint32)(setBits) | ((uint32)(clearBits) << 16u));
}
#endif


#define DIO_STOP_SEC_CODE
#include "MemMap.h"
