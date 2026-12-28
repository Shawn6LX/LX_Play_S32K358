/**
*   @file    eMcem_DcmNcfList_S32K3E.h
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

#ifndef EMCEM_DCMNCFLIST_S32K3E_H
#define EMCEM_DCMNCFLIST_S32K3E_H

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
#define EMCEM_DCMNCFLIST_S32K3E_SW_MAJOR_VERSION             1
#define EMCEM_DCMNCFLIST_S32K3E_SW_MINOR_VERSION             0
#define EMCEM_DCMNCFLIST_S32K3E_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_DCMNCFLIST_S32K3E_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3E_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3E_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_DcmNcfList_S32K3E.h and S32_SPD version are different"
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
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_0_LUP            (0U)
/* CM7_1 core lockup status.
Specifies whether the Cortex-M7_0 core is in the Lockup state.
Refer to this bit to identify the reason of fault in case of FCCU NCF 0 */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_1_LUP            (1U)
/* HSE_B Core Lockup Status.
   Specifies whether the HSE_B core is in the Lockup state.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_HSE_CORE_LOCK               (2U)
/* Cortex-M7 Core Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_RCCU1            (3U)
/* Cortex-M7 Core Redundant Lockstep Error Status.
   Specifies whether RCCU reported a lockstep alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_PLTFRM_CM7_RCCU2            (4U)
/* TCM IAHB Gasket Monitor Alarm Status.
   Specifies whether the TCM IAHB gasket reported an alarm. If the value of this field is 1, the gasket reports a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_TCM_GSKT_ALARM              (5U)
/* eDMA System Gasket Alarm Status.
   Specifies whether the IAHB gasket safety alarm, from the eDMA system AXBS IAHB gasket, reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_DMA_SYS_GSKT_ALARM          (6U)
/* eDMA Peripheral Gasket Alarm Status.
   Specifies whether the eDMA peripheral AXBS IAHB gasket reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_DMA_PERIPH_GSKT_ALARM       (7U)
/* System AXBS Safety Alarm Status.
   Specifies whether the system AXBS indicated a safety alarm.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ALARM             (8U)
/* eDMA AXBS_Lite Safety Alarm Status.
   Specifies whether eDMA AXBS_Lite reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ERR               (9U)
/* Reserved */
#define EMCEM_DCM_RESERVED_10                       (10U)
/* HSE IAHB Gasket Alarm Status.
   Specifies whether the HSE_B IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_HSE_GSKT_MON_ALARM          (11U)
/* QuadSPI IAHB Gasket Alarm Status.
   Specifies whether the QuadSPI IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_QSPI_GSKT_MON_ALARM         (12U)
/* Reserved */
#define EMCEM_DCM_RESERVED_13                       (13U)
/* Reserved */
#define EMCEM_DCM_RESERVED_14                       (14U)
/* Address EDC Error Status.
   Specifies whether an integrity error occurred on address for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AD_EDC_ERR_OUT              (15U)
/* Data EDC Error.
   Specifies whether an integrity error occurred on address for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_WR_EDC_ERR_OUT              (16U)
/* TCM AHB Splitter Safety Alarm Status.
   Specifies whether the TCM AHB splitter reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_AXBS_FCCU_ERROR             (17U)
/* EMAC IAHB Gasket Alarm Status.
   Specifies whether the EMAC IAHB gasket reported an alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_EMAC_FCCU_ERR               (18U)
/* Peripheral AXBS_Lite Safety Alarm Status.
   Specifies whether peripheral AXBS_Lite reported a safety alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_PERIPH_AXBS_ALARM           (19U)
/* Flash Memory 3 Code ECC Uncorrectable Error.
    pecifies whether FMU reported uncorrectable errors in the flash memory controller port 3 code memory.
    The errors are reported from FMU and are connected to FCCU NCFs. These are also connected to ERM.
    See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
    The path is from FMU to PFLASH controller, and then from ERM to FCCU.
    Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF3_CODE_ECC_ERR            (20U)
/* Program Flash Memory 3 Data ECC Uncorrectable Error.
   Specifies whether FMU reported an uncorrectable error in the flash memory controller port 3 data memory.
   The errors are reported from FMU and are connected to FCCU NCFs. These are also connected to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   The path is from FMU to PFLASH controller, and then from ERM to FCCU.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF3_DATA_ECC_ERR            (21U)
/* Error In Life Cycle Scanning.
   Specifies whether an error occurred during life-cycle scanning.
   Read this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_LC_ERR                      (22U)
/* Reserved */
#define EMCEM_DCM_RESERVED_23                       (23U)
/* Multi-Bit ECC Error From PRAM1.
   Specifies whether a multi-bit ECC error occurred from PRAM1.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM1_MULTI_ERR             (24U)
/* Multi-Bit ECC Error From PRAM0.
   Specifies whether a multi-bit ECC error occurred from PRAM0.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM0_MULTI_ERR             (25U)
/* Cortex-M7_0 D-cache Data Memory ECC Error.
   Specifies whether the Cortex-M7_0 core's D-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_ERR                   (26U)
/* Multi bit ECC error from CM7_1 DCache data memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_ERR                   (27U)
/* Cortex-M7_0 D-cache Tag ECC Error.
   Specifies whether the Cortex-M7_0 core's D-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_TAG_ERR               (28U)
/* Multi bit ECC error from CM7_1 DCache tag memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_TAG_ERR               (29U)
/* Cortex-M7_0 I-cache Data ECC Error.
   Specifies whether the Cortex-M7_0 core's I-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_IC_MULTI_ERR          (30U)
/* Multi bit ECC error from CM7_1 ICache data memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_IC_MULTI_ERR          (31U)
/* Cortex-M7_0 I-cache Tag ECC Error.
   Specifies whether the Cortex-M7_0 core's I-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_0_TAG_MULTI_ERR         (32U)
/* Multi bit ECC error from CM7_1 ICache tag memory.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_1_TAG_MULTI_ERR         (33U)
/* Cortex-M7_0 ITCM ECC Error.
   Specifies whether the Cortex-M7_0 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_ITCM_MULTI_ERR              (34U)
/* Cortex-M7_0 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_0 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_0 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D0TCM_MULTI_ERR             (35U)
/* Cortex-M7_0 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_0 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_0 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D1TCM_MULTI_ERR             (36U)
/* Cortex-M7_1 ITCM ECC Error.
   Specifies whether the Cortex-M7_1 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_ITCM_MULTI_ERR_CM7_1        (37U)
/* Cortex-M7_1 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_1 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_1 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D0TCM_MULTI_ERR_CM7_1       (38U)
/* Cortex-M7_1 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_1 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_1 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_D1TCM_MULTI_ERR_CM7_1       (39U)
/* Reserved */
/* ------------------------------------------------------------------------- */
/* *** EMCEM_DCM_RESERVED_40_VIRT_DCM_NCF_2_TCD_RAM_ERR Fault is reserved and by-passed through ERM module due to ERRATA: ERR051256 ***
   *** Fault serves as sCheck virtual Fault ONLY!
 */
