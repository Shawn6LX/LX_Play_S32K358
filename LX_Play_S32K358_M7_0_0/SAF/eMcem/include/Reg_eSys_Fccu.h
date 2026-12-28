/**
*   @file    Reg_eSys_Fccu.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - FCCU register definitions
*   @details FCCU HW-related definition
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
*   Copyright 2012-2014 Freescale
*   Copyright 2016, 2018-2020, 2022-2024 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef REG_ESYS_FCCU_H
#define REG_ESYS_FCCU_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
* @section Reg_eSys_Fccu_h_REF_0409
* Violates MISRA 2012 Advisory Rule 4.9, Used to address array of similar registers.
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "SafetyBase.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_FCCU_REG_SW_MAJOR_VERSION             1
#define EMCEM_FCCU_REG_SW_MINOR_VERSION             0
#define EMCEM_FCCU_REG_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_FCCU_REG_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_FCCU_REG_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_FCCU_REG_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of Reg_eSys_Fccu.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/*
*  FCCU Key to enter Config State (through CTRLK register)
*/
#define FCCU_OP1_KEY_U32                   ((uint32)0x913756AFUL)
/*
*  FCCU Key to enter Normal State (through CTRLK register)
*/
#define FCCU_OP2_KEY_U32                   ((uint32)0x825A132BUL)
/*
*  FCCU Key to transiently lock the config registers.
*  Used inverted key, but any other key than 0xBC locks the configuration
*/
#define FCCU_TRANS_LOCK_KEY_U32            ((uint32)0xFFFFFF43UL)
/*
*  FCCU Key to unlock the transiently locked config registers
*/
#define FCCU_TRANS_UNLOCK_KEY_U32          ((uint32)0x000000BCUL)
/*
*  FCCU Key to permanently lock the config registers
*/
#define FCCU_PERM_LOCK_KEY_U32             ((uint32)0x000000FFUL)
/*
*  FCCU Key to unlock NCF_S registers for write access through NCFK register
*/
#define FCCU_NCF_CLR_KEY_U32               ((uint32)0xAB3498FEUL)
/*
*  FCCU Control Register - R/W always
*/
#define FCCU_CTRL_ADDR32                   ((sBase_PointerSizeType)(FCCU_BASE_ADDR))
/*
*  FCCU CTRL Key Register - W always
*/
#define FCCU_CTRLK_ADDR32                  ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x0004UL))
/*
*  FCCU Configuration Register - R always;W in CONFIG state only
*/
#define FCCU_CFG_ADDR32                    ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x0008UL))
/*
*  FCCU NCF Configuration Register - R always;W in CONFIG state only
*/
#define FCCU_NCF_CFG0_ADDR32               ((uint32)(FCCU_BASE_ADDR + (uint32)0x001CUL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NCF_CFG_ADDR32(add)           ((sBase_PointerSizeType)(FCCU_NCF_CFG0_ADDR32 + (((uint32)(add)) << 2UL)))
/*
*  FCCU NCFS Configuration Register - R always;W in CONFIG state only
*/
#define FCCU_NCFS_CFG0_ADDR32              ((uint32)(FCCU_BASE_ADDR + (uint32)0x004CUL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NCFS_CFG_ADDR32(add)          ((sBase_PointerSizeType)(FCCU_NCFS_CFG0_ADDR32 + (((uint32)(add)) << 2UL)))
/*
*  FCCU NCF Status Register - R/W always
*/
#define FCCU_NCF_S0_ADDR32                 ((uint32)(FCCU_BASE_ADDR + (uint32)0x0080UL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NCF_S_ADDR32(add)             ((sBase_PointerSizeType)(FCCU_NCF_S0_ADDR32 + (((uint32)(add)) << 2UL)))
/*
*  FCCU NCF Key Register - W always
*/
#define FCCU_NCFK_ADDR32                   ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x0090UL))
/*
*  FCCU NCF Enable Register - R always;W in CONFIG state only
*/
#define FCCU_NCF_E0_ADDR32                 ((uint32)(FCCU_BASE_ADDR + (uint32)0x0094UL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NCF_E_ADDR32(add)             ((sBase_PointerSizeType)(FCCU_NCF_E0_ADDR32 + (((uint32)(add)) << 2UL)))

/*
*  FCCU NCF Time-out Enable Register - R always;W in CONFIG state only
*/
#define FCCU_NCF_TOE0_ADDR32               ((uint32)(FCCU_BASE_ADDR + (uint32)0x00A4UL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NCF_TOE_ADDR32(add)           ((sBase_PointerSizeType)(FCCU_NCF_TOE0_ADDR32 + (((uint32)(add)) << 2UL)))

