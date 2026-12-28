/**
*   @file    eMcem_FccuNcfList_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific FCCU NCF list header.
*   @details Contains list of specific FCCU faults for eMcem module.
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
*   Copyright 2018-2021, 2024-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_FCCUNCFLIST_S32K3XX_H
#define EMCEM_FCCUNCFLIST_S32K3XX_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
*/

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
#define EMCEM_FCCUNCFLIST_S32K3XX_SW_MAJOR_VERSION             1
#define EMCEM_FCCUNCFLIST_S32K3XX_SW_MINOR_VERSION             0
#define EMCEM_FCCUNCFLIST_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCUNCFLIST_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCUNCFLIST_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCUNCFLIST_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_FccuNcfList_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* FCCU Specific Errors */

/* NCF[0] M7 lockstep, core lockup, HSE lockup */
#define EMCEM_FCCU_NCF_0_M7_HSE_LOCKUP                 (0U)
/* NCF[1] Interconnect: all EDC bus gaskets, XBIC monitors and platform gaskets */
#define EMCEM_FCCU_NCF_1_GASKET_ERROR_XBAR             (1U)
/* NCF[2] ECC errors: PRAMC, TCMs, Caches, eDMA, EDC after ECC (PRAMC), HSE RAM */
#define EMCEM_FCCU_NCF_2_RAM_ERROR                     (2U)
/* NCF[3] All Flash Errors: FMU, PFALSH, DCM Flash */
#define EMCEM_FCCU_NCF_3_FLASH_ERROR                   (3U)
/* NCF[4] Voltage related errors: PMC 1.1V and 2.5V GnG, PAD overvoltage */
#define EMCEM_FCCU_NCF_4_VOLTAGE_ERROR                 (4U)
/* NCF[5] Debug and Test Monitoring */
#define EMCEM_FCCU_NCF_5_DBG_TEST_MONITORING           (5U)
/* NCF[6] INTM */
#define EMCEM_FCCU_NCF_6_INTM_ERROR                    (6U)
/* NCF[7] SW Notifiation */
#define EMCEM_FCCU_NCF_7_SW_FAULT                      (7U)
#if( SAFETY_BASE_S32K3E )
/* NCF[8] coolflux DSP DD for SDADC */
#define EMCEM_FCCU_NCF_8_DSPSS                         (8U)
/* NCF[9] ADC NCF and CF from all 7 instances */
#define EMCEM_FCCU_NCF_9_SAR_ADC                       (9U)
/* NCF[10] OMU FCCU faults and SAR ADC NCF and CF for all 7 instances*/
#define EMCEM_FCCU_NCF_10_OMU_FAULTS                   (10U)
/* NCF[11] M7 permanent Lockstep Error */
#define EMCEM_FCCU_NCF_11_M7_PERMANENT_LS              (11U)
/* NCF[12] eDMA Lockstep Error */
#define EMCEM_FCCU_NCF_12_EDMA_LS                      (12U)
/* NCF[13] LFAST LVDS PAD fault */
#define EMCEM_FCCU_NCF_13_LFAST_LVDS                   (13U)
/* NCF[14] eTPU SDC and SPRAM ecc faults */
#define EMCEM_FCCU_NCF_14_ETPU_GLOBAL_EXP              (14U)
#endif /* S32K3E */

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

#endif /* EMCEM_FCCUNCFLIST_S32K3XX_H */

/** @} */