#define EMCEM_DCM_RESERVED_40_VIRT_DCM_NCF_2_TCD_RAM_ERR (40U)
/* PRAM0 FCCU Alarm Status.
   Specifies whether PRAM0 reported a safety alarm.
   This field specifies the status of the PRAM0 safety alarm, whether the alarm is set on faulty PRAM0 read or read-modify error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM0_AHB_ALARM             (41U)
/* PRAM1 FCCU Alarm Status.
   Specifies whether PRAM1 reported a safety alarm.
   This field specifies the status of the PRAM1 safety alarm, whether the alarm is set on faulty PRAM1 read or read-modify error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_PRAM1_AHB_ALARM             (42U)
/* HSE_B RAM Uncorrectable ECC Status.
   Specifies whether HSE_B RAM reported an uncorrectable ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_UNCORR_ECC                  (43U)
/* Program Flash Memory 0 Code ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 0 code memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PFO_CODE_ERR                (44U)
/* Program Flash Memory 0 Data ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 0 data memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PFO_DATA_ERR                (45U)
/* Program Flash Memory 1 Code ECC Error Status.
    Specifies whether FMU reported uncorrectable errors in the flash memory controller port 1 code memory.
    These errors are connected to FCCU NCFs and to ERM.
    See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
    Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_CODE_ERR                (46U)
/* Program Flash Memory 1 Data ECC Error Status.
   Specifies whether FMU reported uncorrectable errors in the flash memory controller port 1 data memory.
   These errors are connected to FCCU NCFs and to ERM.
   See the "Error Reporting Module (ERM)" chapter for memory errors and mapping onto ERM channels.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF1_DATA_ERR                (47U)
/* Flash2 code ECC uncorrectable error (design path FMU - PlashC- ERM- FCCU).
   Refer to this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF2_CODE_ERR                (48U)
/* Flash2 data ECC uncorrectable error (design path FMU - PlashC- ERM- FCCU).
   Refer to this bit to identify the reason of fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_PF2_DATA_ERR                (49U)
/* Flash Memory EDC Error Status.
   Specifies whether FMU reported an integrity error after an ECC correction error in the flash memory.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_ERR_LATE             (50U)
/* Flash Memory Address Encode Error Status.
   Specifies whether FMU reported an address encode error in the flash memory.
   During address decoding, if multiple or no address line is selected, FMU reports an address encode error.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_ENC_ERR              (51U)
/* Flash Memory Reference Error Status.
   Specifies whether the flash memory encountered a reference current loss or read voltage error during previous read(s).
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_CURR_ERR             (52U)
/* Flash Reset Error Status.
   Specifies whether the flash memory encountered a flash memory reset error during its reset reads.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH0_RST_ERR              (53U)
/* Flash Memory Scan Error Status.
   Specifies whether the flash memory encountered an error during the DCM flash scanning process because of invalid data.
   Read this field to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_FLASH_FAULT                 (54U)
/* Reserved */
#define EMCEM_DCM_RESERVED_55                       (55U)
/* Reserved */
/* ------------------------------------------------------------------------- */
/* *** EMCEM_DCM_RESERVED_56_VIRT_DCM_NCF_3_FLASH_ACC_ERR Fault is reserved and by-passed through ERM module due to ERRATA: ERR051358 ***
   *** Fault serves as sCheck virtual Fault ONLY!
 */
