// /*******************************************************************************
// **                      Version Information                                   **
// *******************************************************************************/

// #define MEMMAP_VENDOR_ID                      0x0000
// #define MEMMAP_MODULE_ID                      195

// #define MEMMAP_AR_RELEASE_MAJOR_VERSION       4
// #define MEMMAP_AR_RELEASE_MINOR_VERSION       11
// #define MEMMAP_AR_RELEASE_REVISION_VERSION    0

// #define MEMMAP_SW_MAJOR_VERSION               1
// #define MEMMAP_SW_MINOR_VERSION               0
// #define MEMMAP_SW_PATCH_VERSION               0


// /*==================================================================================================
// *                                     MEMORY MAPPING START
// ==================================================================================================*/

// #define MEMMAP_ERROR


// /*==================================================================================================
// *                                   DET MODULE
// ==================================================================================================*/

// #if defined DET_START_SEC_VAR_INIT_UNSPECIFIED
//     #undef DET_START_SEC_VAR_INIT_UNSPECIFIED
//     #define MEMMAP_ERROR
// #elif defined DET_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #undef DET_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #define MEMMAP_ERROR
// #elif defined DET_START_SEC_CODE
//     #undef DET_START_SEC_CODE
//     #define MEMMAP_ERROR
// #elif defined DET_STOP_SEC_CODE
//     #undef DET_STOP_SEC_CODE
//     #define MEMMAP_ERROR

// /*==================================================================================================
// *                                     MCU MODULE
// ==================================================================================================*/

// #elif defined MCU_START_SEC_CODE
//     #undef MCU_START_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined MCU_STOP_SEC_CODE
//     #undef MCU_STOP_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MCU_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MCU_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined MCU_START_SEC_VAR_INIT_UNSPECIFIED
//     #undef MCU_START_SEC_VAR_INIT_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #undef MCU_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #undef MEMMAP_ERROR
    

// /*==================================================================================================
// *                           PORT MODULE
// ==================================================================================================*/

// #elif defined PORT_START_SEC_CODE
//     #undef PORT_START_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined PORT_STOP_SEC_CODE
//     #undef PORT_STOP_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef PORT_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef PORT_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR

// /*==================================================================================================
// * DIO MODULE
// ==================================================================================================*/

// #elif defined DIO_START_SEC_CODE
//     #undef DIO_START_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined DIO_STOP_SEC_CODE
//     #undef DIO_STOP_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined DIO_START_SEC_CONST_UNSPECIFIED
//     #undef DIO_START_SEC_CONST_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined DIO_STOP_SEC_CONST_UNSPECIFIED
//     #undef DIO_STOP_SEC_CONST_UNSPECIFIED
//     #undef MEMMAP_ERROR

// /*==================================================================================================
// * PWM MODULE
// ==================================================================================================*/

// #elif defined PWM_START_SEC_CODE
//     #undef PWM_START_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined PWM_STOP_SEC_CODE
//     #undef PWM_STOP_SEC_CODE
//     #undef MEMMAP_ERROR
// #elif defined PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef PWM_START_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef PWM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined PWM_START_SEC_VAR_INIT_UNSPECIFIED
//     #undef PWM_START_SEC_VAR_INIT_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #elif defined PWM_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #undef PWM_STOP_SEC_VAR_INIT_UNSPECIFIED
//     #undef MEMMAP_ERROR
// #endif



// /*==================================================================================================
// * ERROR CHECKING
// ==================================================================================================*/

// #ifdef MEMMAP_ERROR
//     #undef MEMMAP_ERROR
//     #error "MemMap.h: Undefined or missing START/STOP statement. Please check your source code."
// #endif