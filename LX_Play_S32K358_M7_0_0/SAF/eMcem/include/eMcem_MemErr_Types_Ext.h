/**
*   @file    eMcem_MemErr_Types_Ext.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Memory error types
*   @details Internal types used for memory errors of the eMcem module.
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

#ifndef EMCEM_MEMERR_TYPES_EXT_H
#define EMCEM_MEMERR_TYPES_EXT_H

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

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_MEMERR_TYPES_EXT_SW_MAJOR_VERSION             1
#define EMCEM_MEMERR_TYPES_EXT_SW_MINOR_VERSION             0
#define EMCEM_MEMERR_TYPES_EXT_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_MEMERR_TYPES_EXT_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_MEMERR_TYPES_EXT_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_MEMERR_TYPES_EXT_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_MemErr_Types_Ext.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/


/*==================================================================================================
*                                             ENUMS
==================================================================================================*/
/**
* @brief          eMCEM memory error type enum.
* @details        Used within error info struct to distinguish the error type.
*/
typedef enum
{
    EMCEM_MEM_NO_ERR       = 0U,  /**< @brief No error. */
    EMCEM_MEM_NON_CORR_ERR,       /**< @brief Non-correctable memory error type. */
    EMCEM_MEM_CORR_ERR,           /**< @brief Correctable memory error type. */
    EMCEM_MEM_BOTH_ERR            /**< @brief Correctable and non-correctable memory errors. */
} eMcem_MemErrType;


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          eMCEM memory error channel type.
* @details        eMCEM memory error channel type.
*/
typedef uint16 eMcem_ChannelType;

/**
* @brief          eMCEM memory error address type.
* @details        eMCEM memory error address type.
*/
typedef uint32 eMcem_MemErrAddrType;

/**
* @brief          eMCEM memory error info struct.
* @details        Info struct retrieved by GetMemErrInfo API.
*/
typedef struct
{
    eMcem_MemErrAddrType errAddrRaw;    /**< @brief Error Address Register raw value */
    eMcem_MemErrAddrType errAddrValid;  /**< @brief Validated Error Address (in defined address range) */
    uint8                u8ErrSyndrome; /**< @brief Error Syndrome */
    eMcem_MemErrType     errType;       /**< @brief Error Type (corr, non-corr) */
} eMcem_MemErrInfoType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_MEMERR_TYPES_EXT_H */
/** @} */