#define EMCEM_DCM_RESERVED_56_VIRT_DCM_NCF_3_FLASH_ACC_ERR (56U)
/* ECC Error From Flash Controller.
   This alarm Specifies that the flash controller detected an error in the address ECC manipulation logic through EDC.
   Read this bit to identify the reason for a fault in case of FCCU NCF 3. */
#define EMCEM_DCM_NCF_3_EDC_FCCU_ALARM              (57U)
/* Go/No-go Indicator For VDD1PD1.
   Specifies whether the VDD1PD1 (double-bond) supply going to PLL is clean.
   Read this field to identify the reason for a fault in case of FCCU NCF 4.
   If this field = 1, the "go" indication specifies a clean supply, and if this field = 0, the "no-go" indication specifies
   an unclean supply with a fault in the double-bond connection or its routing within the chip. */
#define EMCEM_DCM_NCF_4_INV_OUT0                    (58U)
/* Go/No-go Indicator For VDD_HV_FLA.
   Specifies whether the VDD_HV_FLA (double-bond) supply going to XOSC and PLL is clean.
   Read this field to identify the reason for a fault in case of FCCU NCF 4.
   If this field = 1, the "go" indication specifies a clean supply, and if this field = 0, the "no-go" indication specifies
   an unclean supply with a fault in the double-bond connection or its routing within the chip. */
