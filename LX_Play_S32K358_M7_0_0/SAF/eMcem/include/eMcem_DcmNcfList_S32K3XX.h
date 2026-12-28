/**
*   @file    eMcem_DcmNcfList_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific DCM NCF list header.
*   @details Contains list of specific DCM faults for eMcem module.
*
*   @addtogroup EMCEM_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_DCMNCFLIST_S32K3XX_H
#define EMCEM_DCMNCFLIST_S32K3XX_H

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
#include "Std_Types.h"
#include "SafetyBase_Cfg.h"
#include "eMcem_Dcm.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_DCMNCFLIST_S32K3XX_SW_MAJOR_VERSION             1
#define EMCEM_DCMNCFLIST_S32K3XX_SW_MINOR_VERSION             0
#define EMCEM_DCMNCFLIST_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_DCMNCFLIST_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_DcmNcfList_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* DCM Specific Errors */
/* Cortex-M7_0 Core Lockup Status.
   Specifies whether the Cortex-M7_0 core is in the Lockup state.
   Read this field to identify the reason for a fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_0_LUP              (0U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* CM7_1 core lockup status.
Specifies whether the Cortex-M7_0 core is in the Lockup state.
Refer to this bit to identify the reason of fault in case of FCCU NCF 0 */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_1_LUP              (1U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_1                          (1U)
#endif
/* HSE_B Core Lockup Status.
   Specifies whether the HSE_B core is in the Lockup state.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_HSE_CORE_LOCK                 (2U)
#if( ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || \
     ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Cortex-M7 Core Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_RCCU1              (3U)
#elif ( ( SAFETY_BASE_S32K324 == 1 ) )
/* Cortex-M7 Core Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0.
   -------------------------------------------------------------------------
   *** DCM_NCF_0_PLTFRM_CM7_RCCU1 is reserved, but is active
   *** Fault serves as sCheck virtual Fault ONLY!
*/
#define EMCEM_DCM_RESERVED_3_VIRT_DCM_NCF_0_PLTFRM_CM7_RCCU1 (3U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_3                          (3U)
#endif
#if( ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || \
     ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Cortex-M7 Core Redundant Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_RCCU2              (4U)
#elif ( ( SAFETY_BASE_S32K324 == 1 ) )
/* Cortex-M7 Core Redundant Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0.
   -------------------------------------------------------------------------
   *** DCM_NCF_0_PLTFRM_CM7_RCCU2 is reserved, but is active
   *** Fault serves as sCheck virtual Fault ONLY!
*/
#define EMCEM_DCM_RESERVED_3_VIRT_DCM_NCF_0_PLTFRM_CM7_RCCU2 (4U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_4                          (4U)
#endif
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) || ( SAFETY_BASE_S32K314 == 1 ) || \
     ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || \
     ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* TCM IAHB Gasket Monitor Alarm Status.
   Specifies whether the TCM IAHB gasket reported an alarm. If the value of this field is 1, the gasket reports a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_TCM_GSKT_ALARM                (5U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_5                          (5U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* eDMA System Gasket Alarm Status.
   Specifies whether the IAHB gasket safety alarm, from the eDMA system AXBS IAHB gasket, reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_DMA_SYS_GSKT_ALARM            (6U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_6                          (6U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* eDMA Peripheral Gasket Alarm Status.
   Specifies whether the eDMA peripheral AXBS IAHB gasket reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_DMA_PERIPH_GSKT_ALARM         (7U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_7                          (7U)
#endif
/* System AXBS Safety Alarm Status.
   Specifies whether the system AXBS indicated a safety alarm.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ALARM               (8U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* eDMA AXBS_Lite Safety Alarm Status.
   Specifies whether eDMA AXBS_Lite reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ERR                 (9U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_9                          (9U)
#endif
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
/* SDHC IASHB Gasket Alarm Status.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_SDHC_GSKT_ALARM               (10U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_10                         (10U)
#endif
/* HSE IAHB Gasket Alarm Status.
   Specifies whether the HSE_B IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_HSE_GSKT_MON_ALARM            (11U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* QuadSPI IAHB Gasket Alarm Status.
   Specifies whether the QuadSPI IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_QSPI_GSKT_MON_ALARM           (12U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_12                         (12U)
#endif
/* AIPS1 IAHB Gasket Alarm Status.
   Read this bit to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AIPS1_GSKT_MON_ALARM          (13U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* AIPS2 IAHB Gasket Alarm Status.
   Read this bit to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AIPS2_GSKT_MON_ALARM          (14U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_14                         (14U)
#endif
/* Address EDC Error Status.
   Specifies whether an integrity error occurred on address for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AD_EDC_ERR_OUT                (15U)
/* Data EDC Error.
   Specifies whether an integrity error occurred on address for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_WR_EDC_ERR_OUT                (16U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || \
     ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* TCM AHB Splitter Safety Alarm Status.
   Specifies whether the TCM AHB splitter reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ERROR               (17U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_17                         (17U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* EMAC IAHB Gasket Alarm Status.
   Specifies whether the EMAC IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_EMAC_FCCU_ERR                 (18U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_18                         (18U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Peripheral AXBS_Lite Safety Alarm Status.
   Specifies whether peripheral AXBS_Lite reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PERIPH_AXBS_ALARM             (19U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_19                         (19U)
#endif
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) )
/* Flash Memory 3 Code ECC Uncorrectable Error.
    pecifies whether FMU reported uncorrectable errors in the flash memory controller port 3 code memory.
    The errors are reported from FMU and are connected to FCCU NCFs. These are also connected to ERM.
    See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
    The path is from FMU to PFLASH controller, and then from ERM to FCCU.

    Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF3_CODE_ECC_ERR              (20U)
/* Program Flash Memory 3 Data ECC Uncorrectable Error.
   Specifies whether FMU reported an uncorrectable error in the flash memory controller port 3 data memory.
   The errors are reported from FMU and are connected to FCCU NCFs. These are also connected to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   The path is from FMU to PFLASH controller, and then from ERM to FCCU.

   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF3_DATA_ECC_ERR              (21U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_20                         (20U)
/* Reserved */
#define EMCEM_DCM_RESERVED_21                         (21U)
#endif
/* Error In Life Cycle Scanning.
   Specifies whether an error occurred during life-cycle scanning.

   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_LC_ERR                        (22U)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi bit ECC error from SRAM2.
   Read this bit to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM2_ECC_ERR                 (23U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_23                         (23U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi-Bit ECC Error From PRAM1.
   Specifies whether a multi-bit ECC error occurred from PRAM1.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM1_MULTI_ERR               (24U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_24                         (24U)
#endif
/* Multi-Bit ECC Error From PRAM0.
   Specifies whether a multi-bit ECC error occurred from PRAM0.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM0_MULTI_ERR               (25U)
/* Cortex-M7_0 D-cache Data Memory ECC Error.
   Specifies whether the Cortex-M7_0 core's D-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_ERR                     (26U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi bit ECC error from CM7_1 DCache data memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_ERR                     (27U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_27                         (27U)
#endif
/* Cortex-M7_0 D-cache Tag ECC Error.
   Specifies whether the Cortex-M7_0 core's D-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_TAG_ERR                 (28U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi bit ECC error from CM7_1 DCache tag memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_TAG_ERR                 (29U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_29                         (29U)
#endif
/* Cortex-M7_0 I-cache Data ECC Error.
   Specifies whether the Cortex-M7_0 core's I-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_IC_MULTI_ERR            (30U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi bit ECC error from CM7_1 ICache data memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_IC_MULTI_ERR            (31U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_31                         (31U)
#endif
/* Cortex-M7_0 I-cache Tag ECC Error.
   Specifies whether the Cortex-M7_0 core's I-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_TAG_MULTI_ERR           (32U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Multi bit ECC error from CM7_1 ICache tag memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_TAG_MULTI_ERR           (33U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_33                         (33U)
#endif
/* Cortex-M7_0 ITCM ECC Error.
   Specifies whether the Cortex-M7_0 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_ITCM_MULTI_ERR                (34U)
/* Cortex-M7_0 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_0 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_0 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D0TCM_MULTI_ERR               (35U)
/* Cortex-M7_0 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_0 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_0 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D1TCM_MULTI_ERR               (36U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || \
     ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Cortex-M7_1 ITCM ECC Error.
   Specifies whether the Cortex-M7_1 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_ITCM_MULTI_ERR_CM7_1          (37U)
/* Cortex-M7_1 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_1 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_1 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D0TCM_MULTI_ERR_CM7_1         (38U)
/* Cortex-M7_1 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_1 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_1 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D1TCM_MULTI_ERR_CM7_1         (39U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_37                         (37U)
/* Reserved */
#define EMCEM_DCM_RESERVED_38                         (38U)
/* Reserved */
#define EMCEM_DCM_RESERVED_39                         (39U)
#endif
/* eDMA TCD RAM ECC Error.
   Specifies whether the eDMA_TCD memory detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_TCD_RAM_ERR                   (40U)
/* PRAM0 FCCU Alarm Status.
   Specifies whether PRAM0 reported a safety alarm.
   This field specifies the status of the PRAM0 safety alarm, whether the alarm is set on faulty PRAM0 read or read-modify error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM0_AHB_ALARM               (41U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K344 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* PRAM1 FCCU Alarm Status.
   Specifies whether PRAM1 reported a safety alarm.
   This field specifies the status of the PRAM1 safety alarm, whether the alarm is set on faulty PRAM1 read or read-modify error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM1_AHB_ALARM               (42U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_42                         (42U)
#endif
/* HSE_B RAM Uncorrectable ECC Status.
   Specifies whether HSE_B RAM reported an uncorrectable ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_UNCORR_ECC                    (43U)
/* Program Flash Memory 0 Code ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 0 code memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PFO_CODE_ERR                  (44U)
/* Program Flash Memory 0 Data ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 0 data memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PFO_DATA_ERR                  (45U)
/* Program Flash Memory 1 Code ECC Error Status.
    Specifies whether FMU reported uncorrectable errors in the flash memory controller port 1 code memory.
    These errors are connected to FCCU NCFs and to ERM.
    See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
    Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_CODE_ERR                  (46U)
/* Program Flash Memory 1 Data ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 1 data memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_DATA_ERR                  (47U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) \
   )
/* Flash2 code ECC uncorrectable error (design path FMU - PlashC- ERM- FCCU).
   Refer to this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF2_CODE_ERR                  (48U)
/* Flash2 data ECC uncorrectable error (design path FMU - PlashC- ERM- FCCU).
   Refer to this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF2_DATA_ERR                  (49U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_48                         (48U)
/* Reserved */
#define EMCEM_DCM_RESERVED_49                         (49U)
#endif
/* Flash Memory EDC Error Status.
   Specifies whether FMU reported an integrity error after an ECC correction error in the flash memory.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_ERR_LATE               (50U)
/* Flash Memory Address Encode Error Status.
   Specifies whether FMU reported an address encode error in the flash memory.
   During address decoding, if multiple or no address line is selected, FMU reports an address encode error.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_ENC_ERR                (51U)
/* Flash Memory Reference Error Status.
   Specifies whether the flash memory encountered a reference current loss or read voltage error during previous read(s).
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_CURR_ERR               (52U)
/* Flash Reset Error Status.
   Specifies whether the flash memory encountered a flash memory reset error during its reset reads.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_RST_ERR                (53U)
/* Flash Memory Scan Error Status.
   Specifies whether the flash memory encountered an error during the DCM flash scanning process because of invalid data.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH_FAULT                   (54U)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Status of PRAM2 safety alarm.
   This alarm is set on faulty SRAM2 read or read-modify error.
   Read this bit to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM2_FCCU_ALARM              (55U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_55                         (55U)
#endif
/* Transaction Monitor Mismatch Error From Flash Controller
   This alarm idicates that the flash controller detected a transaction monitor mismatch when compared to
   flash safety feedback output. There is an indication in the flash where reconstructed address is
   compared with the address which invoked the flash access.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH_ACCESS_ERR              (56U)
/* ECC Error From Flash Controller.
   This alarm Specifies that the flash controller detected an error in the address ECC manipulation logic through EDC.
   Read this bit to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_EDC_FCCU_ALARM                (57U)
/* Go/No-go Indicator For VDD1PD1.
   Specifies whether the VDD1PD1 (double-bond) supply going to PLL is clean.
   Read this field to identify the reason for a fault in case of FCCU NCF 4.
   If this field = 1, the "go" indication specifies a clean supply, and if this field = 0, the "no-go" indication specifies
   an unclean supply with a fault in the double-bond connection or its routing within the chip. */
#define EMCEM_DCM_NCF_4_INV_OUT0                      (58U)
/* Go/No-go Indicator For VDD_HV_FLA.
   Specifies whether the VDD_HV_FLA (double-bond) supply going to XOSC and PLL is clean.
   Read this field to identify the reason for a fault in case of FCCU NCF 4.
   If this field = 1, the "go" indication specifies a clean supply, and if this field = 0, the "no-go" indication specifies
   an unclean supply with a fault in the double-bond connection or its routing within the chip. */
#define EMCEM_DCM_NCF_4_INV_OUT1                      (59U)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
/* Integrity(EDC) error on SDHC read data for safety.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_SDHC_RDATA_EDC_ERR            (60U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_60                         (60U)
#endif
/* Accidental Partial Test Activation 0 Error.
   Specifies whether partial test 0 is activated accidentally.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_FAULT_MONITOR0                (61U)
/* Accidental Partial Test Activation 1 Error.
   Specifies whether partial test 1 is activated accidentally.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_FAULT_MONITOR1                (62U)
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 )  || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* CM7_2 Core Lockup Status.
   Read this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_CM7_2_LOCKUP                  (63U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_63                         (63U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_64                         (64U)
/* INTM_0 Error.
   Specifies whether INTM_0 reported an error.
   The reported error is recorded in INTM.INTM_STATUS0.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR0                 (65U)
/* INTM_1 Error.
   Specifies whether INTM_1 reported an error.
   The reported error is recorded in INTM.INTM_STATUS1.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR1                 (66U)
/* INTM_2 Error.
   Specifies whether INTM_2 reported an error.
   The reported error is recorded in INTM.INTM_STATUS2.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR2                 (67U)
/* INTM_3 Error.
   Specifies whether INTM_3 reported an error.
   The reported error is recorded in INTM.INTM_STATUS3.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR3                 (68U)
/* Software NCF 0 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF0] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_0                      (69U)
/* Software NCF1 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF1] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_1                      (70U)
/* Software NCF2 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF2] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_2                      (71U)
/* Software NCF3 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF3] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_3                      (72U)
/* STCU2 NCF Result Error.
   Specifies whether STCU2 NCF, which is a BIST result error, is reported.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_STCU_NCF                      (73U)
/* MBIST Activation Error.
   Specifies whether an accidental backdoor access is enabled on memories.
   DCMRWD5[MBIST_ACTIVATION_ERR_EN] needs to be disabled on FCCU when performing a fault injection.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_MBIST_BACKDOOR                (74U)
/* STCU2 BIST User Critical Fault (CF).
   Specifies whether MBIST is enabled accidentally when the fault condition is detected in Run mode.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_LMBIST_USER_CF                (75U)
/* MCT Bus ErrorFault reported due to illegal access on MBIST Master Controller (MCT).
   This fault is reported via a transfer error indication to the system.
   Read this bit to identify the reason of fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_SYS_XFR_ERR                   (76U)
/* Debug Activation Error.
   Specifies whether an unintended debug is activated.
   This field monitors unintended debug activation. It displays 1 as its value when the core is in halted state
   with the application debug or debugger request not enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 5.*/
#define EMCEM_DCM_NCF_5_DBG_ACTIVATION                (77U)
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || \
     ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) \
   )
/* Integrity(EDC) error on TCM read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_TCM_EDC_ERR_OUT            (78U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_78                         (78U)
#endif
#if( ( SAFETY_BASE_S32K314 == 1 ) || ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || \
     ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) || ( SAFETY_BASE_S32K344 == 1 ) || \
     ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* EMAC Read Data EDC Error.
   Specifies whether an integrity error is reported on the EMAC read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_ENET_EDC_ERR_OUT           (79U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_79                         (79U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_80                         (80U)
/* eDMA Read Data EDC Error.
   Specifies whether an integrity error is reported on the eDMA read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_EDMA_ERR_OUT               (81U)
#if( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K324 == 1 ) || ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Integrity error on CM7_1 peripheral read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBP_ERR_OUT            (82U)
/* Integrity error on CM7_1 main read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBM_ERR_OUT            (83U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_82                         (82U)
/* Reserved */
#define EMCEM_DCM_RESERVED_83                         (83U)
#endif
/* Cortex-M7_0 AHBP Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_0 core's peripheral read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBP_ERR_OUT            (84U)
/* Cortex-M7_0 AHBM Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_0 core's main read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBM_ERR_OUT            (85U)
/* HSE_B Read Data EDC Error.
   Specifies whether an integrity error is reported on the HSE_B read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_HSE_ERR_OUT                (86U)
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 )  || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Cortex-M7_2 AHBP Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_2 core's peripheral read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBP_RDATA_EDC_ERR      (87U)
/* Cortex-M7_2 AHBM Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_2 core's main read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBM_RDATA_EDC_ERR      (88U)
/* Cortex-M7_2 D-cache Data ECC Error.
   Specifies whether the Cortex-M7_2 core's D-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DCDATA_ECC_ERR          (89U)
/* Cortex-M7_2 D-cache Tag ECC Error.
   Specifies whether the Cortex-M7_2 core's D-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DCTAG_ECC_ERR           (90U)
/* Cortex-M7_2 I-cache Data ECC Error.
   Specifies whether the Cortex-M7_2 core's I-cache data memory reported a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ICDATA_ECC_ERR          (91U)
/* Cortex-M7_2 I-cache Tag ECC Error.
   Specifies whether the Cortex-M7_2 core's I-cache tag memory reported a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ICTAG_ECC_ERR           (92U)
/* Cortex-M7_2 ITCM ECC Error.
   Specifies whether the Cortex-M7_2 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ITCM_ECC_ERR            (93U)
/* Cortex-M7_2 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_2 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_2 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DTCM0_ECC_ERR           (94U)
/* Cortex-M7_2 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_2 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_2 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DTCM1_ECC_ERR           (95U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_87                         (87U)
/* Reserved */
#define EMCEM_DCM_RESERVED_88                         (88U)
/* Reserved */
#define EMCEM_DCM_RESERVED_89                         (89U)
/* Reserved */
#define EMCEM_DCM_RESERVED_90                         (90U)
/* Reserved */
#define EMCEM_DCM_RESERVED_91                         (91U)
/* Reserved */
#define EMCEM_DCM_RESERVED_92                         (92U)
/* Reserved */
#define EMCEM_DCM_RESERVED_93                         (93U)
/* Reserved */
#define EMCEM_DCM_RESERVED_94                         (94U)
/* Reserved */
#define EMCEM_DCM_RESERVED_95                         (95U)
#endif
/* Following faults are available only for these derivatives:
     S32K328, S32K338, S32K348, S32K358, S32K388, S32K389 */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* Reserved */
#define EMCEM_DCM_RESERVED_96                         (96U)
/* Reserved */
#define EMCEM_DCM_RESERVED_97                         (97U)
/* Reserved */
#define EMCEM_DCM_RESERVED_98                         (98U)
/* Uncorrectable ECC error status from flashA interface of QuadSPI.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_QSPI_FLASHA_ECC_ERR           (99U)
/* Reserved */
#define EMCEM_DCM_RESERVED_100                        (100U)
/* Reserved */
#define EMCEM_DCM_RESERVED_101                        (101U)
/* Reserved */
#define EMCEM_DCM_RESERVED_102                        (102U)
/* Reserved */
#define EMCEM_DCM_RESERVED_103                        (103U)
/* Reserved */
#define EMCEM_DCM_RESERVED_104                        (104U)
/* Reserved */
#define EMCEM_DCM_RESERVED_105                        (105U)
/* Reserved */
#define EMCEM_DCM_RESERVED_106                        (106U)
/* Reserved */
#define EMCEM_DCM_RESERVED_107                        (107U)
/* Reserved */
#define EMCEM_DCM_RESERVED_108                        (108U)
/* Reserved */
#define EMCEM_DCM_RESERVED_109                        (109U)
/* Reserved */
#define EMCEM_DCM_RESERVED_110                        (110U)
/* Reserved */
#define EMCEM_DCM_RESERVED_111                        (111U)
/* Reserved */
#define EMCEM_DCM_RESERVED_112                        (112U)
/* Reserved */
#define EMCEM_DCM_RESERVED_113                        (113U)
/* Reserved */
#define EMCEM_DCM_RESERVED_114                        (114U)
/* Reserved */
#define EMCEM_DCM_RESERVED_115                        (115U)
/* Reserved */
#define EMCEM_DCM_RESERVED_116                        (116U)
/* Reserved */
#define EMCEM_DCM_RESERVED_117                        (117U)
/* Reserved */
#define EMCEM_DCM_RESERVED_118                        (118U)
/* Reserved */
#define EMCEM_DCM_RESERVED_119                        (119U)
/* Reserved */
#define EMCEM_DCM_RESERVED_120                        (120U)
/* Reserved */
#define EMCEM_DCM_RESERVED_121                        (121U)
/* AIPS0 IAHB Gasket Alarm Status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AIPS0_GSKT_ALARM              (122U)
/* Reserved */
#define EMCEM_DCM_RESERVED_123                        (123U)
/* Reserved */
#define EMCEM_DCM_RESERVED_124                        (124U)
/* Reserved */
#define EMCEM_DCM_RESERVED_125                        (125U)
/* Status of TCM_PRAM AXBS_Lite safety alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_TCM_PRAM_AXBS_ALARM           (126U)
/* Reserved */
#define EMCEM_DCM_RESERVED_127                        (127U)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_0 AHBM Alarm Status
   Specifies the Cortex-M7_0 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBM_ALARM              (128U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_128                        (128U)
#endif
/* Reserved */
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_1 AHBM Alarm Status
   Specifies the Cortex-M7_1 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBM_ALARM              (129U)
#else
#define EMCEM_DCM_RESERVED_129                        (129U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_2 AHBM Alarm Status
   Specifies the Cortex-M7_2 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBM_ALARM              (130U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_130                        (130U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_0 AHBP Alarm Status
   Specifies the Cortex-M7_0 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBP_ALARM              (131U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_131                        (131U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_1 AHBP Alarm Status
   Specifies the Cortex-M7_1 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBP_ALARM              (132U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_132                        (132U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex-M7_2 AHBP Alarm Status
   Specifies the Cortex-M7_2 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBP_ALARM              (133U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_133                        (133U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_134                        (134U)
/* Reserved */
#define EMCEM_DCM_RESERVED_135                        (135U)
/* Reserved */
#define EMCEM_DCM_RESERVED_136                        (136U)
/* Reserved */
#define EMCEM_DCM_RESERVED_137                        (137U)
/* Reserved */
#define EMCEM_DCM_RESERVED_138                        (138U)
/* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL.
   Read this bit to identify the reason of fault in case of FCCU NCF4. */
#define EMCEM_DCM_NCF_4_VDD1P1_GNG2_ERR               (139U)
/* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL.
   Read this bit to identify the reason of fault in case of FCCU NCF4. */
#define EMCEM_DCM_NCF_4_VDD2P5_GNG2_ERR               (140U)
/* Reserved */
#define EMCEM_DCM_RESERVED_141                        (141U)
/* Reserved */
#define EMCEM_DCM_RESERVED_142                        (142U)
/* Reserved */
#define EMCEM_DCM_RESERVED_143                        (143U)
/* Reserved */
#define EMCEM_DCM_RESERVED_144                        (144U)
/* Reserved */
#define EMCEM_DCM_RESERVED_145                        (145U)
/* Reserved */
#define EMCEM_DCM_RESERVED_146                        (146U)
/* Reserved */
#define EMCEM_DCM_RESERVED_147                        (147U)
/* Reserved */
#define EMCEM_DCM_RESERVED_148                        (148U)
/* Reserved */
#define EMCEM_DCM_RESERVED_149                        (149U)
/* Reserved */
#define EMCEM_DCM_RESERVED_150                        (150U)
/* Reserved */
#define EMCEM_DCM_RESERVED_151                        (151U)
/* Reserved */
#define EMCEM_DCM_RESERVED_152                        (152U)
/* Reserved */
#define EMCEM_DCM_RESERVED_153                        (153U)
/* Reserved */
#define EMCEM_DCM_RESERVED_154                        (154U)
/* Reserved */
#define EMCEM_DCM_RESERVED_155                        (155U)
/* CM7_0 AHBS interface IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBS_ALARM              (156U)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* CM7_1 AHBS interface IAHB Gasket monitor alarm status.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBS_ALARM              (157U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_157                        (157U)
#endif
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || \
     ( SAFETY_BASE_S32K389 == 1 ) \
   )
/* CM7_2 AHBS interface IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBS_ALARM              (158U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_158                        (158U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_159                        (159U)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
/* PRAM0 gasket alarm.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PRAM0_GSKT_ALARM              (160U)
/* PRAM1 gasket alarm.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PRAM1_GSKT_ALARM              (161U)
/* PRAM2 TCM gasket alarm.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PRAM2_TCM_GSKT_ALARM          (162U)
/* PRAM2 gasket alarm.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PRAM2_GSKT_ALARM              (163U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_160                        (160U)
/* Reserved */
#define EMCEM_DCM_RESERVED_161                        (161U)
/* Reserved */
#define EMCEM_DCM_RESERVED_162                        (162U)
/* Reserved */
#define EMCEM_DCM_RESERVED_163                        (163U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* CM7_3 core lockup status.
   Read this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_CM7_3_LOCKUP                  (164U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_164                        (164U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex M7 cores (CM7_2 and CM7_2_checker core) lockstep error status.
   Read this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_CM7_2_RCCU1_ALARM             (165U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_165                        (165U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Cortex M7 cores (CM7_2 and CM7_2_checker core) redundant lockstep error status.
   Read this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_CM7_2_RCCU2_ALARM             (166U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_166                        (166U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Peripheral AXBS bridge S3 IAHB gasket alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PERIPH_AXBS_S3_GSKT_ALARM     (167U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_167                        (167U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_168                        (168U)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* EMAC2 IAHB gasket alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_EMAC2_GSKT_ALARM              (169U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_169                        (169U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Integrity(EDC) error on EMAC2 read data for safety.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_EMAC2_RDATA_EDC_ERR           (170U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_170                        (170U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Integrity error on CM7_3 peripheral read data for safety.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_3_AHBP_RDATA_EDC_ERR      (171U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_171                        (171U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Integrity error on CM7_3 main read data for safety.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_3_AHBM_RDATA_EDC_ERR      (172U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_172                        (172U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* HSE_AES_ACCEL AXBS_Lite safety alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_HSE_AES_ACCEL_AXBS_ALARM      (173U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_173                        (173U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* CM7_3 AHBS interface IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_3_AHBS_ALARM              (174U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_174                        (174U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_175                        (175U)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Integrity error on ACE ACCEL RESULT DMA master port read data for safety.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_ACE_RESULT_RDATA_EDC_ERR      (176U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_176                        (176U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Integrity error on ACE ACCEL FEED DMA master port read data for safety.\
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_ACE_FEED_RDATA_EDC_ERR        (177U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_177                        (177U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* AES_ACCEL AXBS_Lite safety alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AES_ACCEL_AXBS_ALARM          (178U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_178                        (178U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* AES ACCEL IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AES_ACCEL_GSKT_ALARM          (179U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_179                        (179U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_180                        (180U)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of CM7_3 AHBM interface IAHB Gasket monitor alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_3_AHBM_ALARM              (181U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_181                        (181U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of CM7_3 AHBP interface IAHB Gasket monitor alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_3_AHBP_ALARM              (182U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_182                        (182U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Multi bit ECC error from CM7_3 DCache data memory.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_DCDATA_ECC_ERR          (183U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_183                        (183U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Multi bit ECC error from CM7_3 DCache tag memory.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_DCTAG_ECC_ERR           (184U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_184                        (184U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Multi bit ECC error from CM7_3 ICache data memory.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_ICDATA_ECC_ERR          (185U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_185                        (185U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Multi bit ECC error from CM7_3 ICache tag memory.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_ICTAG_ECC_ERR           (186U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_186                        (186U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Uncorrectable ECC error from CM7_3 Instruction TCM memory.
   This uncorrectable ECC error consists of multi-bit data ECC error and address ECC error.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_ITCM_ECC_ERR            (187U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_187                        (187U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Uncorrectable ECC error from CM7_3 Data TCM memory block 0.
   This uncorrectable ECC error consists of multi-bit data ECC error and address ECC error. The CM7_3 Data TCM physically consists of two blocks.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_DTCM0_ECC_ERR           (188U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_188                        (188U)
#endif
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* Status of Uncorrectable ECC error from CM7_3 Data TCM memory block 1.
   This uncorrectable ECC error consists of multi-bit data ECC error and address ECC error. The CM7_3 Data TCM physically consists of two blocks.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_3_DTCM1_ECC_ERR           (189U)
#else
/* Reserved */
#define EMCEM_DCM_RESERVED_189                        (189U)
#endif
/* Reserved */
#define EMCEM_DCM_RESERVED_190                        (190U)
/* Reserved */
#define EMCEM_DCM_RESERVED_191                        (191U)
#if( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
/* AES ACCEL FEED DMA_TCD memory uncorrectable ECC error status.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_FEED_DMA_TCD_ECC_ERR      (192U)
/* AES ACCEL FEED DMA TCD Address ECC Error Status.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_FEED_DMA_TCD_ADDR_ECC_ERR (193U)
/* AES ACCEL RESULT DMA_TCD memory uncorrectable ECC error status.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_RESULT_DMA_TCD_ECC_ERR    (194U)
/* AES ACCEL RESULT DMA_TCD Address ECC Error Status
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_RESULT_DMA_TCD_ADDR_ECC_ERR (195U)
/* AES Key Property CRC Safety Error status
   Read this bit to identify the reason of fault in case of FCCU NCF 2.*/
#define EMCEM_DCM_NCF_2_AES_KP_CRC_SAFETY_ERR           (196U)
/* AES FEED DMA DID Error Status.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_FEED_DID_SAFETY_ERR       (197U)
/* AES RESULT DMA DID error status.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_AES_RESULT_DID_SAFETY_ERR     (198U)
#endif
#if( SAFETY_BASE_S32K388 == 1 )
/* Reserved */
#define EMCEM_DCM_RESERVED_199                        (199U)
/* Reserved */
#define EMCEM_DCM_RESERVED_200                        (200U)
/* Reserved */
#define EMCEM_DCM_RESERVED_201                        (201U)
/* Reserved */
#define EMCEM_DCM_RESERVED_202                        (202U)
/* Reserved */
#define EMCEM_DCM_RESERVED_203                        (203U)
/* Reserved */
#define EMCEM_DCM_RESERVED_204                        (204U)
/* Reserved */
#define EMCEM_DCM_RESERVED_205                        (205U)
/* Reserved */
#define EMCEM_DCM_RESERVED_206                        (206U)
/* Reserved */
#define EMCEM_DCM_RESERVED_207                        (207U)
/* Reserved */
#define EMCEM_DCM_RESERVED_208                        (208U)
/* Reserved */
#define EMCEM_DCM_RESERVED_209                        (209U)
/* Reserved */
#define EMCEM_DCM_RESERVED_210                        (210U)
/* Reserved */
#define EMCEM_DCM_RESERVED_211                        (211U)
/* Reserved */
#define EMCEM_DCM_RESERVED_212                        (212U)
/* Reserved */
#define EMCEM_DCM_RESERVED_213                        (213U)
/* Reserved */
#define EMCEM_DCM_RESERVED_214                        (214U)
/* Reserved */
#define EMCEM_DCM_RESERVED_215                        (215U)
/* Reserved */
#define EMCEM_DCM_RESERVED_216                        (216U)
/* Reserved */
#define EMCEM_DCM_RESERVED_217                        (217U)
/* Reserved */
#define EMCEM_DCM_RESERVED_218                        (218U)
/* Reserved */
#define EMCEM_DCM_RESERVED_219                        (219U)
/* Reserved */
#define EMCEM_DCM_RESERVED_220                        (220U)
/* Reserved */
#define EMCEM_DCM_RESERVED_221                        (221U)
/* Reserved */
#define EMCEM_DCM_RESERVED_222                        (222U)
/* Reserved */
#define EMCEM_DCM_RESERVED_223                        (223U)
#elif( SAFETY_BASE_S32K389 == 1 )
/* Flash2 Code ECC Uncorrectable Error. The errors are reported from the FMU and are connected to FCCU NCFs.
   These are also connected to ERM. See ERM chapter for the memory errors and mapping onto ERM channels.
   Read this bit to identify the reason of fault in case of FCCU NCF 3.
   The path is from FMU to PFLASH controller to ERM to FCCU. */
#define EMCEM_DCM_NCF_3_PF1_0_CODE_ECC_ERR            (199U)
/* Flash2 Data ECC Uncorrectable Error. The errors are reported from the FMU and are connected to FCCU NCFs.
   These are also connected to ERM. See ERM chapter for the memory errors and mapping onto ERM channels.
   Read this bit to identify the reason of fault in case of FCCU NCF 3.
   The path is from FMU to PFLASH controller to ERM to FCCU */
#define EMCEM_DCM_NCF_3_PF1_0_DATA_ECC_ERR            (200U)
/* Flash3 Code ECC Uncorrectable Error. The errors are reported from the FMU and are connected to FCCU NCFs.
   These are also connected to ERM. See ERM chapter for the memory errors and mapping onto ERM channels.
   Read this bit to identify the reason of fault in case of FCCU NCF 3.
   The path is from FMU to PFLASH controller to ERM to FCCU. */
#define EMCEM_DCM_NCF_3_PF1_1_CODE_ECC_ERR            (201U)
/* Flash3 Data ECC Uncorrectable Error. The errors are reported from the FMU and are connected to FCCU NCFs.
   These are also connected to ERM. See ERM chapter for the memory errors and mapping onto ERM channels.
   Read this bit to identify the reason of fault in case of FCCU NCF 3.
   The path is from FMU to PFLASH controller to ERM to FCCU. */
#define EMCEM_DCM_NCF_3_PF1_1_DATA_ECC_ERR            (202U)
/* Flash1 EDC Error. Status of flash1 ECC correction error through EDC reported by FMU.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH1_EDC_ERR                (203U)
/* Flash1 Address Encode Error. In address decoding, if multiple or no address line is selected, FMU reports address encode error.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH1_ADDR_ENC_ERR           (204U)
/* Flash1 Reference Error. Flash1 reference current loss or read voltage error while prevoius read.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH1_REF_ERR                (205U)
/* Flash1 Reset Error Status. This error indication is set when flash1 encounters errors during its reset reads.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH1_RST_ERR                (206U)
/* Transaction Monitor Mismatch Error From Flash Controller1
   This alarm idicates that the flash controller1 detected a transaction monitor mismatch when compared to flash1 safety feedback output. */
#define EMCEM_DCM_NCF_3_FLASH1_ACCESS_ERR             (207U)
/* ECC Error From Flash Controller1. This alarm indicates that the flash controller1 detected an error in the address ECC manipulation logic through EDC.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH1_ECC_ERR                (208U)
/* PRAM3 Multi-bit ECC Error Status. Multi-bit ECC error from SRAM3.
   Read this bit to identify the reason of fault in case of FCCU NCF 2 */
#define EMCEM_DCM_NCF_2_PRAM3_ECC_ERR                 (209U)
/* PRAM3 FCCU Alarm Status. Status of PRAM3 safety alarm. This alarm is set on faulty SRAM3 read or read modify error.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM3_FCCU_ALARM              (210U)
/* Status of PFLASH0 safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF0_0_CMP_ALARM               (211U)
/* Status of PFLASH1 safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF0_1_CMP_ALARM               (212U)
/* Status of PFLASH2 safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_0_CMP_ALARM               (213U)
/* Status of PFLASH3 safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_1_CMP_ALARM               (214U)
/* Status of PFLASH0 checker (redundant) safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF0_0_CHK_CMP_ALARM           (215U)
/* Status of PFLASH1 checker (redundant) safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF0_1_CHK_CMP_ALARM           (216U)
/* Status of PFLASH2 checker (redundant) safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_0_CHK_CMP_ALARM           (217U)
/* Status of PFLASH3 checker (redundant) safety comparator alarm.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_1_CHK_CMP_ALARM           (218U)
/* Reserved */
#define EMCEM_DCM_RESERVED_219                        (219U)
/* Reserved */
#define EMCEM_DCM_RESERVED_220                        (220U)
/* Reserved */
#define EMCEM_DCM_RESERVED_221                        (221U)
/* Reserved */
#define EMCEM_DCM_RESERVED_222                        (222U)
/* Reserved */
#define EMCEM_DCM_RESERVED_223                        (223U)
#endif
#endif

/* Total count of DCM faults */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
#define DCM_NCF_TOTAL_NUMBER                          (192U)
#elif( ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) )
#define DCM_NCF_TOTAL_NUMBER                          (224U)
#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#define DCM_NCF_TOTAL_NUMBER                          (96U)
#endif

#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) || \
     ( SAFETY_BASE_S32K388 == 1 ) \
   )
/* DCMROD4 MASK for mask out DCM fault causing Errata ERR051778 - mask out DCMROD4 bits 18 and 19 */
#define EMCEM_NCF_3_ERRATA_DCMROD4_MASK (0xFFF3FFFFUL)
#endif
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/


/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#if( ( SAFETY_BASE_S32K364 == 0 ) & ( SAFETY_BASE_S32K366 == 0 ) & ( SAFETY_BASE_S32K374 == 0 ) & ( SAFETY_BASE_S32K376 == 0 ) & \
     ( SAFETY_BASE_S32K394 == 0 ) & ( SAFETY_BASE_S32K396 == 0 ) \
   )
#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/* Mask array mapping DCM faults across DCMROD registers to FCCU NCF faults */
extern const uint32 au32NCFDCMMask[FCCU_NCF_COUNT * DCM_FAULT_REGISTER_COUNT];

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_8
#include "eMcem_MemMap.h"

/* Array mapping NCF fault IDs to DCM fault ID. Index is DCM ID, value is NCF ID */
extern const uint8 au8NCFIdList[DCM_NCF_TOTAL_NUMBER];

#define EMCEM_STOP_SEC_CONST_8
#include "eMcem_MemMap.h"
#endif
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* EMCEM_DCMNCFLIST_S32K3XX_H */

/** @} */
