/**
*   @file    sReco_MemMap.h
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
#define SRECO_MEMMAP_SW_MAJOR_VERSION             1
#define SRECO_MEMMAP_SW_MINOR_VERSION             0
#define SRECO_MEMMAP_SW_PATCH_VERSION             6
/**@}*/
/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SRECO_MEMMAP_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SRECO_MEMMAP_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SRECO_MEMMAP_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of sReco_MemMap.h and S32_SPD version are different"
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
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section text=".s32_saf_text"
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma ghs section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* DIAB ***********************************************/
/**************************************************************************************************/
#elif defined(_DIABDATA_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=".s32_saf_text"
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma clang section text=""
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* CODEWARRIOR ****************************************/
/**************************************************************************************************/
#elif defined(_CODEWARRIOR_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG s32_saf_text
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma CODE_SEG DEFAULT
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* COSMIC *********************************************/
/**************************************************************************************************/
#elif defined(_COSMIC_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section (s32_saf_text)
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ()
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* HighTec ********************************************/
/**************************************************************************************************/
#elif defined(_HITECH_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section ".s32_saf_text" avx
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma section
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* Linaro *********************************************/
/**************************************************************************************************/
#elif (defined(_LINARO_C_S32K3XX_) || defined(_GCC_C_S32K3XX_))
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text ".s32_saf_text"
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma GCC section text "default"
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* DS5 ************************************************/
/**************************************************************************************************/
#elif defined(_ARM_DS5_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma arm section code=".s32_saf_text"
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        /* no definition -> default compiler settings are used */
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
/**************************************************************************************************/
/********************************************* IAR ************************************************/
/**************************************************************************************************/
#elif defined(_IAR_C_S32K3XX_)
/**************************************** SRECO *******************************/
#ifdef SRECO_START_SEC_CODE
    #ifdef MEMMAP_SECTION_OPENED
        #undef MEMMAP_ERROR
        #error Tried to open section SRECO_START_SEC_CODE within already open section
    #else
        #define MEMMAP_SECTION_OPENED
        #define MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_START_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes = @ ".s32_saf_text"
    #endif
#endif

#ifdef SRECO_STOP_SEC_CODE
    #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_CODE)
        #undef MEMMAP_SECTION_OPENED
        #undef MEMMAP_SECTION_OPENED_CODE
        #undef SRECO_STOP_SEC_CODE
        #undef MEMMAP_ERROR
        #pragma default_function_attributes =
    #else
        #undef MEMMAP_ERROR
        #error Tried to close section SRECO_STOP_SEC_CODE without prior opening SRECO_START_SEC_CODE
    #endif
#endif
#endif
/**************************************************************************************************/
/****************************************** Report error ******************************************/
/**************************************************************************************************/
#ifdef MEMMAP_ERROR
    #error "sReco_MemMap.h, no valid memory mapping symbol defined."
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
