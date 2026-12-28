/**
*   @file    eMcem_MemMap.h
*   @version 1.0.6
*
*   @brief   S32_SPD SafetyBase - Memory mapping specification.
*   @details This document specifies mechanisms for the mapping of code and data to specific
*            memory sections via memory mapping file. For many ECUs and microcontroller platforms
*            it is of utmost necessity to be able to map code, variables and constants module
*            wise to specific memory sections.
*            This file contains sample code only. It is not part of the production code deliverables
*   @addtogroup SAFETY_BASE_COMPONENT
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
*   Copyright 2017-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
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
#include "S32_SAF_Version.h"
#include "CompilerDefinition.h"

/*==================================================================================================
*                               SOURCE FILE VERSION INFORMATION
==================================================================================================*/
/**
* @{
* @brief Parameters that shall be published within the memory map header file and also in the
*       module's description file
*/
#define EMCEM_MEMMAP_SW_MAJOR_VERSION             1
#define EMCEM_MEMMAP_SW_MINOR_VERSION             0
#define EMCEM_MEMMAP_SW_PATCH_VERSION             6
/**@}*/
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_MEMMAP_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_MEMMAP_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_MEMMAP_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of eMcem_MemMap.h and S32_SPD version are different"
#endif
/*==================================================================================================
                                           CONSTANTS
==================================================================================================*/

/*==================================================================================================
                                       DEFINES AND MACROS
==================================================================================================*/


/**
* @brief Symbol used for checking correctness of the includes
*/
#define MEMMAP_ERROR

/**************************************************************************************************/
/********************************************* GREENHILLS *****************************************/
/**************************************************************************************************/
#ifdef _GREENHILLS_C_S32K3XX_
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section text=".s32_saf_text"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* DIAB ***********************************************/
/**************************************************************************************************/
#elif defined(_DIABDATA_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=".s32_saf_text"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* CODEWARRIOR ****************************************/
/**************************************************************************************************/
#elif defined(_CODEWARRIOR_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG s32_saf_text
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const_cfg
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_persist_reset
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* COSMIC *********************************************/
/**************************************************************************************************/
#elif defined(_COSMIC_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section (s32_saf_text)
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ()
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const_cfg}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_persist_reset]
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data}
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* HighTec ********************************************/
/**************************************************************************************************/
#elif defined(_HITECH_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_text" avx
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const_cfg" a
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_persist_reset" awsB
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data" aws
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* Linaro *********************************************/
/**************************************************************************************************/
#elif (defined(_LINARO_C_S32K3XX_) || defined(_GCC_C_S32K3XX_))
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text ".s32_saf_text"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const_cfg"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* DS5 ************************************************/
/**************************************************************************************************/
#elif defined(_ARM_DS5_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma arm section code=".s32_saf_text"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* IAR ************************************************/
/**************************************************************************************************/
#elif defined(_IAR_C_S32K3XX_)
/**************************************** EMCEM *******************************/
#ifdef EMCEM_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes = @ ".s32_saf_text"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef EMCEM_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CODE without prior opening EMCEM_START_SEC_CODE
    #endif
#endif

#ifdef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const_cfg"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef EMCEM_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_16 without prior opening EMCEM_START_SEC_CONST_16
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef EMCEM_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_32 without prior opening EMCEM_START_SEC_CONST_32
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef EMCEM_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_8 without prior opening EMCEM_START_SEC_CONST_8
    #endif
#endif

#ifdef EMCEM_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef EMCEM_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_CONST_UNSPECIFIED without prior opening EMCEM_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section EMCEM_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data"
    #endif
#endif

#ifdef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section EMCEM_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening EMCEM_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
#endif
/**************************************************************************************************/
/****************************************** Report error ******************************************/
/**************************************************************************************************/
#ifdef MEMMAP_ERROR
    #error "eMcem_MemMap.h, no valid memory mapping symbol defined."
#endif

/*==================================================================================================
*                                            ENUMS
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

#ifdef __cplusplus
}
#endif
