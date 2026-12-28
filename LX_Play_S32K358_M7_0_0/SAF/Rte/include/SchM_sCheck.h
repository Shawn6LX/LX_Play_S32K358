/**
*   @file    SchM_sCheck.h
*   @version 1.0.6
*
*   @brief   S32_SPD Rte - module interface
*   @details This file contains the functions prototypes and data types of the S32_SPD Rte.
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

#ifndef SCHM_SCHECK_H
#define SCHM_SCHECK_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                         INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/


/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/


/*==================================================================================================
*                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/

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
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"

#ifdef S32_SAF_TESTING_ENVIRONMENT
/**
@brief   This function checks that all entered exclusive areas were also exited.
@details This function checks that all entered exclusive areas were also exited. The check
         is done by verifying that all reentry_guard_* static variables are back to the
         zero value.

@param[in]     void             No input parameters
@return        Std_ReturnType   This function uses standard return type.
@retval        E_OK             Access to exclusive area was granted
@retval        E_NOT_OK         Access to exclusive area was not granted

@pre  None
@post None

@remarks Covers
@remarks Implements
*/
void SchM_Check_sCheck(void);
#endif /*S32_SAF_TESTING_ENVIRONMENT*/

extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_00(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_01(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_02(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_03(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_04(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_05(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_06(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_07(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_08(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_09(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_10(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_11(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_12(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_13(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_14(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_15(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_16(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_17(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_18(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_19(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_20(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_21(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_22(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_23(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_24(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_25(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_26(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_27(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_28(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_29(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_30(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_31(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_32(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_33(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_34(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_35(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_36(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_37(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_38(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_39(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_40(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_41(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_42(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_43(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_44(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_45(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_46(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_47(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_48(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_49(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_50(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_51(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_52(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_53(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_54(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_55(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_56(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_57(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_58(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_59(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_60(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_61(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_62(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_63(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_64(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_65(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_66(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_67(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_68(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_69(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_70(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_71(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_72(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_73(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_74(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_75(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_76(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_77(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_78(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_79(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_80(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_81(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_82(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_83(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_84(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_85(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_86(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_87(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_88(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_89(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_90(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_91(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_92(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_93(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_94(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_95(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_96(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_97(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_98(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_99(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_100(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_101(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_102(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_103(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_104(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_105(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_106(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_107(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_108(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_109(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_110(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_111(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_112(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_113(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_114(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_115(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_116(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_117(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_118(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_119(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_120(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_121(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_122(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_123(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_124(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_125(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_126(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_127(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_128(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_129(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_130(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_131(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_132(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_133(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_134(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_135(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_136(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_137(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_138(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_139(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_140(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_141(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_142(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_143(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_144(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_145(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_146(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_147(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_148(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_149(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_150(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_151(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_152(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_153(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_154(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_155(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_156(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_157(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_158(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_159(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_160(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_161(void);
extern void SchM_Enter_sCheck_SCHECK_EXCLUSIVE_AREA_162(void);

extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_00(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_01(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_02(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_03(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_04(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_05(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_06(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_07(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_08(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_09(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_10(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_11(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_12(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_13(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_14(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_15(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_16(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_17(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_18(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_19(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_20(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_21(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_22(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_23(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_24(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_25(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_26(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_27(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_28(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_29(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_30(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_31(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_32(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_33(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_34(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_35(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_36(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_37(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_38(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_39(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_40(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_41(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_42(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_43(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_44(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_45(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_46(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_47(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_48(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_49(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_50(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_51(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_52(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_53(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_54(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_55(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_56(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_57(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_58(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_59(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_60(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_61(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_62(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_63(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_64(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_65(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_66(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_67(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_68(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_69(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_70(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_71(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_72(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_73(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_74(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_75(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_76(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_77(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_78(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_79(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_80(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_81(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_82(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_83(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_84(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_85(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_86(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_87(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_88(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_89(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_90(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_91(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_92(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_93(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_94(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_95(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_96(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_97(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_98(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_99(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_100(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_101(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_102(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_103(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_104(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_105(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_106(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_107(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_108(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_109(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_110(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_111(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_112(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_113(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_114(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_115(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_116(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_117(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_118(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_119(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_120(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_121(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_122(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_123(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_124(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_125(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_126(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_127(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_128(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_129(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_130(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_131(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_132(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_133(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_134(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_135(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_136(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_137(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_138(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_139(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_140(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_141(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_142(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_143(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_144(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_145(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_146(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_147(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_148(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_149(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_150(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_151(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_152(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_153(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_154(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_155(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_156(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_157(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_158(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_159(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_160(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_161(void);
extern void SchM_Exit_sCheck_SCHECK_EXCLUSIVE_AREA_162(void);

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* SCHM_SCHECK_H */

/** @} */