#define EMCEM_DCM_NCF_4_INV_OUT1                    (59U)
/* Reserved */
#define EMCEM_DCM_RESERVED_60                       (60U)
/* Accidental Partial Test Activation 0 Error.
   Specifies whether partial test 0 is activated accidentally.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_FAULT_MONITOR0              (61U)
/* Accidental Partial Test Activation 1 Error.
   Specifies whether partial test 1 is activated accidentally.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_FAULT_MONITOR1              (62U)
/* CM7_2 Core Lockup Status.
   Read this bit to identify the reason of fault in case of FCCU NCF 0. */
#define EMCEM_DCM_NCF_0_CM7_2_LOCKUP                (63U)
/* Reserved */
#define EMCEM_DCM_RESERVED_64                       (64U)
/* INTM_0 Error.
   Specifies whether INTM_0 reported an error.
   The reported error is recorded in INTM.INTM_STATUS0.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR0               (65U)
/* INTM_1 Error.
   Specifies whether INTM_1 reported an error.
   The reported error is recorded in INTM.INTM_STATUS1.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR1               (66U)
/* INTM_2 Error.
   Specifies whether INTM_2 reported an error.
   The reported error is recorded in INTM.INTM_STATUS2.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR2               (67U)
/* INTM_3 Error.
   Specifies whether INTM_3 reported an error.
   The reported error is recorded in INTM.INTM_STATUS3.
   See the "Functional description" section of the "Interrupt Monitor (INTM)" chapter for details.
   Read this field to identify the reason for a fault in case of FCCU NCF 6. */
#define EMCEM_DCM_NCF_6_INTC_MON_ERR3               (68U)
/* Software NCF 0 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF0] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_0                    (69U)
/* Software NCF1 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF1] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_1                    (70U)
/* Software NCF2 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF2] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_2                    (71U)
/* Software NCF3 Status.
   Specifies whether DCMRWF1[FCCU_SW_NCF3] is enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 7. */
#define EMCEM_DCM_NCF_7_SW_NCF_3                    (72U)
/* STCU2 NCF Result Error.
   Specifies whether STCU2 NCF, which is a BIST result error, is reported.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_STCU_NCF                    (73U)
/* MBIST Activation Error.
   Specifies whether an accidental backdoor access is enabled on memories.
   DCMRWD5[MBIST_ACTIVATION_ERR_EN] needs to be disabled on FCCU when performing a fault injection.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_MBIST_BACKDOOR              (74U)
/* STCU2 BIST User Critical Fault (CF).
   Specifies whether MBIST is enabled accidentally when the fault condition is detected in Run mode.
   Read this field to identify the reason for a fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_LMBIST_USER_CF              (75U)
/* MCT Bus ErrorFault reported due to illegal access on MBIST Master Controller (MCT).
   This fault is reported via a transfer error indication to the system.
   Read this bit to identify the reason of fault in case of FCCU NCF 5. */
#define EMCEM_DCM_NCF_5_SYS_XFR_ERR                 (76U)
/* Debug Activation Error.
   Specifies whether an unintended debug is activated.
   This field monitors unintended debug activation. It displays 1 as its value when the core is in halted state
   with the application debug or debugger request not enabled.
   Read this field to identify the reason for a fault in case of FCCU NCF 5.*/
