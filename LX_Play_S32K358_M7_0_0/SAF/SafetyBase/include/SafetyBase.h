/**
*   @file    SafetyBase.h
*   @version 1.0.6
*
*   @brief   S32_SPD SafetyBase - SWS Compiler abstraction specific for S32_SPD.
*   @details The file SafetyBase.h provides S32_SPD specific macros used for compiler abstraction.
*
*   @addtogroup SAFETY_BASE_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2011-2016 Freescale Semiconductor, Inc.
*   Copyright 2017-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SBASE_H
#define SBASE_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "SafetyBase_Cfg.h"
#include "CompilerDefinition.h"
#include "Std_Types.h"
#include "SafetyBase_StdRegMacros.h"
#include "SafetyBase_PmicWrapper.h"
#include "SafetyBase_HseWrapper.h"

/* Include platform header file */
#if (SAFETY_BASE_S32K3XX)
#if ((SAFETY_BASE_S32K310) || (SAFETY_BASE_S32K311))
#include "S32K311.h"
#elif (SAFETY_BASE_S32K312)
#include "S32K312.h"
#elif (SAFETY_BASE_S32K314)
#include "S32K314.h"
#elif (SAFETY_BASE_S32K322)
#include "S32K322.h"
#elif (SAFETY_BASE_S32K324)
#include "S32K324.h"
#elif (SAFETY_BASE_S32K328)
#include "S32K358.h"
#include "S32K358_SCB.h"
#include "S32K358_MPU.h"
#elif (SAFETY_BASE_S32K338)
#include "S32K358.h"
#include "S32K358_SCB.h"
#include "S32K358_MPU.h"
#elif (SAFETY_BASE_S32K341)
#include "S32K341.h"
#elif (SAFETY_BASE_S32K342)
#include "S32K342.h"
#elif (SAFETY_BASE_S32K344)
#include "S32K344.h"
#elif (SAFETY_BASE_S32K348)
#include "S32K358.h"
#include "S32K358_SCB.h"
#include "S32K358_MPU.h"
#elif (SAFETY_BASE_S32K356)
#include "S32K356.h"
#include "S32K356_SCB.h"
#include "S32K356_MPU.h"
#elif (SAFETY_BASE_S32K358)
#include "S32K358.h"
#include "S32K358_SCB.h"
#include "S32K358_MPU.h"
#elif (SAFETY_BASE_S32K388)
#include "S32K388.h"
#include "S32K388_SCB.h"
#include "S32K388_MPU.h"
#elif (SAFETY_BASE_S32K389)
#include "S32K389.h"
#include "S32K389_SCB.h"
#include "S32K389_MPU.h"
#endif
#include "SafetyBase_S32K3XX_SAF.h"
#elif (SAFETY_BASE_S32K3E)
#if (SAFETY_BASE_S32K37X)
#include "S32K37.h"
#include "S32K37_SCB.h"
#include "S32K37_MPU.h"
#elif (SAFETY_BASE_S32K39X)
#include "S32K39.h"
#include "S32K39_SCB.h"
#include "S32K39_MPU.h"
#elif (SAFETY_BASE_S32K36X)
#include "S32K36.h"
#include "S32K36_SCB.h"
#include "S32K36_MPU.h"
#endif
#include "SafetyBase_S32K3E_SAF.h"
#endif

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/

#define SBASE_SW_MAJOR_VERSION             1
#define SBASE_SW_MINOR_VERSION             0
#define SBASE_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/

/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SBASE_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SBASE_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SBASE_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

#if defined(_GREENHILLS_C_S32K3XX_)
/**************************************** Green Hills *********************************************/
/**
 * @brief Compiler abstraction for the asm keyword.
 */
#define SBASE_ASM_KEYWORD  __asm

/**
 * @brief Compiler abstraction for the naked qualifier
 */
#define SBASE_NAKED __attribute__((naked))

/**
 * @brief Compiler abstraction for the always inline fuction.
 */
#define SBASE_ALWAYS_INLINE __attribute__((always_inline))

/**
 * @brief Compiler abstraction for S32_SPD Fault Injection tests
 */
