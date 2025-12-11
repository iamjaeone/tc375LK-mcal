#ifndef PORT_LLD_H
#define PORT_LLD_H

/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Port.h"

/*==================================================================================================
*                                   SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define PORT_VENDOR_ID_LLD                      0x0000
#define PORT_MODULE_ID_LLD                      124

#define PORT_AR_RELEASE_MAJOR_VERSION_LLD       4
#define PORT_AR_RELEASE_MINOR_VERSION_LLD       11
#define PORT_AR_RELEASE_REVISION_VERSION_LLD    0

#define PORT_SW_MAJOR_VERSION_LLD               1
#define PORT_SW_MINOR_VERSION_LLD               0
#define PORT_SW_PATCH_VERSION_LLD               0


/*==================================================================================================
*                                       FILE VERSION CHECKS
==================================================================================================*/

#if (PORT_VENDOR_ID_LLD != PORT_VENDOR_ID)
    #error "Port_LLD.h and Port.h have different vendor ids"
#endif

#if ((PORT_AR_RELEASE_MAJOR_VERSION_LLD    != PORT_AR_RELEASE_MAJOR_VERSION) || \
     (PORT_AR_RELEASE_MINOR_VERSION_LLD    != PORT_AR_RELEASE_MINOR_VERSION) || \
     (PORT_AR_RELEASE_REVISION_VERSION_LLD != PORT_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Port_LLD.h and Port.h are different"
#endif

#if ((PORT_SW_MAJOR_VERSION_LLD != PORT_SW_MAJOR_VERSION) || \
     (PORT_SW_MINOR_VERSION_LLD != PORT_SW_MINOR_VERSION) || \
     (PORT_SW_PATCH_VERSION_LLD != PORT_SW_PATCH_VERSION))
    #error "Software Version Numbers of Port_LLD.h and Port.h are different"
#endif


/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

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
*                                       FUNCTION PROTOTYPES
==================================================================================================*/
#define PORT_START_SEC_CODE
#include "MemMap.h"

FUNC(void, PORT_CODE) Port_LLD_SetPinMode
(
    CONST(Port_PinType, AUTOMATIC) Pin,
    CONST(Port_PinModeType, AUTOMATIC) Mode
);

#if (PORT_DEV_ERROR_DETECT == STD_ON)
FUNC(boolean, PORT_CODE) Port_LLD_CheckPinValid
(
    CONST(Port_PinType, AUTOMATIC) Pin
);

FUNC(boolean, PORT_CODE) Port_LLD_CheckPinModeValid
(
    CONST(Port_PinModeType, AUTOMATIC) Mode
);
#endif /* PORT_DEV_ERROR_DETECT == STD_ON */


FUNC(void, PORT_CODE) Port_LLD_Init
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
);


#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
FUNC(void, PORT_CODE) Port_LLD_SetPinDirection
(
    VAR(Port_PinType, AUTOMATIC) Pin,
    VAR(Port_PinDirectionType, AUTOMATIC) Direction
);
#endif /* PORT_SET_PIN_DIRECTION_API == STD_ON */


FUNC(void, PORT_CODE) Port_LLD_RefreshPortDirection
(
    P2CONST(Port_ConfigType, AUTOMATIC, PORT_APPL_CONST) ConfigPtr
);



#define PORT_STOP_SEC_CODE
#include "MemMap.h"

#endif /* PORT_LLD_H */