#define EMCEM_DCM_NCF_5_DBG_ACTIVATION              (77U)
/* Integrity(EDC) error on TCM read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_TCM_EDC_ERR_OUT          (78U)
/* EMAC Read Data EDC Error.
   Specifies whether an integrity error is reported on the EMAC read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_ENET_EDC_ERR_OUT         (79U)
/* Reserved */
#define EMCEM_DCM_RESERVED_80                       (80U)
/* eDMA Read Data EDC Error.
   Specifies whether an integrity error is reported on the eDMA read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_EDMA_ERR_OUT             (81U)
/* Integrity error on CM7_1 peripheral read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBP_ERR_OUT          (82U)
/* Integrity error on CM7_1 main read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBM_ERR_OUT          (83U)
/* Cortex-M7_0 AHBP Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_0 core's peripheral read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBP_ERR_OUT          (84U)
/* Cortex-M7_0 AHBM Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_0 core's main read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBM_ERR_OUT          (85U)
/* HSE_B Read Data EDC Error.
   Specifies whether an integrity error is reported on the HSE_B read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_RD_HSE_ERR_OUT              (86U)
/* Cortex-M7_2 AHBP Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_2 core's peripheral read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBP_RDATA_EDC_ERR    (87U)
/* Cortex-M7_2 AHBM Read Data EDC Error.
   Specifies whether an integrity error is reported on the Cortex-M7_2 core's main read data for safety.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBM_RDATA_EDC_ERR    (88U)
/* Cortex-M7_2 D-cache Data ECC Error.
   Specifies whether the Cortex-M7_2 core's D-cache data memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DCDATA_ECC_ERR        (89U)
/* Cortex-M7_2 D-cache Tag ECC Error.
   Specifies whether the Cortex-M7_2 core's D-cache tag memory detected a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DCTAG_ECC_ERR         (90U)
/* Cortex-M7_2 I-cache Data ECC Error.
   Specifies whether the Cortex-M7_2 core's I-cache data memory reported a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ICDATA_ECC_ERR        (91U)
/* Cortex-M7_2 I-cache Tag ECC Error.
   Specifies whether the Cortex-M7_2 core's I-cache tag memory reported a multi-bit ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ICTAG_ECC_ERR         (92U)
/* Cortex-M7_2 ITCM ECC Error.
   Specifies whether the Cortex-M7_2 core's ITCM detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_ITCM_ECC_ERR          (93U)
/* Cortex-M7_2 DTCM 0 ECC Error.
   Specifies whether the Cortex-M7_2 core's DTCM block 0 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_2 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DTCM0_ECC_ERR         (94U)
/* Cortex-M7_2 DTCM 1 ECC Error.
   Specifies whether the Cortex-M7_2 core's DTCM block 1 detected an uncorrectable ECC error.
   This uncorrectable ECC error consists of a multi-bit data ECC error and an address ECC error.
   The Cortex-M7_2 core's DTCM consists of two physical blocks.
   Read this field to identify the reason for a fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_CM7_2_DTCM1_ECC_ERR         (95U)
/* Specifies whether an integrity error is reported on the eDMA1 read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_DMA1_RDATA_EDC_ERR          (96U)
/* Specifies whether an integrity error is reported on the Zipwire read data for safety.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_ZIPWIRE_RDATA_EDC_ERR       (97U)
/* Reserved */
/* ------------------------------------------------------------------------- */
/* *** EMCEM_DCM_RESERVED_98_VIRT_DCM_NCF_2_DMA1_TCD_RAM_ERR Fault is reserved and by-passed through ERM module due to ERRATA: ERR051256 ***
   *** Fault serves as sCheck virtual Fault ONLY!
 */
#define EMCEM_DCM_RESERVED_98_VIRT_DCM_NCF_2_DMA1_TCD_RAM_ERR (98U)
/* Uncorrectable ECC error status from flashA interface of QuadSPI.
   Read this bit to identify the reason of fault in case of FCCU NCF 2. */