#ifdef SBASE_ENABLE_FAULT_INJECTION
#define SBASE_PUT_IN_QUOTES(x) #x
#define SBASE_FAULT_INJECTION_POINT(label) SBASE_ASM_KEYWORD(SBASE_PUT_IN_QUOTES(label::\n))
#else
#define SBASE_FAULT_INJECTION_POINT(label)
#endif
#elif defined(_DIABDATA_C_S32K3XX_)
/**************************************** Wind River Diab *****************************************/
/**
 * @brief Compiler abstraction for the asm keyword.
 */
#define SBASE_ASM_KEYWORD  __asm

/**
 * @brief Compiler abstraction for the naked qualifier
 */
#define SBASE_NAKED __attribute__((naked))

/**
 * @brief Compiler abstraction for the always inline fuction.
 */
#define SBASE_ALWAYS_INLINE __attribute__((always_inline))

/**
 * @brief Compiler abstraction for S32_SPD Fault Injection tests
 */
#ifdef SBASE_ENABLE_FAULT_INJECTION
#define SBASE_PUT_IN_QUOTES(x) #x
#define SBASE_FAULT_INJECTION_POINT(label) SBASE_ASM_KEYWORD(SBASE_PUT_IN_QUOTES(label:\n))
#else
#define SBASE_FAULT_INJECTION_POINT(label)
#endif
#elif defined(_GCC_C_S32K3XX_) || defined(_LINARO_C_S32K3XX_)
/**************************************** GCC **************************************************/
/**
 * @brief Compiler abstraction for the asm keyword.
 */
#define SBASE_ASM_KEYWORD  __asm

/**
 * @brief Compiler abstraction for the always inline fuction.
 */
#define SBASE_ALWAYS_INLINE __attribute__((always_inline))

/**
 * @brief Compiler abstraction for the naked qualifier
 */
#if (SAFETY_BASE_PLATFORM_ARM == SAFETY_BASE_ARMV8_AARCH64)
#define SBASE_NAKED
#else
#define SBASE_NAKED __attribute__((naked))
#endif

/**
 * @brief Compiler abstraction for S32_SPD Fault Injection tests
 */
#ifdef SBASE_ENABLE_FAULT_INJECTION
#define SBASE_PUT_IN_QUOTES(x) #x
#define SBASE_FAULT_INJECTION_POINT(label) SBASE_ASM_KEYWORD(SBASE_PUT_IN_QUOTES(label:\n))
#else
#define SBASE_FAULT_INJECTION_POINT(label)
#endif
#elif defined(_IAR_C_S32K3XX_)
/**************************************** IAR *****************************************************/
/**
 * @brief Compiler abstraction for the asm keyword.
 */
#define SBASE_ASM_KEYWORD  __asm

/**
 * @brief Compiler abstraction for the naked qualifier
 */
#define SBASE_NAKED __attribute__((naked))

/**
 * @brief Compiler abstraction for S32_SPD Fault Injection tests
 */
#ifdef SBASE_ENABLE_FAULT_INJECTION
#define SBASE_PUT_IN_QUOTES(x) #x
#define SBASE_FAULT_INJECTION_POINT(label) SBASE_ASM_KEYWORD(SBASE_PUT_IN_QUOTES(label::\n))
#else
#define SBASE_FAULT_INJECTION_POINT(label)
#endif
#else
#error "Unsupported compiler. Compiler abstraction needs to be updated to use this compiler."
#endif

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

#if (SAFETY_BASE_CPU_TYPE == CPU_TYPE_64)
/**
 * @brief size of pointer type. on CPU_TYPE_64, the size is 64bits.
 */
typedef uint64 sBase_PointerSizeType;
#elif (SAFETY_BASE_CPU_TYPE == CPU_TYPE_32)
/**
 * @brief size of pointer type. on CPU_TYPE_32, the size is 32bits.
 */
typedef uint32 sBase_PointerSizeType;
#elif (SAFETY_BASE_CPU_TYPE == CPU_TYPE_16)
/**
 * @brief size of pointer type. on CPU_TYPE_16, the size is 32bits.
 */
typedef uint32 sBase_PointerSizeType;
#endif

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /*SBASE_H*/

/** @} */
