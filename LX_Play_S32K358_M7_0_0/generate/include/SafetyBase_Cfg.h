/**
 *   @file    SafetyBase_Cfg.h
 *   @version 1.0.6
 *
 *   @brief   S32_SPD SafetyBase - Module configuration interface for S32_SAF.
 *   @details Contains the module configuration interface for S32_SAF.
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
*   Copyright 2020-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SAFETY_BASE_CFG_H
#define SAFETY_BASE_CFG_H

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

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SAFETY_BASE_CFG_SW_MAJOR_VERSION          1
#define SAFETY_BASE_CFG_SW_MINOR_VERSION          0
#define SAFETY_BASE_CFG_SW_PATCH_VERSION          6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SAFETY_BASE_CFG_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SAFETY_BASE_CFG_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SAFETY_BASE_CFG_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase_Cfg.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                         CONSTANTS
==================================================================================================*/
#define SAFETY_BASE_ARMV7_MARCH      (8)   /* for ARM M7 Thumb2      */
#define SAFETY_BASE_ARMV8_MARCH      (16)  /* for ARM M33 Thumb2     */
#define SAFETY_BASE_ARMV8_AARCH32    (32)  /* for ARM ARCH32         */
#define SAFETY_BASE_ARMV8_AARCH64    (64)  /* for ARM ARCH64         */
#define SAFETY_BASE_ARMV8_RARCH      (52)  /* for ARM R platform     */

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
 * @brief    Define the target platform.
 */
#define SAFETY_BASE_S32K358                 (1)

#ifndef SAFETY_BASE_S32K310
#define SAFETY_BASE_S32K310                0
#endif

#ifndef SAFETY_BASE_S32K311
#define SAFETY_BASE_S32K311                0
#endif

#ifndef SAFETY_BASE_S32K312
#define SAFETY_BASE_S32K312                0
#endif

#ifndef SAFETY_BASE_S32K314
#define SAFETY_BASE_S32K314                0
#endif

#ifndef SAFETY_BASE_S32K322
#define SAFETY_BASE_S32K322                0
#endif

#ifndef SAFETY_BASE_S32K324
#define SAFETY_BASE_S32K324                0
#endif

#ifndef SAFETY_BASE_S32K328
#define SAFETY_BASE_S32K328                0
#endif

#ifndef SAFETY_BASE_S32K338
#define SAFETY_BASE_S32K338                0
#endif

#ifndef SAFETY_BASE_S32K341
#define SAFETY_BASE_S32K341                0
#endif

#ifndef SAFETY_BASE_S32K342
#define SAFETY_BASE_S32K342                0
#endif

#ifndef SAFETY_BASE_S32K344
#define SAFETY_BASE_S32K344                0
#endif

#ifndef SAFETY_BASE_S32K348
#define SAFETY_BASE_S32K348                0
#endif

#ifndef SAFETY_BASE_S32K356
#define SAFETY_BASE_S32K356                0
#endif

#ifndef SAFETY_BASE_S32K358
#define SAFETY_BASE_S32K358                0
#endif

#ifndef SAFETY_BASE_S32K364
#define SAFETY_BASE_S32K364                0
#endif

#ifndef SAFETY_BASE_S32K366
#define SAFETY_BASE_S32K366                0
#endif

#ifndef SAFETY_BASE_S32K374
#define SAFETY_BASE_S32K374                0
#endif

#ifndef SAFETY_BASE_S32K376
#define SAFETY_BASE_S32K376                0
#endif

#ifndef SAFETY_BASE_S32K388
#define SAFETY_BASE_S32K388                0
#endif

#ifndef SAFETY_BASE_S32K389
#define SAFETY_BASE_S32K389                0
#endif

#ifndef SAFETY_BASE_S32K394
#define SAFETY_BASE_S32K394                0
#endif

#ifndef SAFETY_BASE_S32K396
#define SAFETY_BASE_S32K396                0
#endif

#define SAFETY_BASE_S32K36X                ((SAFETY_BASE_S32K364) || (SAFETY_BASE_S32K366))
#define SAFETY_BASE_S32K37X                ((SAFETY_BASE_S32K374) || (SAFETY_BASE_S32K376))
#define SAFETY_BASE_S32K39X                ((SAFETY_BASE_S32K394) || (SAFETY_BASE_S32K396))

#define SAFETY_BASE_S32K3E                 ((SAFETY_BASE_S32K36X) || (SAFETY_BASE_S32K37X) || (SAFETY_BASE_S32K39X)) 

#define SAFETY_BASE_S32K3XX                ((0 == SAFETY_BASE_S32K36X) && (0 == SAFETY_BASE_S32K37X) && (0 == SAFETY_BASE_S32K39X)) 

/**
 * @brief    Define the PMIC type used
 */
#define SAFETY_BASE_PMIC_FS26XX             (1)

#ifndef SAFETY_BASE_PMIC_VR55XX
#define SAFETY_BASE_PMIC_VR55XX             (0)
#endif

#ifndef SAFETY_BASE_PMIC_FS8X
#define SAFETY_BASE_PMIC_FS8X               (0)
#endif
#ifndef SAFETY_BASE_PMIC_FS86
#define SAFETY_BASE_PMIC_FS86               (0)
#endif
#ifndef SAFETY_BASE_PMIC_FS26XX
#define SAFETY_BASE_PMIC_FS26XX             (0)
#endif
#ifndef SAFETY_BASE_PMIC_FS23
#define SAFETY_BASE_PMIC_FS23               (0)
#endif

/**
 * @brief    Define the ARM architecture
 */
#define SAFETY_BASE_PLATFORM_ARM            (SAFETY_BASE_ARMV7_MARCH)

/**
 * @brief    Define CPU type
 */
#define SAFETY_BASE_CPU_TYPE                (CPU_TYPE_32)

/**
 * @brief    Specifies availability of the HSE wrapper interface
 */
#define SAFETY_BASE_HSE_WRAPPER_SUPPORT     (STD_OFF)


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* SAFETY_BASE_CFG_H */

/** @} */

