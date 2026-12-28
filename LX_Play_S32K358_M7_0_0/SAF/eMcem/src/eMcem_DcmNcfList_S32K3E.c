/**
*   @file    eMcem_DcmNcfList_S32K3E.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific DCM NCF faults source.
*   @details Contains specific DCM faults data for eMcem module.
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

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "eMcem_DcmNcfList_S32K3E.h"
#include "SafetyBase_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_DCMNCFLIST_S32K3E_SW_MAJOR_VERSION_C               1
#define EMCEM_DCMNCFLIST_S32K3E_SW_MINOR_VERSION_C               0
#define EMCEM_DCMNCFLIST_S32K3E_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_DCMNCFLIST_S32K3E_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3E_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_DCMNCFLIST_S32K3E_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_DcmNcfList_S32K3E.c and S32_SPD version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#if( ( SAFETY_BASE_S32K364 == 1 ) || ( SAFETY_BASE_S32K366 == 1 ) || ( SAFETY_BASE_S32K374 == 1 ) || ( SAFETY_BASE_S32K376 == 1 ) || \
     ( SAFETY_BASE_S32K394 == 1 ) || ( SAFETY_BASE_S32K396 == 1 ) \
   )

#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/* Mask array mapping DCM faults across DCMROD registers to FCCU NCF faults */
const uint32 au32NCFDCMMask[FCCU_NCF_COUNT * DCM_FAULT_REGISTER_COUNT] = {
    0x0000001FUL, 0x80000000UL, 0x00000000UL, 0x00000000UL, 0x00000000UL, /* NCF  0 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x000F9BE0UL, 0x00000000UL, 0x01FEC000UL, 0xB8000003UL, 0x7000007FUL, /* NCF  1 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0xFF000000UL, 0x00000FFFUL, 0xFE000000UL, 0x0000000CUL, 0x00000000UL, /* NCF  2 - ROD3, ROD4, ROD5, ROD6, ROD7  <- DCMROD4[8] | DCMROD6[2] are EMCEM_DCM_NCF_2_TCD_RAM_ERR (ERRATA: ERR051256) | EMCEM_DCM_NCF_2_DMA1_TCD_RAM_ECC_ERR (ERRATA: ERR051256) */
    0x00700000UL, 0x037FF000UL, 0x00000000UL, 0x00000000UL, 0x00000000UL, /* NCF  3 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x0C000000UL, 0x00000000UL, 0x00000000UL, 0x00001F00UL, /* NCF  4 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x60000000UL, 0x00003E00UL, 0x00000000UL, 0x00000000UL, /* NCF  5 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x0000001EUL, 0x00000000UL, 0x00000000UL, /* NCF  6 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x000001E0UL, 0x00000000UL, 0x00000000UL, /* NCF  7 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00000000UL, 0x0FFFE000UL, /* NCF  8 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x0003FFF0UL, 0x00000000UL, /* NCF  9 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00380000UL, 0x00000000UL, /* NCF 10 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00C00000UL, 0x00000000UL, /* NCF 11 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x03000000UL, 0x00000000UL, /* NCF 12 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00000080UL, /* NCF 13 - ROD3, ROD4, ROD5, ROD6, ROD7 */
    0x00000000UL, 0x00000000UL, 0x00000000UL, 0x00040000UL, 0x00000000UL  /* NCF 14 - ROD3, ROD4, ROD5, ROD6, ROD7 */
};

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_8
#include "eMcem_MemMap.h"

/* Array mapping NCF fault IDs to DCM fault ID. Index is DCM ID, value is NCF ID (255U is reserved signal).  */
const uint8 au8NCFIdList[DCM_NCF_TOTAL_NUMBER] = {
/* ERRATA: ERR051256
 *
 *           DCMROD6[2]                           DCMROD4[8]                                                 *
 *              |                                    |                                                       *
 *              V                                    V                                                       */
    0U,   0U,   0U,   0U,   0U,   1U,   1U,   1U,   1U,   1U, 255U,   1U,   1U, 255U, 255U,   1U, /* DCMROD3 */
    1U,   1U,   1U,   1U,   3U,   3U,   3U, 255U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,
    2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,   3U,   3U,   3U,   3U, /* DCMROD4 <- DCMROD4[8] is EMCEM_DCM_NCF_2_TCD_RAM_ERR (ERRATA: ERR051256) */
    3U,   3U,   3U,   3U,   3U,   3U,   3U, 255U,   3U,   3U,   4U,   4U, 255U,   5U,   5U,   0U,
  255U,   6U,   6U,   6U,   6U,   7U,   7U,   7U,   7U,   5U,   5U,   5U,   5U,   5U,   1U,   1U, /* DCMROD5 */
  255U,   1U,   1U,   1U,   1U,   1U,   1U,   1U,   1U,   2U,   2U,   2U,   2U,   2U,   2U,   2U,
    1U,   1U,   2U,   2U,   9U,   9U,   9U,   9U,   9U,   9U,   9U,   9U,   9U,   9U,   9U,   9U, /* DCMROD6 <- DCMROD6[2] is EMCEM_DCM_NCF_2_DMA1_TCD_RAM_ECC_ERR (ERRATA: ERR051256) */
    9U,   9U,  14U,  10U,  10U,  10U,  11U,  11U,  12U,  12U, 255U,   1U,   1U,   1U, 255U,   1U,
    1U,   1U,   1U,   1U,   1U,   1U,   1U,  13U,   4U,   4U,   4U,   4U,   4U,   8U,   8U,   8U, /* DCMROD7 */
    8U,   8U,   8U,   8U,   8U,   8U,   8U,   8U,   8U,   8U,   8U,   8U,   1U,   1U,   1U, 255U
};

#define EMCEM_STOP_SEC_CONST_8
#include "eMcem_MemMap.h"

#endif /* S32K364, S32K366, S32K374, S32K376, S32K394, S32K396 */

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/


#ifdef __cplusplus
}
#endif

/** @} */
