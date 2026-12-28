/**
*   @file    eMcem_Xbic.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - XBIC IP header.
*   @details Contains declarations of XBIC IP functions for eMcem module.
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
*   Copyright 2020-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_XBIC_H
#define EMCEM_XBIC_H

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
#include "eMcem_XbicInstanceList_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_XBIC_SW_MAJOR_VERSION             1
#define EMCEM_XBIC_SW_MINOR_VERSION             0
#define EMCEM_XBIC_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_XBIC_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_XBIC_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_XBIC_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Xbic.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
 * @brief RM module not present in configuration
 *
 * Return value of eMcem_Xbic_GetXBICErrAddress when RTD RM module is not present in configuration
 */
#define EMCEM_XBIC_ADDRESS_ERROR (0xFFFFFFFFUL)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          eMCEM XBIC error status type.
*/
typedef union {
  uint32 R;
  struct {
    uint32 u32Syndrome:8;             /* Syndrome */
    uint32 u32TargetMasterPort:4;     /* Target Master Port ID */
    uint32 u32TargetSlavePort:3;      /* Target Slave Port ID */
    uint32 u32MasterPortError7:1;
    uint32 u32MasterPortError6:1;
    uint32 u32MasterPortError5:1;
    uint32 u32MasterPortError4:1;
    uint32 u32MasterPortError3:1;
    uint32 u32MasterPortError2:1;
    uint32 u32MasterPortError1:1;
    uint32 u32MasterPortError0:1;
    uint32 u32SlavePortError7:1;
    uint32 u32SlavePortError6:1;
    uint32 u32SlavePortError5:1;
    uint32 u32SlavePortError4:1;
    uint32 u32SlavePortError3:1;
    uint32 u32SlavePortError2:1;
    uint32 u32SlavePortError1:1;
    uint32 u32SlavePortError0:1;
    uint32 u32ValidBit:1;
  } B;
} eMcem_XbicErrorStatusType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/
#define EMCEM_START_SEC_CODE
#include "eMcem_MemMap.h"

Std_ReturnType eMcem_Xbic_SetupXBICInjection( eMcem_XbicInstanceType xbicInstance, uint8 u8TargetMasterPort, uint8 u8TargetSlavePort, uint8 u8Syndrome );

Std_ReturnType eMcem_Xbic_DisableXBICInjection( eMcem_XbicInstanceType xbicInstance );

Std_ReturnType eMcem_Xbic_GetXBICErrorStatus( eMcem_XbicInstanceType xbicInstance, eMcem_XbicErrorStatusType *pXbicErrorStatus );

uint32 eMcem_Xbic_GetXBICErrAddress( eMcem_XbicInstanceType xbicInstance );

#define EMCEM_STOP_SEC_CODE
#include "eMcem_MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* EMCEM_XBIC_H */

/** @} */
