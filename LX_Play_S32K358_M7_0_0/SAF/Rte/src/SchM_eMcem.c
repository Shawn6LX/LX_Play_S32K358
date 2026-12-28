/**
*   @file    SchM_eMcem.c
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
#include "SchM_eMcem.h"
#ifdef S32_SAF_TESTING_ENVIRONMENT
#include "EUnit.h" /* EUnit Test Suite */
#endif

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


/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_01(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_02(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_03(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_04(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_05(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_06(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_07(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_08(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_09(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_10(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_11(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_12(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_13(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_14(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_15(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_16(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_17(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_18(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_19(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_20(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_21(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_22(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_23(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_24(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_25(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_26(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_27(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_28(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_29(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_30(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_31(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_32(void);
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_33(void);

void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_01(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_02(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_03(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_04(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_05(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_06(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_07(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_08(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_09(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_10(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_11(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_12(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_13(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_14(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_15(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_16(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_17(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_18(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_19(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_20(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_21(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_22(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_23(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_24(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_25(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_26(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_27(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_28(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_29(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_30(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_31(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_32(void);
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33(void);

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/
#define RTE_START_SEC_CODE
#include "Rte_MemMap.h"


/*================================================================================================*/
/**
* @brief   This function is called to allow EMCEM to enter the specific critical region.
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
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_01(void)
{
    reentry_guard_01++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_02(void)
{
    reentry_guard_02++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_03(void)
{
    reentry_guard_03++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_04(void)
{
    reentry_guard_04++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_05(void)
{
    reentry_guard_05++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_06(void)
{
    reentry_guard_06++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_07(void)
{
    reentry_guard_07++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_08(void)
{
    reentry_guard_08++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_09(void)
{
    reentry_guard_09++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_10(void)
{
    reentry_guard_10++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_11(void)
{
    reentry_guard_11++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_12(void)
{
    reentry_guard_12++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_13(void)
{
    reentry_guard_13++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_14(void)
{
    reentry_guard_14++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_15(void)
{
    reentry_guard_15++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_16(void)
{
    reentry_guard_16++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_17(void)
{
    reentry_guard_17++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_18(void)
{
    reentry_guard_18++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_19(void)
{
    reentry_guard_19++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_20(void)
{
    reentry_guard_20++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_21(void)
{
    reentry_guard_21++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_22(void)
{
    reentry_guard_22++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_23(void)
{
    reentry_guard_23++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_24(void)
{
    reentry_guard_24++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_25(void)
{
    reentry_guard_25++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_26(void)
{
    reentry_guard_26++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_27(void)
{
    reentry_guard_27++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_28(void)
{
    reentry_guard_28++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_29(void)
{
    reentry_guard_29++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_30(void)
{
    reentry_guard_30++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_31(void)
{
    reentry_guard_31++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_32(void)
{
    reentry_guard_32++;
}
void SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_33(void)
{
    reentry_guard_33++;
}


/*================================================================================================*/
/**
* @brief   This function is called to allow EMCEM to exit the specific critical region.
* @details This is a local function stub only.
*
* @param[in]     void     No input parameters
* @return        void     This function does not return anything
*
* @pre  None
* @post None
*
*/
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00(void)
{
    reentry_guard_00--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_01(void)
{
    reentry_guard_01--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_02(void)
{
    reentry_guard_02--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_03(void)
{
    reentry_guard_03--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_04(void)
{
    reentry_guard_04--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_05(void)
{
    reentry_guard_05--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_06(void)
{
    reentry_guard_06--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_07(void)
{
    reentry_guard_07--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_08(void)
{
    reentry_guard_08--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_09(void)
{
    reentry_guard_09--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_10(void)
{
    reentry_guard_10--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_11(void)
{
    reentry_guard_11--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_12(void)
{
    reentry_guard_12--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_13(void)
{
    reentry_guard_13--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_14(void)
{
    reentry_guard_14--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_15(void)
{
    reentry_guard_15--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_16(void)
{
    reentry_guard_16--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_17(void)
{
    reentry_guard_17--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_18(void)
{
    reentry_guard_18--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_19(void)
{
    reentry_guard_19--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_20(void)
{
    reentry_guard_20--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_21(void)
{
    reentry_guard_21--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_22(void)
{
    reentry_guard_22--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_23(void)
{
    reentry_guard_23--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_24(void)
{
    reentry_guard_24--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_25(void)
{
    reentry_guard_25--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_26(void)
{
    reentry_guard_26--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_27(void)
{
    reentry_guard_27--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_28(void)
{
    reentry_guard_28--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_29(void)
{
    reentry_guard_29--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_30(void)
{
    reentry_guard_30--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_31(void)
{
    reentry_guard_31--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_32(void)
{
    reentry_guard_32--;
}
void SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_33(void)
{
    reentry_guard_33--;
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
void SchM_Check_eMcem(void)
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
    reentry_guard_33 = 0UL; /*reset reentry_guard_32 for the next test in the suite*/
}
#endif /*S32_SAF_TESTING_ENVIRONMENT*/

#define RTE_STOP_SEC_CODE
#include "Rte_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