#define EMCEM_DCM_NCF_2_QSPI_FLASHA_ECC_ERR         (99U)
/* Specifies whether FCCU detected a SAR_ADC_0 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC0_NCF_ERR            (100U)
/* Specifies whether FCCU detected a SAR_ADC_1 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC1_NCF_ERR            (101U)
/* Specifies whether FCCU detected a SAR_ADC_2 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC2_NCF_ERR            (102U)
/* Specifies whether FCCU detected a SAR_ADC_3 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC3_NCF_ERR            (103U)
/* Specifies whether FCCU detected a SAR_ADC_4 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC4_NCF_ERR            (104U)
/* Specifies whether FCCU detected a SAR_ADC_5 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC5_NCF_ERR            (105U)
/* Specifies whether FCCU detected a SAR_ADC_6 NCF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC6_NCF_ERR            (106U)
/* Specifies whether FCCU detected a SAR_ADC_0 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC0_CF_ERR             (107U)
/* Specifies whether FCCU detected a SAR_ADC_1 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC1_CF_ERR             (108U)
/* Specifies whether FCCU detected a SAR_ADC_2 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC2_CF_ERR             (109U)
/* Specifies whether FCCU detected a SAR_ADC_3 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC3_CF_ERR             (110U)
/* Specifies whether FCCU detected a SAR_ADC_4 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC4_CF_ERR             (111U)
/* Specifies whether FCCU detected a SAR_ADC_5 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC5_CF_ERR             (112U)
/* Specifies whether FCCU detected a SAR_ADC_6 CF.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 9 */
#define EMCEM_DCM_NCF_9_SAR_ADC6_CF_ERR             (113U)
/* ETPU Global Exception detected at FCCU.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 14 */
#define EMCEM_DCM_NCF_14_ETPU_GLEX_ERR              (114U)
/* Specifies whether FCCU reported the OMU_0 Alarm through OMU.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 10 */
#define EMCEM_DCM_NCF_10_OMU_0_ALARM                (115U)
/* Specifies whether FCCU reported the OMU_1 Alarm through OMU.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 10 */
#define EMCEM_DCM_NCF_10_OMU_1_ALARM                (116U)
/* Specifies whether FCCU reported the OMU_2 Alarm through OMU.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 10 */
#define EMCEM_DCM_NCF_10_OMU_2_ALARM                (117U)
/* Specifies whether RCCU_1 reported a lockstep alarm.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 11 */
#define EMCEM_DCM_NCF_11_CM7_2_RCCU1_ALARM          (118U)
/* Specifies whether RCCU_2 reported a lockstep alarm.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 11 */
#define EMCEM_DCM_NCF_11_CM7_2_RCCU2_ALARM          (119U)
/* Specifies the eDMA_1 and checker eDMA_1 lockstep error status.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 12 */
#define EMCEM_DCM_NCF_12_EDMA1_RCCU1_ALARM          (120U)
/* Specifies the eDMA_1 and checker eDMA_1 redundant lockstep error status.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 12 */
#define EMCEM_DCM_NCF_12_EDMA1_RCCU2_ALARM          (121U)
/* Reserved */
#define EMCEM_DCM_RESERVED_122                      (122U)
/* DMA1 System Gasket Alarm.
   Specifies status of IAHB gasket safety alarm from DMA1 system AXBS IHAB gasket.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_DMA1_SYSGSKT_ALARM          (123U)
/* DMA1 Peripheral Gasket Alarm.
   Specifies status of IAHB gasket safety alarm from DMA1 periph AXBS IAHB gasket.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_DMA1_PERGSKT_ALARM          (124U)
/* ZIPWIRE Gasket Alarm.
   Specifies status of IAHB gasket safety alarm from Zipwire IAHB gasket.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_ZIPWIRE_GSKT_ALARM          (125U)
/* Reserved */
#define EMCEM_DCM_RESERVED_126                      (126U)
/* Specifies whether eDMA_1 AXBS_Lite indicated a safety alarm.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_DMA1_AXBS_ALARM             (127U)
/* Cortex-M7_0 AHBM Alarm Status
   Specifies the Cortex-M7_0 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBM_ALARM            (128U)
/* Cortex-M7_1 AHBM Alarm Status
   Specifies the Cortex-M7_1 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBM_ALARM            (129U)
/* Cortex-M7_2 AHBM Alarm Status
   Specifies the Cortex-M7_2 AHBM interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBM_ALARM            (130U)
/* Cortex-M7_0 AHBP Alarm Status
   Specifies the Cortex-M7_0 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBP_ALARM            (131U)
/* Cortex-M7_1 AHBP Alarm Status
   Specifies the Cortex-M7_1 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBP_ALARM            (132U)
/* Cortex-M7_2 AHBP Alarm Status
   Specifies the Cortex-M7_2 AHBP interface IAHB gasket monitor alarm status, showing whether or not the gasket reported a monitor alarm.
   Read this field to identify the reason for a fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBP_ALARM            (133U)
/* Specifies the Zipwire AXBS_Lite safety alarm status.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 1 */
#define EMCEM_DCM_NCF_1_ZIPWIRE_AXBS_ALARM          (134U)
/* Specifies the 3.3 V pad receiver fault status.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 13 */
#define EMCEM_DCM_NCF_13_LVDS_3P3V_RX_FAULT         (135U)
/* Go/Nogo indicator status for VDDA_SDADC supply going to SDADC0.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 4 */
#define EMCEM_DCM_NCF_4_VDDA_SDADC0_GNG_ERR         (136U)
/* Go/Nogo indicator status for VDDA_SDADC supply going to SDADC1.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 4 */
#define EMCEM_DCM_NCF_4_VDDA_SDADC1_GNG_ERR         (137U)
/* Go/Nogo indicator status for VDDA_SWG supply going to SWG0/1.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 4 */
#define EMCEM_DCM_NCF_4_VDDA_SWG_GNG_ERR            (138U)
/* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL.
   Read this bit to identify the reason of fault in case of FCCU NCF4. */
