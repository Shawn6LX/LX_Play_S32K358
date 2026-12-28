/**
*   @file    sCheck_MemMap.h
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
#define SCHECK_MEMMAP_SW_MAJOR_VERSION             1
#define SCHECK_MEMMAP_SW_MINOR_VERSION             0
#define SCHECK_MEMMAP_SW_PATCH_VERSION             6
/**@}*/
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SCHECK_MEMMAP_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SCHECK_MEMMAP_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SCHECK_MEMMAP_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of sCheck_MemMap.h and S32_SPD version are different"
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
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section text=".s32_saf_text"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section text=".ramcode_no_cacheable_128"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section text=".ramcode_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_scheck_faults_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_scheck_requests_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_shared_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_full_access"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_10"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_11"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_2"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_20"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_21"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_22"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_29"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_sram_3"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_tcm_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section bss=".s32_saf_bss_tcm_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data_exec_8k_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data_exec_8k_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* DIAB ***********************************************/
/**************************************************************************************************/
#elif defined(_DIABDATA_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=".s32_saf_text"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section rodata=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section text=".ramcode_no_cacheable_128"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section text=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section text=".ramcode_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section text=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_scheck_faults_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_scheck_requests_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_shared_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_full_access"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_10"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_11"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_2"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_20"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_21"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_22"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_29"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_sram_3"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_tcm_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=".s32_saf_bss_tcm_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section bss=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data_exec_8k_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data_exec_8k_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma clang section data=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* CODEWARRIOR ****************************************/
/**************************************************************************************************/
#elif defined(_CODEWARRIOR_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG s32_saf_text
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const_cfg
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG s32_saf_const
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CONST_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CODE_SEG ramcode_no_cacheable_128
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CODE_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CODE_SEG ramcode_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma CODE_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_scheck_faults_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_scheck_requests_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_shared_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_full_access
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_persist_reset
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_0
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_1
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_10
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_11
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_2
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_20
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_21
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_22
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_29
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_sram_3
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_tcm_0
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_bss_tcm_1
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data_exec_8k_0
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data_exec_8k_1
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data_no_cacheable
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG s32_saf_data
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma DATA_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* COSMIC *********************************************/
/**************************************************************************************************/
#elif defined(_COSMIC_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section (s32_saf_text)
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ()
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const_cfg}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {s32_saf_const}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section const {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section (ramcode_no_cacheable_128)
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ()
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section (ramcode_no_cacheable)
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ()
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_scheck_faults_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_scheck_requests_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_shared_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_full_access]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_no_cacheable]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_persist_reset]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_0]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_1]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_10]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_11]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_2]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_20]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_21]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_22]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_29]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_sram_3]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_tcm_0]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section [s32_saf_bss_tcm_1]
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data_exec_8k_0}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data_exec_8k_1}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data_no_cacheable}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {s32_saf_data}
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section {}
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* HighTec ********************************************/
/**************************************************************************************************/
#elif defined(_HITECH_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_text" avx
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const_cfg" a
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_const" a
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".ramcode_no_cacheable_128" avx
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".ramcode_no_cacheable" avx
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_scheck_faults_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_scheck_requests_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_shared_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_full_access" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_no_cacheable" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_persist_reset" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_0" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_1" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_10" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_11" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_2" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_20" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_21" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_22" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_29" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_sram_3" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_tcm_0" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_bss_tcm_1" awsB
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data_exec_8k_0" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data_exec_8k_1" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data_no_cacheable" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_data" aws
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* Linaro *********************************************/
/**************************************************************************************************/
#elif (defined(_LINARO_C_S32K3XX_) || defined(_GCC_C_S32K3XX_))
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text ".s32_saf_text"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const_cfg"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section rodata "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section text ".ramcode_no_cacheable_128"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section text "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section text ".ramcode_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section text "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR

    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_scheck_faults_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_scheck_requests_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_shared_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_full_access"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_10"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_11"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_2"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_20"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_21"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_22"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_29"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_sram_3"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_tcm_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss ".s32_saf_bss_tcm_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section bss "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data_exec_8k_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data_exec_8k_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma GCC section data "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* DS5 ************************************************/