/*
*  FCCU NCF Time-out Register - R always;W in CONFIG state only
*/
#define FCCU_NCF_TO_ADDR32                 ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00B4UL))
/*
*  FCCU CFG Timeout Register - R always;W in CONFIG state only
*/
#define FCCU_CFG_TO_ADDR32                 ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00B8UL))
/*
*  FCCU IO Control Register
*/
#define FCCU_EINOUT_ADDR32                 ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00BCUL))
/*
*  FCCU Status Register - R always
*/
#define FCCU_STAT_ADDR32                   ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00C0UL))
/*
*  FCCU NCF Fake Register - W always
*/
#define FCCU_NCFF_ADDR32                   ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00DCUL))
/*
*  FCCU IRQ Status Register - R/W always
*/
#define FCCU_IRQ_STAT_ADDR32               ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00E0UL))
/*
*  FCCU IRQ Enable Register - R/W always
*/
#define FCCU_IRQ_EN_ADDR32                 ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00E4UL))
/*
*  FCCU Transient Lock Register - W always
*/
#define FCCU_TRANS_LOCK_ADDR32             ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00F0UL))
/*
*  FCCU Permanent Lock Register - W always
*/
#define FCCU_PERMNT_LOCK_ADDR32            ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00F4UL))
/*
*  FCCU Delta T Register - R always;W in CONFIG state only
*/
#define FCCU_DELTA_T_ADDR32                ((sBase_PointerSizeType)(FCCU_BASE_ADDR + (uint32)0x00F8UL))
/*
*  FCCU IRQ Alarm Enable registers
*/
#define FCCU_IRQ_ALARM_EN0_ADDR32          ((uint32)(FCCU_BASE_ADDR + (uint32)0x00FCUL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_IRQ_ALARM_EN_ADDR32(add)      ((sBase_PointerSizeType)(FCCU_IRQ_ALARM_EN0_ADDR32 + (((uint32)(add)) << 2UL)))

/*
*  FCCU NMI Enable Registers
*/
#define FCCU_NMI_EN0_ADDR32                ((uint32)(FCCU_BASE_ADDR + (uint32)0x010CUL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_NMI_EN_ADDR32(add)            ((sBase_PointerSizeType)(FCCU_NMI_EN0_ADDR32 + (((uint32)(add)) << 2UL)))

/*
*  FCCU EOUT Signaling Enable Registers
*/
#define FCCU_EOUT_SIG_EN0_ADDR32           ((uint32)(FCCU_BASE_ADDR + (uint32)0x011CUL))
/* @violates @ref Reg_eSys_Fccu_h_REF_0409 */
#define FCCU_EOUT_SIG_EN_ADDR32(add)       ((sBase_PointerSizeType)(FCCU_EOUT_SIG_EN0_ADDR32 + (((uint32)(add)) << 2UL)))

/* FCCU CTRL Register mask for executing Operation Run (CTRL : OPR) bitfield. Masks out operation and leaves only configured values */
#define FCCU_CTRL_CFG_VALUES_MASK          ((uint32)(0xFFFFFFE0UL))

/* FCCU operation status description (CTRL : OPS) */
#define FCCU_OPS_IN_PROGRESS_U32           ((uint32)(0x00000040UL))
#define FCCU_OPS_SUCCESSFUL_U32            ((uint32)(0x000000C0UL))
#define FCCU_OPS_MASK_U32                  ((uint32)(0x000000C0UL))

/* FCCU status field description (STAT : STATUS) */
#define FCCU_STATUS_MASK_U32               ((uint32)(0x00000007UL))
#define FCCU_NORMAL_STATE_U32              ((uint32)(0x00000000UL))
#define FCCU_CONFIG_STATE_U32              ((uint32)(0x00000001UL))
#define FCCU_FAULT_STATE_U32               ((uint32)(0x00000003UL))

/* FCCU Configuration Timeout IRQ Status and Enable masks (IRQ_STAT, IRQ_EN)*/
#define FCCU_TO_IRQ_MASK_U32               ((uint32)(0x00000001UL))
#define FCCU_TO_IRQ_ENABLE_MASK_U32        ((uint32)(0x00000001UL))

/* FCCU Alarm IRQ status mask (IRQ_STAT : ALRM_STAT) */
#define FCCU_ALARM_IRQ_MASK_U32            ((uint32)(0x00000002UL))

/* FCCU NMI IRQ status mask (IRQ_STAT : NMI_STAT) */
#define FCCU_NMI_IRQ_MASK_U32              ((uint32)(0x00000004UL))

/* FCCU_DELTA_T reserved bits register mask */
#define FCCU_DELTA_T_RESERVED_MASK_U32     ((uint32)(0x00003FFFUL))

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

#endif /* REG_ESYS_FCCU_H */

/** @} */
