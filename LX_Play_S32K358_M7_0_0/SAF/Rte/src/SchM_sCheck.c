/**
*   @file    SchM_sCheck.c
*   @version 1.0.6
*
*   @brief   S32_SPD Rte - module implementation
*   @details This module implements stubs for the S32_SPD Rte
*            This file contains sample code only. It is not part of the production code deliverables.
*
*   @addtogroup RTE_MODULE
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
*   Copyright 2016-2019, 2024-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by
*   NXP and may only be used strictly in accordance with the applicable license terms.
*   By expressly accepting such terms or by downloading, installing, activating and/or
*   otherwise using the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"
#include "SchM_sCheck.h"
#include "SafetyBase.h"
#ifdef S32_SAF_TESTING_ENVIRONMENT
#include "EUnit.h" /* EUnit Test Suite */
#endif
#include "Mcal.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
static volatile uint32 reentry_guard_00 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_01 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_02 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_03 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_04 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_05 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_06 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_07 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_08 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_09 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_10 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_11 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_12 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_13 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_14 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_15 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_16 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_17 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_18 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_19 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_20 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_21 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_22 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_23 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_24 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_25 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_26 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_27 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_28 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_29 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_30 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_31 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_32 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_33 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_34 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_35 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_36 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_37 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_38 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_39 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_40 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_41 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_42 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_43 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_44 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_45 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_46 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_47 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_48 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_49 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_50 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_51 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_52 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_53 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_54 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_55 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_56 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_57 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_58 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_59 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_60 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_61 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_62 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_63 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_64 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_65 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_66 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_67 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_68 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_69 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_70 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_71 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_72 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_73 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_74 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_75 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_76 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_77 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_78 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_79 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_80 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_81 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_82 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_83 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_84 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_85 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_86 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_87 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_88 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_89 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_90 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_91 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_92 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_93 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_94 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_95 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_96 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_97 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_98 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_99 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_100 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_101 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_102 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_103 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_104 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_105 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_106 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_107 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_108 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_109 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_110 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_111 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_112 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_113 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_114 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_115 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_116 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_117 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_118 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_119 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_120 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_121 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_122 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_123 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_124 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_125 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_126 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_127 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_128 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_129 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_130 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_131 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_132 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_133 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_134 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_135 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_136 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_137 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_138 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_139 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_140 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_141 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_142 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_143 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_144 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_145 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_146 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_147 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_148 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_149 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_150 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_151 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_152 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_153 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_154 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_155 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_156 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_157 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_158 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_159 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_160 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_161 = 0; /**< @brief guard for the msr variable against overwrite*/
static volatile uint32 reentry_guard_162 = 0; /**< @brief guard for the msr variable against overwrite*/

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_00(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_01(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_02(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_03(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_04(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_05(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_06(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_07(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_08(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_09(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_10(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_11(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_12(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_13(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_14(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_15(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_16(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_17(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_18(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_19(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_20(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_21(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_22(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_23(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_24(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_25(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_26(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_27(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_28(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_29(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_30(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_31(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_32(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_33(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_34(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_35(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_36(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_37(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_38(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_39(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_40(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_41(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_42(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_43(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_44(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_45(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_46(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_47(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_48(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_49(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_50(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_51(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_52(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_53(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_54(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_55(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_56(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_57(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_58(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_59(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_60(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_61(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_62(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_63(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_64(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_65(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_66(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_67(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_68(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_69(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_70(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_71(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_72(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_73(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_74(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_75(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_76(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_77(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_78(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_79(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_80(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_81(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_82(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_83(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_84(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_85(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_86(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_87(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_88(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_89(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_90(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_91(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_92(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_93(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_94(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_95(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_96(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_97(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_98(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_99(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_100(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_101(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_102(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_103(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_104(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_105(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_106(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_107(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_108(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_109(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_110(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_111(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_112(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_113(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_114(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_115(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_116(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_117(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_118(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_119(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_120(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_121(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_122(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_123(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_124(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_125(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_126(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_127(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_128(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_129(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_130(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_131(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_132(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_133(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_134(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_135(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_136(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_137(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_138(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_139(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_140(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_141(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_142(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_143(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_144(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_145(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_146(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_147(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_148(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_149(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_150(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_151(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_152(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_153(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_154(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_155(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_156(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_157(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_158(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_159(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_160(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_161(void);
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_162(void);

void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_00(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_01(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_02(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_03(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_04(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_05(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_06(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_07(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_08(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_09(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_10(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_11(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_12(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_13(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_14(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_15(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_16(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_17(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_18(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_19(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_20(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_21(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_22(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_23(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_24(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_25(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_26(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_27(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_28(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_29(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_30(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_31(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_32(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_33(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_34(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_35(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_36(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_37(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_38(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_39(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_40(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_41(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_42(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_43(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_44(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_45(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_46(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_47(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_48(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_49(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_50(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_51(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_52(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_53(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_54(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_55(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_56(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_57(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_58(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_59(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_60(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_61(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_62(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_63(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_64(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_65(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_66(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_67(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_68(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_69(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_70(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_71(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_72(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_73(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_74(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_75(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_76(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_77(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_78(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_79(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_80(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_81(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_82(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_83(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_84(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_85(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_86(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_87(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_88(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_89(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_90(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_91(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_92(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_93(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_94(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_95(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_96(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_97(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_98(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_99(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_100(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_101(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_102(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_103(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_104(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_105(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_106(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_107(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_108(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_109(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_110(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_111(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_112(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_113(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_114(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_115(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_116(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_117(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_118(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_119(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_120(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_121(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_122(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_123(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_124(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_125(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_126(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_127(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_128(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_129(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_130(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_131(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_132(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_133(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_134(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_135(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_136(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_137(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_138(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_139(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_140(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_141(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_142(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_143(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_144(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_145(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_146(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_147(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_148(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_149(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_150(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_151(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_152(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_153(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_154(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_155(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_156(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_157(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_158(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_159(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_160(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_161(void);
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_162(void);

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"


/*================================================================================================*/
/**
* @brief   This function is called to allow SCHECK to enter the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        Operation status:
*                E_OK        Critical region was entered
*                E_NOT_OK    Failed to enter critical region
*
* @pre  None
* @post None
*
*/
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_01(void)
{
    reentry_guard_01++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_02(void)
{
    reentry_guard_02++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_03(void)
{
    reentry_guard_03++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_04(void)
{
    reentry_guard_04++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_05(void)
{
    reentry_guard_05++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_06(void)
{
    reentry_guard_06++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_07(void)
{
    reentry_guard_07++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_08(void)
{
    reentry_guard_08++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_09(void)
{
    reentry_guard_09++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_10(void)
{
    reentry_guard_10++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_11(void)
{
    reentry_guard_11++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_12(void)
{
    reentry_guard_12++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_13(void)
{
    reentry_guard_13++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_14(void)
{
    reentry_guard_14++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_15(void)
{
    reentry_guard_15++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_16(void)
{
    reentry_guard_16++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_17(void)
{
    reentry_guard_17++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_18(void)
{
    reentry_guard_18++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_19(void)
{
    reentry_guard_19++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_20(void)
{
    reentry_guard_20++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_21(void)
{
    reentry_guard_21++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_22(void)
{
    reentry_guard_22++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_23(void)
{
    reentry_guard_23++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_24(void)
{
    reentry_guard_24++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_25(void)
{
    reentry_guard_25++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_26(void)
{
    reentry_guard_26++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_27(void)
{
    reentry_guard_27++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_28(void)
{
    reentry_guard_28++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_29(void)
{
    reentry_guard_29++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_30(void)
{
    reentry_guard_30++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_31(void)
{
    reentry_guard_31++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_32(void)
{
    reentry_guard_32++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_33(void)
{
    reentry_guard_33++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_34(void)
{
    reentry_guard_34++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_35(void)
{
    reentry_guard_35++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_36(void)
{
    reentry_guard_36++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_37(void)
{
    reentry_guard_37++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_38(void)
{
    reentry_guard_38++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_39(void)
{
    reentry_guard_39++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_40(void)
{
    reentry_guard_40++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_41(void)
{
    reentry_guard_41++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_42(void)
{
    reentry_guard_42++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_43(void)
{
    reentry_guard_43++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_44(void)
{
    reentry_guard_44++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_45(void)
{
    reentry_guard_45++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_46(void)
{
    reentry_guard_46++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_47(void)
{
    reentry_guard_47++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_48(void)
{
    reentry_guard_48++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_49(void)
{
    reentry_guard_49++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_50(void)
{
    reentry_guard_50++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_51(void)
{
    reentry_guard_51++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_52(void)
{
    reentry_guard_52++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_53(void)
{
    reentry_guard_53++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_54(void)
{
    reentry_guard_54++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_55(void)
{
    reentry_guard_55++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_56(void)
{
    reentry_guard_56++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_57(void)
{
    reentry_guard_57++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_58(void)
{
    reentry_guard_58++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_59(void)
{
    reentry_guard_59++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_60(void)
{
    reentry_guard_60++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_61(void)
{
    reentry_guard_61++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_62(void)
{
    reentry_guard_62++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_63(void)
{
    reentry_guard_63++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_64(void)
{
    reentry_guard_64++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_65(void)
{
    reentry_guard_65++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_66(void)
{
    reentry_guard_66++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_67(void)
{
    reentry_guard_67++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_68(void)
{
    reentry_guard_68++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_69(void)
{
    reentry_guard_69++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_70(void)
{
    reentry_guard_70++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_71(void)
{
    reentry_guard_71++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_72(void)
{
    reentry_guard_72++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_73(void)
{
    reentry_guard_73++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_74(void)
{
    reentry_guard_74++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_75(void)
{
    reentry_guard_75++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_76(void)
{
    reentry_guard_76++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_77(void)
{
    reentry_guard_77++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_78(void)
{
    reentry_guard_78++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_79(void)
{
    reentry_guard_79++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_80(void)
{
    reentry_guard_80++;
    OsIf_SuspendAllInterrupts();
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_81(void)
{
    reentry_guard_81++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_82(void)
{
    reentry_guard_82++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_83(void)
{
    reentry_guard_83++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_84(void)
{
    reentry_guard_84++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_85(void)
{
    reentry_guard_85++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_86(void)
{
    reentry_guard_86++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_87(void)
{
    reentry_guard_87++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_88(void)
{
    reentry_guard_88++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_89(void)
{
    reentry_guard_89++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_90(void)
{
    reentry_guard_90++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_91(void)
{
    reentry_guard_91++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_92(void)
{
    reentry_guard_92++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_93(void)
{
    reentry_guard_93++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_94(void)
{
    reentry_guard_94++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_95(void)
{
    reentry_guard_95++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_96(void)
{
    reentry_guard_96++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_97(void)
{
    reentry_guard_97++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_98(void)
{
    reentry_guard_98++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_99(void)
{
    reentry_guard_99++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_100(void)
{
    reentry_guard_100++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_101(void)
{
    reentry_guard_101++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_102(void)
{
    reentry_guard_102++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_103(void)
{
    reentry_guard_103++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_104(void)
{
    reentry_guard_104++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_105(void)
{
    reentry_guard_105++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_106(void)
{
    reentry_guard_106++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_107(void)
{
    reentry_guard_107++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_108(void)
{
    reentry_guard_108++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_109(void)
{
    reentry_guard_109++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_110(void)
{
    reentry_guard_110++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_111(void)
{
    reentry_guard_111++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_112(void)
{
    reentry_guard_112++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_113(void)
{
    reentry_guard_113++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_114(void)
{
    reentry_guard_114++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_115(void)
{
    reentry_guard_115++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_116(void)
{
    reentry_guard_116++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_117(void)
{
    reentry_guard_117++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_118(void)
{
    reentry_guard_118++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_119(void)
{
    reentry_guard_119++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_120(void)
{
    reentry_guard_120++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_121(void)
{
    reentry_guard_121++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_122(void)
{
    reentry_guard_122++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_123(void)
{
    reentry_guard_123++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_124(void)
{
    reentry_guard_124++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_125(void)
{
    reentry_guard_125++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_126(void)
{
    reentry_guard_126++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_127(void)
{
    reentry_guard_127++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_128(void)
{
    reentry_guard_128++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_129(void)
{
    reentry_guard_129++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_130(void)
{
    reentry_guard_130++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_131(void)
{
    reentry_guard_131++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_132(void)
{
    reentry_guard_132++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_133(void)
{
    reentry_guard_133++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_134(void)
{
    reentry_guard_134++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_135(void)
{
    reentry_guard_135++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_136(void)
{
    reentry_guard_136++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_137(void)
{
    reentry_guard_137++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_138(void)
{
    reentry_guard_138++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_139(void)
{
    reentry_guard_139++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_140(void)
{
    reentry_guard_140++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_141(void)
{
    reentry_guard_141++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_142(void)
{
    reentry_guard_142++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_143(void)
{
    reentry_guard_143++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_144(void)
{
    reentry_guard_144++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_145(void)
{
    reentry_guard_145++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_146(void)
{
    reentry_guard_146++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_147(void)
{
    reentry_guard_147++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_148(void)
{
    reentry_guard_148++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_149(void)
{
    reentry_guard_149++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_150(void)
{
    reentry_guard_150++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_151(void)
{
    reentry_guard_151++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_152(void)
{
    reentry_guard_152++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_153(void)
{
    reentry_guard_153++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_154(void)
{
    reentry_guard_154++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_155(void)
{
    reentry_guard_155++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_156(void)
{
    reentry_guard_156++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_157(void)
{
    reentry_guard_157++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_158(void)
{
    reentry_guard_158++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_159(void)
{
    reentry_guard_159++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_160(void)
{
    reentry_guard_160++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_161(void)
{
    reentry_guard_161++;
}
void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_162(void)
{
    reentry_guard_162++;
}


/*================================================================================================*/
/**
* @brief   This function is called to allow SCHECK to exit the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_01(void)
{
    reentry_guard_01--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_02(void)
{
    reentry_guard_02--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_03(void)
{
    reentry_guard_03--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_04(void)
{
    reentry_guard_04--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_05(void)
{
    reentry_guard_05--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_06(void)
{
    reentry_guard_06--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_07(void)
{
    reentry_guard_07--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_08(void)
{
    reentry_guard_08--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_09(void)
{
    reentry_guard_09--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_10(void)
{
    reentry_guard_10--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_11(void)
{
    reentry_guard_11--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_12(void)
{
    reentry_guard_12--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_13(void)
{
    reentry_guard_13--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_14(void)
{
    reentry_guard_14--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_15(void)
{
    reentry_guard_15--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_16(void)
{
    reentry_guard_16--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_17(void)
{
    reentry_guard_17--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_18(void)
{
    reentry_guard_18--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_19(void)
{
    reentry_guard_19--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_20(void)
{
    reentry_guard_20--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_21(void)
{
    reentry_guard_21--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_22(void)
{
    reentry_guard_22--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_23(void)
{
    reentry_guard_23--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_24(void)
{
    reentry_guard_24--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_25(void)
{
    reentry_guard_25--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_26(void)
{
    reentry_guard_26--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_27(void)
{
    reentry_guard_27--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_28(void)
{
    reentry_guard_28--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_29(void)
{
    reentry_guard_29--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_30(void)
{
    reentry_guard_30--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_31(void)
{
    reentry_guard_31--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_32(void)
{
    reentry_guard_32--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_33(void)
{
    reentry_guard_33--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_34(void)
{
    reentry_guard_34--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_35(void)
{
    reentry_guard_35--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_36(void)
{
    reentry_guard_36--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_37(void)
{
    reentry_guard_37--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_38(void)
{
    reentry_guard_38--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_39(void)
{
    reentry_guard_39--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_40(void)
{
    reentry_guard_40--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_41(void)
{
    reentry_guard_41--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_42(void)
{
    reentry_guard_42--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_43(void)
{
    reentry_guard_43--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_44(void)
{
    reentry_guard_44--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_45(void)
{
    reentry_guard_45--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_46(void)
{
    reentry_guard_46--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_47(void)
{
    reentry_guard_47--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_48(void)
{
    reentry_guard_48--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_49(void)
{
    reentry_guard_49--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_50(void)
{
    reentry_guard_50--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_51(void)
{
    reentry_guard_51--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_52(void)
{
    reentry_guard_52--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_53(void)
{
    reentry_guard_53--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_54(void)
{
    reentry_guard_54--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_55(void)
{
    reentry_guard_55--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_56(void)
{
    reentry_guard_56--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_57(void)
{
    reentry_guard_57--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_58(void)
{
    reentry_guard_58--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_59(void)
{
    reentry_guard_59--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_60(void)
{
    reentry_guard_60--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_61(void)
{
    reentry_guard_61--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_62(void)
{
    reentry_guard_62--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_63(void)
{
    reentry_guard_63--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_64(void)
{
    reentry_guard_64--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_65(void)
{
    reentry_guard_65--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_66(void)
{
    reentry_guard_66--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_67(void)
{
    reentry_guard_67--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_68(void)
{
    reentry_guard_68--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_69(void)
{
    reentry_guard_69--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_70(void)
{
    reentry_guard_70--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_71(void)
{
    reentry_guard_71--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_72(void)
{
    reentry_guard_72--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_73(void)
{
    reentry_guard_73--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_74(void)
{
    reentry_guard_74--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_75(void)
{
    reentry_guard_75--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_76(void)
{
    reentry_guard_76--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_77(void)
{
    reentry_guard_77--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_78(void)
{
    reentry_guard_78--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_79(void)
{
    reentry_guard_79--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_80(void)
{
    reentry_guard_80--;
    OsIf_ResumeAllInterrupts();
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_81(void)
{
    reentry_guard_81--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_82(void)
{
    reentry_guard_82--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_83(void)
{
    reentry_guard_83--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_84(void)
{
    reentry_guard_84--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_85(void)
{
    reentry_guard_85--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_86(void)
{
    reentry_guard_86--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_87(void)
{
    reentry_guard_87--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_88(void)
{
    reentry_guard_88--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_89(void)
{
    reentry_guard_89--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_90(void)
{
    reentry_guard_90--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_91(void)
{
    reentry_guard_91--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_92(void)
{
    reentry_guard_92--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_93(void)
{
    reentry_guard_93--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_94(void)
{
    reentry_guard_94--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_95(void)
{
    reentry_guard_95--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_96(void)
{
    reentry_guard_96--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_97(void)
{
    reentry_guard_97--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_98(void)
{
    reentry_guard_98--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_99(void)
{
    reentry_guard_99--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_100(void)
{
    reentry_guard_100--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_101(void)
{
    reentry_guard_101--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_102(void)
{
    reentry_guard_102--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_103(void)
{
    reentry_guard_103--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_104(void)
{
    reentry_guard_104--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_105(void)
{
    reentry_guard_105--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_106(void)
{
    reentry_guard_106--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_107(void)
{
    reentry_guard_107--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_108(void)
{
    reentry_guard_108--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_109(void)
{
    reentry_guard_109--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_110(void)
{
    reentry_guard_110--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_111(void)
{
    reentry_guard_111--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_112(void)
{
    reentry_guard_112--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_113(void)
{
    reentry_guard_113--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_114(void)
{
    reentry_guard_114--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_115(void)
{
    reentry_guard_115--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_116(void)
{
    reentry_guard_116--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_117(void)
{
    reentry_guard_117--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_118(void)
{
    reentry_guard_118--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_119(void)
{
    reentry_guard_119--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_120(void)
{
    reentry_guard_120--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_121(void)
{
    reentry_guard_121--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_122(void)
{
    reentry_guard_122--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_123(void)
{
    reentry_guard_123--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_124(void)
{
    reentry_guard_124--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_125(void)
{
    reentry_guard_125--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_126(void)
{
    reentry_guard_126--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_127(void)
{
    reentry_guard_127--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_128(void)
{
    reentry_guard_128--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_129(void)
{
    reentry_guard_129--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_130(void)
{
    reentry_guard_130--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_131(void)
{
    reentry_guard_131--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_132(void)
{
    reentry_guard_132--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_133(void)
{
    reentry_guard_133--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_134(void)
{
    reentry_guard_134--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_135(void)
{
    reentry_guard_135--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_136(void)
{
    reentry_guard_136--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_137(void)
{
    reentry_guard_137--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_138(void)
{
    reentry_guard_138--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_139(void)
{
    reentry_guard_139--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_140(void)
{
    reentry_guard_140--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_141(void)
{
    reentry_guard_141--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_142(void)
{
    reentry_guard_142--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_143(void)
{
    reentry_guard_143--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_144(void)
{
    reentry_guard_144--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_145(void)
{
    reentry_guard_145--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_146(void)
{
    reentry_guard_146--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_147(void)
{
    reentry_guard_147--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_148(void)
{
    reentry_guard_148--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_149(void)
{
    reentry_guard_149--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_150(void)
{
    reentry_guard_150--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_151(void)
{
    reentry_guard_151--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_152(void)
{
    reentry_guard_152--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_153(void)
{
    reentry_guard_153--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_154(void)
{
    reentry_guard_154--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_155(void)
{
    reentry_guard_155--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_156(void)
{
    reentry_guard_156--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_157(void)
{
    reentry_guard_157--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_158(void)
{
    reentry_guard_158--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_159(void)
{
    reentry_guard_159--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_160(void)
{
    reentry_guard_160--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_161(void)
{
    reentry_guard_161--;
}
void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_162(void)
{
    reentry_guard_162--;
}

#ifdef S32_SAF_TESTING_ENVIRONMENT
/**
@brief   This function checks that all entered exclusive areas were also exited.
@details This function checks that all entered exclusive areas were also exited. The check
         is done by verifying that all reentry_guard_* static variables are back to the
         zero value.

@param[in]     void       No input parameters
@return        void       This function does not return a value. Test asserts are used instead.

@pre  None
@post None

@remarks Covers
@remarks Implements
*/
void SchM_Check_sCheck(void)
{
    EU_ASSERT(0UL == reentry_guard_00);
    EU_ASSERT(0UL == reentry_guard_01);
    EU_ASSERT(0UL == reentry_guard_02);
    EU_ASSERT(0UL == reentry_guard_03);
    EU_ASSERT(0UL == reentry_guard_04);
    EU_ASSERT(0UL == reentry_guard_05);
    EU_ASSERT(0UL == reentry_guard_06);
    EU_ASSERT(0UL == reentry_guard_07);
    EU_ASSERT(0UL == reentry_guard_08);
    EU_ASSERT(0UL == reentry_guard_09);
    EU_ASSERT(0UL == reentry_guard_10);
    EU_ASSERT(0UL == reentry_guard_11);
    EU_ASSERT(0UL == reentry_guard_12);
    EU_ASSERT(0UL == reentry_guard_13);
    EU_ASSERT(0UL == reentry_guard_14);
    EU_ASSERT(0UL == reentry_guard_15);
    EU_ASSERT(0UL == reentry_guard_16);
    EU_ASSERT(0UL == reentry_guard_17);
    EU_ASSERT(0UL == reentry_guard_18);
    EU_ASSERT(0UL == reentry_guard_19);
    EU_ASSERT(0UL == reentry_guard_20);
    EU_ASSERT(0UL == reentry_guard_21);
    EU_ASSERT(0UL == reentry_guard_22);
    EU_ASSERT(0UL == reentry_guard_23);
    EU_ASSERT(0UL == reentry_guard_24);
    EU_ASSERT(0UL == reentry_guard_25);
    EU_ASSERT(0UL == reentry_guard_26);
    EU_ASSERT(0UL == reentry_guard_27);
    EU_ASSERT(0UL == reentry_guard_28);
    EU_ASSERT(0UL == reentry_guard_29);
    EU_ASSERT(0UL == reentry_guard_30);
    EU_ASSERT(0UL == reentry_guard_31);
    EU_ASSERT(0UL == reentry_guard_32);
    EU_ASSERT(0UL == reentry_guard_33);
    EU_ASSERT(0UL == reentry_guard_34);
    EU_ASSERT(0UL == reentry_guard_35);
    EU_ASSERT(0UL == reentry_guard_36);
    EU_ASSERT(0UL == reentry_guard_37);
    EU_ASSERT(0UL == reentry_guard_38);
    EU_ASSERT(0UL == reentry_guard_39);
    EU_ASSERT(0UL == reentry_guard_40);
    EU_ASSERT(0UL == reentry_guard_41);
    EU_ASSERT(0UL == reentry_guard_42);
    EU_ASSERT(0UL == reentry_guard_43);
    EU_ASSERT(0UL == reentry_guard_44);
    EU_ASSERT(0UL == reentry_guard_45);
    EU_ASSERT(0UL == reentry_guard_46);
    EU_ASSERT(0UL == reentry_guard_47);
    EU_ASSERT(0UL == reentry_guard_48);
    EU_ASSERT(0UL == reentry_guard_49);
    EU_ASSERT(0UL == reentry_guard_50);
    EU_ASSERT(0UL == reentry_guard_51);
    EU_ASSERT(0UL == reentry_guard_52);
    EU_ASSERT(0UL == reentry_guard_53);
    EU_ASSERT(0UL == reentry_guard_54);
    EU_ASSERT(0UL == reentry_guard_55);
    EU_ASSERT(0UL == reentry_guard_56);
    EU_ASSERT(0UL == reentry_guard_57);
    EU_ASSERT(0UL == reentry_guard_58);
    EU_ASSERT(0UL == reentry_guard_59);
    EU_ASSERT(0UL == reentry_guard_60);
    EU_ASSERT(0UL == reentry_guard_61);
    EU_ASSERT(0UL == reentry_guard_62);
    EU_ASSERT(0UL == reentry_guard_63);
    EU_ASSERT(0UL == reentry_guard_64);
    EU_ASSERT(0UL == reentry_guard_65);
    EU_ASSERT(0UL == reentry_guard_66);
    EU_ASSERT(0UL == reentry_guard_67);
    EU_ASSERT(0UL == reentry_guard_68);
    EU_ASSERT(0UL == reentry_guard_69);
    EU_ASSERT(0UL == reentry_guard_70);
    EU_ASSERT(0UL == reentry_guard_71);
    EU_ASSERT(0UL == reentry_guard_72);
    EU_ASSERT(0UL == reentry_guard_73);
    EU_ASSERT(0UL == reentry_guard_74);
    EU_ASSERT(0UL == reentry_guard_75);
    EU_ASSERT(0UL == reentry_guard_76);
    EU_ASSERT(0UL == reentry_guard_77);
    EU_ASSERT(0UL == reentry_guard_78);
    EU_ASSERT(0UL == reentry_guard_79);
    EU_ASSERT(0UL == reentry_guard_80);
    EU_ASSERT(0UL == reentry_guard_81);
    EU_ASSERT(0UL == reentry_guard_82);
    EU_ASSERT(0UL == reentry_guard_83);
    EU_ASSERT(0UL == reentry_guard_84);
    EU_ASSERT(0UL == reentry_guard_85);
    EU_ASSERT(0UL == reentry_guard_86);
    EU_ASSERT(0UL == reentry_guard_87);
    EU_ASSERT(0UL == reentry_guard_88);
    EU_ASSERT(0UL == reentry_guard_89);
    EU_ASSERT(0UL == reentry_guard_90);
    EU_ASSERT(0UL == reentry_guard_91);
    EU_ASSERT(0UL == reentry_guard_92);
    EU_ASSERT(0UL == reentry_guard_93);
    EU_ASSERT(0UL == reentry_guard_94);
    EU_ASSERT(0UL == reentry_guard_95);
    EU_ASSERT(0UL == reentry_guard_96);
    EU_ASSERT(0UL == reentry_guard_97);
    EU_ASSERT(0UL == reentry_guard_98);
    EU_ASSERT(0UL == reentry_guard_99);
    EU_ASSERT(0UL == reentry_guard_100);
    EU_ASSERT(0UL == reentry_guard_101);
    EU_ASSERT(0UL == reentry_guard_102);
    EU_ASSERT(0UL == reentry_guard_103);
    EU_ASSERT(0UL == reentry_guard_104);
    EU_ASSERT(0UL == reentry_guard_105);
    EU_ASSERT(0UL == reentry_guard_106);
    EU_ASSERT(0UL == reentry_guard_107);
    EU_ASSERT(0UL == reentry_guard_108);
    EU_ASSERT(0UL == reentry_guard_109);
    EU_ASSERT(0UL == reentry_guard_110);
    EU_ASSERT(0UL == reentry_guard_111);
    EU_ASSERT(0UL == reentry_guard_112);
    EU_ASSERT(0UL == reentry_guard_113);
    EU_ASSERT(0UL == reentry_guard_114);
    EU_ASSERT(0UL == reentry_guard_115);
    EU_ASSERT(0UL == reentry_guard_116);
    EU_ASSERT(0UL == reentry_guard_117);
    EU_ASSERT(0UL == reentry_guard_118);
    EU_ASSERT(0UL == reentry_guard_119);
    EU_ASSERT(0UL == reentry_guard_120);
    EU_ASSERT(0UL == reentry_guard_121);
    EU_ASSERT(0UL == reentry_guard_122);
    EU_ASSERT(0UL == reentry_guard_123);
    EU_ASSERT(0UL == reentry_guard_124);
    EU_ASSERT(0UL == reentry_guard_125);
    EU_ASSERT(0UL == reentry_guard_126);
    EU_ASSERT(0UL == reentry_guard_127);
    EU_ASSERT(0UL == reentry_guard_128);
    EU_ASSERT(0UL == reentry_guard_129);
    EU_ASSERT(0UL == reentry_guard_130);
    EU_ASSERT(0UL == reentry_guard_131);
    EU_ASSERT(0UL == reentry_guard_132);
    EU_ASSERT(0UL == reentry_guard_133);
    EU_ASSERT(0UL == reentry_guard_134);
    EU_ASSERT(0UL == reentry_guard_135);
    EU_ASSERT(0UL == reentry_guard_136);
    EU_ASSERT(0UL == reentry_guard_137);
    EU_ASSERT(0UL == reentry_guard_138);
    EU_ASSERT(0UL == reentry_guard_139);
    EU_ASSERT(0UL == reentry_guard_140);
    EU_ASSERT(0UL == reentry_guard_141);
    EU_ASSERT(0UL == reentry_guard_142);
    EU_ASSERT(0UL == reentry_guard_143);
    EU_ASSERT(0UL == reentry_guard_144);
    EU_ASSERT(0UL == reentry_guard_145);
    EU_ASSERT(0UL == reentry_guard_146);
    EU_ASSERT(0UL == reentry_guard_147);
    EU_ASSERT(0UL == reentry_guard_148);
    EU_ASSERT(0UL == reentry_guard_149);
    EU_ASSERT(0UL == reentry_guard_150);
    EU_ASSERT(0UL == reentry_guard_151);
    EU_ASSERT(0UL == reentry_guard_152);
    EU_ASSERT(0UL == reentry_guard_153);
    EU_ASSERT(0UL == reentry_guard_154);
    EU_ASSERT(0UL == reentry_guard_155);
    EU_ASSERT(0UL == reentry_guard_156);
    EU_ASSERT(0UL == reentry_guard_157);
    EU_ASSERT(0UL == reentry_guard_158);
    EU_ASSERT(0UL == reentry_guard_159);
    EU_ASSERT(0UL == reentry_guard_160);
    EU_ASSERT(0UL == reentry_guard_161);
    EU_ASSERT(0UL == reentry_guard_162);
    reentry_guard_00 = 0UL; /*reset reentry_guard_00 for the next test in the suite*/
    reentry_guard_01 = 0UL; /*reset reentry_guard_01 for the next test in the suite*/
    reentry_guard_02 = 0UL; /*reset reentry_guard_02 for the next test in the suite*/
    reentry_guard_03 = 0UL; /*reset reentry_guard_03 for the next test in the suite*/
    reentry_guard_04 = 0UL; /*reset reentry_guard_04 for the next test in the suite*/
    reentry_guard_05 = 0UL; /*reset reentry_guard_05 for the next test in the suite*/
    reentry_guard_06 = 0UL; /*reset reentry_guard_06 for the next test in the suite*/
    reentry_guard_07 = 0UL; /*reset reentry_guard_07 for the next test in the suite*/
    reentry_guard_08 = 0UL; /*reset reentry_guard_08 for the next test in the suite*/
    reentry_guard_09 = 0UL; /*reset reentry_guard_09 for the next test in the suite*/
    reentry_guard_10 = 0UL; /*reset reentry_guard_10 for the next test in the suite*/
    reentry_guard_11 = 0UL; /*reset reentry_guard_11 for the next test in the suite*/
    reentry_guard_12 = 0UL; /*reset reentry_guard_12 for the next test in the suite*/
    reentry_guard_13 = 0UL; /*reset reentry_guard_13 for the next test in the suite*/
    reentry_guard_14 = 0UL; /*reset reentry_guard_14 for the next test in the suite*/
    reentry_guard_15 = 0UL; /*reset reentry_guard_15 for the next test in the suite*/
    reentry_guard_16 = 0UL; /*reset reentry_guard_16 for the next test in the suite*/
    reentry_guard_17 = 0UL; /*reset reentry_guard_17 for the next test in the suite*/
    reentry_guard_18 = 0UL; /*reset reentry_guard_18 for the next test in the suite*/
    reentry_guard_19 = 0UL; /*reset reentry_guard_19 for the next test in the suite*/
    reentry_guard_20 = 0UL; /*reset reentry_guard_20 for the next test in the suite*/
    reentry_guard_21 = 0UL; /*reset reentry_guard_21 for the next test in the suite*/
    reentry_guard_22 = 0UL; /*reset reentry_guard_22 for the next test in the suite*/
    reentry_guard_23 = 0UL; /*reset reentry_guard_23 for the next test in the suite*/
    reentry_guard_24 = 0UL; /*reset reentry_guard_24 for the next test in the suite*/
    reentry_guard_25 = 0UL; /*reset reentry_guard_25 for the next test in the suite*/
    reentry_guard_26 = 0UL; /*reset reentry_guard_26 for the next test in the suite*/
    reentry_guard_27 = 0UL; /*reset reentry_guard_27 for the next test in the suite*/
    reentry_guard_28 = 0UL; /*reset reentry_guard_28 for the next test in the suite*/
    reentry_guard_29 = 0UL; /*reset reentry_guard_29 for the next test in the suite*/
    reentry_guard_30 = 0UL; /*reset reentry_guard_30 for the next test in the suite*/
    reentry_guard_31 = 0UL; /*reset reentry_guard_31 for the next test in the suite*/
    reentry_guard_32 = 0UL; /*reset reentry_guard_32 for the next test in the suite*/
    reentry_guard_33 = 0UL; /*reset reentry_guard_33 for the next test in the suite*/
    reentry_guard_34 = 0UL; /*reset reentry_guard_34 for the next test in the suite*/
    reentry_guard_35 = 0UL; /*reset reentry_guard_35 for the next test in the suite*/
    reentry_guard_36 = 0UL; /*reset reentry_guard_36 for the next test in the suite*/
    reentry_guard_37 = 0UL; /*reset reentry_guard_37 for the next test in the suite*/
    reentry_guard_38 = 0UL; /*reset reentry_guard_38 for the next test in the suite*/
    reentry_guard_39 = 0UL; /*reset reentry_guard_39 for the next test in the suite*/
    reentry_guard_40 = 0UL; /*reset reentry_guard_40 for the next test in the suite*/
    reentry_guard_41 = 0UL; /*reset reentry_guard_41 for the next test in the suite*/
    reentry_guard_42 = 0UL; /*reset reentry_guard_42 for the next test in the suite*/
    reentry_guard_43 = 0UL; /*reset reentry_guard_43 for the next test in the suite*/
    reentry_guard_44 = 0UL; /*reset reentry_guard_44 for the next test in the suite*/
    reentry_guard_45 = 0UL; /*reset reentry_guard_45 for the next test in the suite*/
    reentry_guard_46 = 0UL; /*reset reentry_guard_46 for the next test in the suite*/
    reentry_guard_47 = 0UL; /*reset reentry_guard_47 for the next test in the suite*/
    reentry_guard_48 = 0UL; /*reset reentry_guard_48 for the next test in the suite*/
    reentry_guard_49 = 0UL; /*reset reentry_guard_49 for the next test in the suite*/
    reentry_guard_50 = 0UL; /*reset reentry_guard_50 for the next test in the suite*/
    reentry_guard_51 = 0UL; /*reset reentry_guard_51 for the next test in the suite*/
    reentry_guard_52 = 0UL; /*reset reentry_guard_52 for the next test in the suite*/
    reentry_guard_53 = 0UL; /*reset reentry_guard_53 for the next test in the suite*/
    reentry_guard_54 = 0UL; /*reset reentry_guard_54 for the next test in the suite*/
    reentry_guard_55 = 0UL; /*reset reentry_guard_55 for the next test in the suite*/
    reentry_guard_56 = 0UL; /*reset reentry_guard_56 for the next test in the suite*/
    reentry_guard_57 = 0UL; /*reset reentry_guard_57 for the next test in the suite*/
    reentry_guard_58 = 0UL; /*reset reentry_guard_58 for the next test in the suite*/
    reentry_guard_59 = 0UL; /*reset reentry_guard_59 for the next test in the suite*/
    reentry_guard_60 = 0UL; /*reset reentry_guard_60 for the next test in the suite*/
    reentry_guard_61 = 0UL; /*reset reentry_guard_61 for the next test in the suite*/
    reentry_guard_62 = 0UL; /*reset reentry_guard_62 for the next test in the suite*/
    reentry_guard_63 = 0UL; /*reset reentry_guard_63 for the next test in the suite*/
    reentry_guard_64 = 0UL; /*reset reentry_guard_64 for the next test in the suite*/
    reentry_guard_65 = 0UL; /*reset reentry_guard_65 for the next test in the suite*/
    reentry_guard_66 = 0UL; /*reset reentry_guard_66 for the next test in the suite*/
    reentry_guard_67 = 0UL; /*reset reentry_guard_67 for the next test in the suite*/
    reentry_guard_68 = 0UL; /*reset reentry_guard_68 for the next test in the suite*/
    reentry_guard_69 = 0UL; /*reset reentry_guard_69 for the next test in the suite*/
    reentry_guard_70 = 0UL; /*reset reentry_guard_70 for the next test in the suite*/
    reentry_guard_71 = 0UL; /*reset reentry_guard_71 for the next test in the suite*/
    reentry_guard_72 = 0UL; /*reset reentry_guard_72 for the next test in the suite*/
    reentry_guard_73 = 0UL; /*reset reentry_guard_73 for the next test in the suite*/
    reentry_guard_74 = 0UL; /*reset reentry_guard_74 for the next test in the suite*/
    reentry_guard_75 = 0UL; /*reset reentry_guard_75 for the next test in the suite*/
    reentry_guard_76 = 0UL; /*reset reentry_guard_76 for the next test in the suite*/
    reentry_guard_77 = 0UL; /*reset reentry_guard_77 for the next test in the suite*/
    reentry_guard_78 = 0UL; /*reset reentry_guard_78 for the next test in the suite*/
    reentry_guard_79 = 0UL; /*reset reentry_guard_79 for the next test in the suite*/
    reentry_guard_80 = 0UL; /*reset reentry_guard_80 for the next test in the suite*/
    reentry_guard_81 = 0UL; /*reset reentry_guard_81 for the next test in the suite*/
    reentry_guard_82 = 0UL; /*reset reentry_guard_82 for the next test in the suite*/
    reentry_guard_83 = 0UL; /*reset reentry_guard_83 for the next test in the suite*/
    reentry_guard_84 = 0UL; /*reset reentry_guard_84 for the next test in the suite*/
    reentry_guard_85 = 0UL; /*reset reentry_guard_85 for the next test in the suite*/
    reentry_guard_86 = 0UL; /*reset reentry_guard_86 for the next test in the suite*/
    reentry_guard_87 = 0UL; /*reset reentry_guard_87 for the next test in the suite*/
    reentry_guard_88 = 0UL; /*reset reentry_guard_88 for the next test in the suite*/
    reentry_guard_89 = 0UL; /*reset reentry_guard_89 for the next test in the suite*/
    reentry_guard_90 = 0UL; /*reset reentry_guard_90 for the next test in the suite*/
    reentry_guard_91 = 0UL; /*reset reentry_guard_91 for the next test in the suite*/
    reentry_guard_92 = 0UL; /*reset reentry_guard_92 for the next test in the suite*/
    reentry_guard_93 = 0UL; /*reset reentry_guard_93 for the next test in the suite*/
    reentry_guard_94 = 0UL; /*reset reentry_guard_94 for the next test in the suite*/
    reentry_guard_95 = 0UL; /*reset reentry_guard_95 for the next test in the suite*/
    reentry_guard_96 = 0UL; /*reset reentry_guard_96 for the next test in the suite*/
    reentry_guard_97 = 0UL; /*reset reentry_guard_97 for the next test in the suite*/
    reentry_guard_98 = 0UL; /*reset reentry_guard_98 for the next test in the suite*/
    reentry_guard_99 = 0UL; /*reset reentry_guard_99 for the next test in the suite*/
    reentry_guard_100 = 0UL; /*reset reentry_guard_100 for the next test in the suite*/
    reentry_guard_101 = 0UL; /*reset reentry_guard_101 for the next test in the suite*/
    reentry_guard_102 = 0UL; /*reset reentry_guard_102 for the next test in the suite*/
    reentry_guard_103 = 0UL; /*reset reentry_guard_103 for the next test in the suite*/
    reentry_guard_104 = 0UL; /*reset reentry_guard_104 for the next test in the suite*/
    reentry_guard_105 = 0UL; /*reset reentry_guard_105 for the next test in the suite*/
    reentry_guard_106 = 0UL; /*reset reentry_guard_106 for the next test in the suite*/
    reentry_guard_107 = 0UL; /*reset reentry_guard_107 for the next test in the suite*/
    reentry_guard_108 = 0UL; /*reset reentry_guard_108 for the next test in the suite*/
    reentry_guard_109 = 0UL; /*reset reentry_guard_109 for the next test in the suite*/
    reentry_guard_110 = 0UL; /*reset reentry_guard_110 for the next test in the suite*/
    reentry_guard_111 = 0UL; /*reset reentry_guard_111 for the next test in the suite*/
    reentry_guard_112 = 0UL; /*reset reentry_guard_112 for the next test in the suite*/
    reentry_guard_113 = 0UL; /*reset reentry_guard_113 for the next test in the suite*/
    reentry_guard_114 = 0UL; /*reset reentry_guard_114 for the next test in the suite*/
    reentry_guard_115 = 0UL; /*reset reentry_guard_115 for the next test in the suite*/
    reentry_guard_116 = 0UL; /*reset reentry_guard_116 for the next test in the suite*/
    reentry_guard_117 = 0UL; /*reset reentry_guard_117 for the next test in the suite*/
    reentry_guard_118 = 0UL; /*reset reentry_guard_118 for the next test in the suite*/
    reentry_guard_119 = 0UL; /*reset reentry_guard_119 for the next test in the suite*/
    reentry_guard_120 = 0UL; /*reset reentry_guard_120 for the next test in the suite*/
    reentry_guard_121 = 0UL; /*reset reentry_guard_121 for the next test in the suite*/
    reentry_guard_122 = 0UL; /*reset reentry_guard_122 for the next test in the suite*/
    reentry_guard_123 = 0UL; /*reset reentry_guard_123 for the next test in the suite*/
    reentry_guard_124 = 0UL; /*reset reentry_guard_124 for the next test in the suite*/
    reentry_guard_125 = 0UL; /*reset reentry_guard_125 for the next test in the suite*/
    reentry_guard_126 = 0UL; /*reset reentry_guard_126 for the next test in the suite*/
    reentry_guard_127 = 0UL; /*reset reentry_guard_127 for the next test in the suite*/
    reentry_guard_128 = 0UL; /*reset reentry_guard_128 for the next test in the suite*/
    reentry_guard_129 = 0UL; /*reset reentry_guard_129 for the next test in the suite*/
    reentry_guard_130 = 0UL; /*reset reentry_guard_130 for the next test in the suite*/
    reentry_guard_131 = 0UL; /*reset reentry_guard_131 for the next test in the suite*/
    reentry_guard_132 = 0UL; /*reset reentry_guard_132 for the next test in the suite*/
    reentry_guard_133 = 0UL; /*reset reentry_guard_133 for the next test in the suite*/
    reentry_guard_134 = 0UL; /*reset reentry_guard_134 for the next test in the suite*/
    reentry_guard_135 = 0UL; /*reset reentry_guard_135 for the next test in the suite*/
    reentry_guard_136 = 0UL; /*reset reentry_guard_136 for the next test in the suite*/
    reentry_guard_137 = 0UL; /*reset reentry_guard_137 for the next test in the suite*/
    reentry_guard_138 = 0UL; /*reset reentry_guard_138 for the next test in the suite*/
    reentry_guard_139 = 0UL; /*reset reentry_guard_139 for the next test in the suite*/
    reentry_guard_140 = 0UL; /*reset reentry_guard_140 for the next test in the suite*/
    reentry_guard_141 = 0UL; /*reset reentry_guard_141 for the next test in the suite*/
    reentry_guard_142 = 0UL; /*reset reentry_guard_142 for the next test in the suite*/
    reentry_guard_143 = 0UL; /*reset reentry_guard_143 for the next test in the suite*/
    reentry_guard_144 = 0UL; /*reset reentry_guard_144 for the next test in the suite*/
    reentry_guard_145 = 0UL; /*reset reentry_guard_145 for the next test in the suite*/
    reentry_guard_146 = 0UL; /*reset reentry_guard_146 for the next test in the suite*/
    reentry_guard_147 = 0UL; /*reset reentry_guard_147 for the next test in the suite*/
    reentry_guard_148 = 0UL; /*reset reentry_guard_148 for the next test in the suite*/
    reentry_guard_149 = 0UL; /*reset reentry_guard_149 for the next test in the suite*/
    reentry_guard_150 = 0UL; /*reset reentry_guard_150 for the next test in the suite*/
    reentry_guard_151 = 0UL; /*reset reentry_guard_151 for the next test in the suite*/
    reentry_guard_152 = 0UL; /*reset reentry_guard_152 for the next test in the suite*/
    reentry_guard_153 = 0UL; /*reset reentry_guard_153 for the next test in the suite*/
    reentry_guard_154 = 0UL; /*reset reentry_guard_154 for the next test in the suite*/
    reentry_guard_155 = 0UL; /*reset reentry_guard_155 for the next test in the suite*/
    reentry_guard_156 = 0UL; /*reset reentry_guard_156 for the next test in the suite*/
    reentry_guard_157 = 0UL; /*reset reentry_guard_157 for the next test in the suite*/
    reentry_guard_158 = 0UL; /*reset reentry_guard_158 for the next test in the suite*/
    reentry_guard_159 = 0UL; /*reset reentry_guard_159 for the next test in the suite*/
    reentry_guard_160 = 0UL; /*reset reentry_guard_160 for the next test in the suite*/
    reentry_guard_161 = 0UL; /*reset reentry_guard_161 for the next test in the suite*/
    reentry_guard_162 = 0UL; /*reset reentry_guard_162 for the next test in the suite*/
}
#endif /*S32_SAF_TESTING_ENVIRONMENT*/

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
