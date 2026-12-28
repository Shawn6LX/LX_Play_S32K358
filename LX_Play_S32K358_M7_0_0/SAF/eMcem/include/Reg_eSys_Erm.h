/**
*   @file    Reg_eSys_Erm.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - ERM register definitions
*   @details ERM HW-related definition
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
*   Copyright 2016, 2018-2020, 2024 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef REG_ESYS_ERM_H
#define REG_ESYS_ERM_H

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
#define EMCEM_ERM_REG_SW_MAJOR_VERSION             1
#define EMCEM_ERM_REG_SW_MINOR_VERSION             0
#define EMCEM_ERM_REG_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERM_REG_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERM_REG_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERM_REG_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of Reg_eSys_Erm.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* ERM Status Register value for clearing */
#define ERM_SR_CLEAR_VAL_U32                       ((uint32)0xCCCCCCCCUL)

/* ERM Control Register value for enabling of non-correctable interrupt notifications */
#define ERM_CR_NC_INT_SET_VAL_U32                  ((uint32)0x44444444UL)

/* ERM Control Register 0 address */
#define ERM_CR0_ADDR32(instance)                   ((uint32)(instance))
/* ERM Control Register n address */
#define ERM_CR_ADDR32(instance, add)               ((sBase_PointerSizeType)(ERM_CR0_ADDR32(instance) + (((uint32)(add)) << 2U)))

/* ERM Status Register 0 address */
#define ERM_SR0_ADDR32(instance)                   ((uint32)((instance) + (uint32)0x0010UL))
/* ERM Status Register n address */
#define ERM_SR_ADDR32(instance, add)               ((sBase_PointerSizeType)(ERM_SR0_ADDR32(instance) + (((uint32)(add)) << 2U)))

/* ERM Error Address Register 0 address */
#define ERM_EAR0_ADDR32(instance)                  ((uint32)((instance) + (uint32)0x0100UL))
/* ERM Error Address Register n address */
#define ERM_EAR_ADDR32(instance, add)              ((sBase_PointerSizeType)(ERM_EAR0_ADDR32(instance) + (((uint32)(add)) << 4U)))

/* ERM Error Syndrome Register 0 address */
#define ERM_SYN0_ADDR32(instance)                  ((uint32)((instance) + (uint32)0x0104UL))
/* ERM Error Syndrome Register n address */
#define ERM_SYN_ADDR32(instance, add)              ((sBase_PointerSizeType)(ERM_SYN0_ADDR32(instance) + (((uint32)(add)) << 4U)))

/* ERM Correctable Error Count Register 0 address */
#define ERM_CORR_ERR_CNT0_ADDR32(instance)         ((uint32)((instance) + (uint32)0x0108UL))
/* ERM Correctable Error Count Register n address */
#define ERM_CORR_ERR_CNT_ADDR32(instance, add)     ((sBase_PointerSizeType)(ERM_CORR_ERR_CNT0_ADDR32(instance) + (((uint32)(add)) << 4U)))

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

#endif /* REG_ESYS_ERM_H */

/** @} */