/**************************************************************************************************/
#elif defined(_ARM_DS5_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma arm section code=".s32_saf_text"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const_cfg"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rodata=".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section code=".ramcode_no_cacheable_128"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section code=".ramcode_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_scheck_faults_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_scheck_requests_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_shared_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_full_access"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_10"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_11"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_2"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_20"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_21"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_22"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_29"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_sram_3"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_tcm_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section zidata=".s32_saf_bss_tcm_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data_exec_8k_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data_exec_8k_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma arm section rwdata=".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
/**************************************************************************************************/
/********************************************* IAR ************************************************/
/**************************************************************************************************/
#elif defined(_IAR_C_S32K3XX_)
/**************************************** SCHECK *******************************/
#ifdef SCHECK_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes = @ ".s32_saf_text"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SCHECK_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE without prior opening SCHECK_START_SEC_CODE
    #endif
#endif

#ifdef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const_cfg"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONFIG_DATA_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening SCHECK_START_SEC_CONFIG_DATA_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_16
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_16 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_START_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_16
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_16)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_16
        #undef SCHECK_STOP_SEC_CONST_16
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_16 without prior opening SCHECK_START_SEC_CONST_16
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_START_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_32
        #undef SCHECK_STOP_SEC_CONST_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_32 without prior opening SCHECK_START_SEC_CONST_32
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_START_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_8
        #undef SCHECK_STOP_SEC_CONST_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_8 without prior opening SCHECK_START_SEC_CONST_8
    #endif
#endif

#ifdef SCHECK_START_SEC_CONST_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CONST_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_START_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_const"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CONST_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CONST_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CONST_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CONST_UNSPECIFIED without prior opening SCHECK_START_SEC_CONST_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_function_attributes = @ ".ramcode_no_cacheable_128"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_function_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_128B_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_function_attributes = @ ".ramcode_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_function_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_CODE_RAM_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_START_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SDADC_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_START_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SDADC_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SDADC_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_SDADC_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_32
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_32 without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_8
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_8 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_START_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_8
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_8)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_8
        #undef SCHECK_STOP_SEC_VAR_CLEARED_8
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_8 without prior opening SCHECK_START_SEC_VAR_CLEARED_8
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_scheck_faults_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FAULTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_scheck_requests_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_REQUESTS_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_shared_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SHARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_full_access"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_FULL_ACCESS_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_NO_CACHEABLE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_persist_reset"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_POWER_ON_CLEARED_FUNCRSTSAFE_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_10"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_10_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_11"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_11_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_2"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_2_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_20"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_20_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_21"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_21_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_22"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_22_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_29"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_29_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_sram_3"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_SRAM_3_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_tcm_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_bss_tcm_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_CLEARED_TCM_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_32
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_32 within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_START_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_32
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_32)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_32
        #undef SCHECK_STOP_SEC_VAR_INIT_32
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_32 without prior opening SCHECK_START_SEC_VAR_INIT_32
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data_exec_8k_0"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_0_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data_exec_8k_1"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_8192B_EXEC_1_UNSPECIFIED
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data_no_cacheable"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN without prior opening SCHECK_START_SEC_VAR_INIT_NO_CACHEABLE_BOOLEAN
    #endif
#endif

#ifdef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SCHECK_START_SEC_VAR_INIT_UNSPECIFIED within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes = @ ".s32_saf_data"
    #endif
#endif

#ifdef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_VAR_INIT_UNSPECIFIED
        #undef SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED
        #undef MEMMAP_ERROR
        #pragma default_variable_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SCHECK_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening SCHECK_START_SEC_VAR_INIT_UNSPECIFIED
    #endif
#endif
#endif
/**************************************************************************************************/
/****************************************** Report error ******************************************/
/**************************************************************************************************/
#ifdef MEMMAP_ERROR
    #error "sCheck_MemMap.h, no valid memory mapping symbol defined."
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