#define EMCEM_DCM_NCF_4_VDD1P1_GNG2_ERR             (139U)
/* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL.
   Read this bit to identify the reason of fault in case of FCCU NCF4. */
#define EMCEM_DCM_NCF_4_VDD2P5_GNG2_ERR             (140U)
/* Multi-bit error on even xmem memory per thread during core access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_EVEN_ECC_CORE_ERR      (141U)
/* Multi-bit error on pmem memory per thread during core access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_PMEM_ECC_CORE_ERR           (142U)
/* Multi-bit error on odd xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_ODD_ECC0_DSP_ERR       (143U)
/* Multi-bit error on odd xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_ODD_ECC1_DSP_ERR       (144U)
/* Multi-bit error on odd xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_ODD_ECC2_DSP_ERR       (145U)
/* Multi-bit error on odd xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_ODD_ECC3_DSP_ERR       (146U)
/* Multi-bit error on even xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_EVEN_ECC0_DSP_ERR      (147U)
/* Multi-bit error on even xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_EVEN_ECC1_DSP_ERR      (148U)
/* Multi-bit error on even xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_EVEN_ECC2_DSP_ERR      (149U)
/* Multi-bit error on even xmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_EVEN_ECC3_DSP_ERR      (150U)
/* Multi-bit error on pmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_PMEM_ECC0_DSP_ERR           (151U)
/* Multi-bit error on pmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_PMEM_ECC1_DSP_ERR           (152U)
/* Multi-bit error on pmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_PMEM_ECC2_DSP_ERR           (153U)
/* Multi-bit error on pmem memory per thread during DSP access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_PMEM_ECC3_DSP_ERR           (154U)
/* Multi-bit error on odd xmem memory per thread during core access.
   Refer to this bit to identify the reason of fault in case of FCCU NCF 8 */
#define EMCEM_DCM_NCF_8_XMEM_ODD_ECC_CORE_ERR       (155U)
/* CM7_0 AHBS interface IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_0_AHBS_ALARM            (156U)
/* CM7_1 AHBS interface IAHB Gasket monitor alarm status.
   Refer this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_1_AHBS_ALARM            (157U)
/* CM7_2 AHBS interface IAHB Gasket monitor alarm status.
   Read this bit to identify the reason of fault in case of FCCU NCF 1. */
#define EMCEM_DCM_NCF_1_CM7_2_AHBS_ALARM            (158U)
/* Reserved */
#define EMCEM_DCM_RESERVED_159                      (159U)

/* Total count of DCM NCFs */
#define DCM_NCF_TOTAL_NUMBER                        (160U)

#if( ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) )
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
#if( ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || \
     ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) \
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

#endif /* EMCEM_DCMNCFLIST_S32K3E_H */

/** @} */
