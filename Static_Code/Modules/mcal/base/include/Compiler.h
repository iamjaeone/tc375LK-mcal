#ifndef COMPILER_H
#define COMPILER_H

/*==================================================================================================
*                                           VERSION
==================================================================================================*/

#define COMPILER_VENDOR_ID                      0x0000
#define COMPILER_MODULE_ID                      198

#define COMPILER_AR_RELEASE_MAJOR_VERSION       4
#define COMPILER_AR_RELEASE_MINOR_VERSION       7
#define COMPILER_AR_RELEASE_REVISION_VERSION    0

#define COMPILER_SW_MAJOR_VERSION               1
#define COMPILER_SW_MINOR_VERSION               0
#define COMPILER_SW_PATCH_VERSION               0


/*==================================================================================================
*                                           INCLUDE FILES
==================================================================================================*/

#include "Compiler_cfg.h"

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

#if (COMPILER_VENDOR_ID != COMPILER_VENDOR_ID_CFG)
    #error "Compiler.h and Compiler_cfg.h have different vendor ids"
#endif

#if ((COMPILER_AR_RELEASE_MAJOR_VERSION    != COMPILER_AR_RELEASE_MAJOR_VERSION_CFG) || \
     (COMPILER_AR_RELEASE_MINOR_VERSION    != COMPILER_AR_RELEASE_MINOR_VERSION_CFG) || \
     (COMPILER_AR_RELEASE_REVISION_VERSION != COMPILER_AR_RELEASE_REVISION_VERSION_CFG))
    #error "AutoSar Version Numbers of Compiler.h and Compiler_cfg.h are different"
#endif
#if ((COMPILER_SW_MAJOR_VERSION != COMPILER_SW_MAJOR_VERSION_CFG) || \
     (COMPILER_SW_MINOR_VERSION != COMPILER_SW_MINOR_VERSION_CFG) || \
     (COMPILER_SW_PATCH_VERSION != COMPILER_SW_PATCH_VERSION_CFG))
    #error "Software Version Numbers of Compiler.h and Compiler_cfg.h are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#define AUTOMATIC
#define TYPEDEF
#define INLINE inline
#define LOCAL_INLINE static inline


#define NULL_PTR ((void *)0)


#define FUNC(rettype, memclass) rettype
#define FUNC_P2CONST(rettype, ptrclass, memclass) const rettype *
#define FUNC_P2VAR(rettype, ptrclass, memclass) rettype *

#define P2VAR(ptrtype, memclass, ptrclass) ptrtype *
#define P2CONST(ptrtype, memclass, ptrclass) const ptrtype *
#define CONSTP2VAR(ptrtype, memclass, ptrclass) ptrtype * const
#define CONSTP2CONST(ptrtype, memclass, ptrclass) const ptrtype * const

#define P2FUNC(rettype, ptrclass, fctname) rettype (*fctname)
#define CONSTP2FUNC(rettype, ptrclass, fctname) rettype (* const fctname)

#define CONST(consttype, memclass) const consttype
#define VAR(vartype, memclass) vartype


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                 STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* #ifndef COMPILER_H */