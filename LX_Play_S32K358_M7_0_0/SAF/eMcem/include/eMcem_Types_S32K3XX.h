/**
*   @file    eMcem_Types_S32K3XX.h
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Types specific header.
*   @details Contains declarations of the eMcem specific types.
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
*   Copyright 2012-2015 Freescale
*   Copyright 2016, 2018-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef EMCEM_TYPES_S32K3XX_H
#define EMCEM_TYPES_S32K3XX_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2012 violations
*
*/

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "eMcem_MemErr_Types_Ext.h"
#include "eMcem_ErmChannels_Ext.h"
#include "eMcem_Fccu_Types.h"
#include "eMcem_FccuNcfList_S32K3XX.h"
#if( SAFETY_BASE_S32K3E )
#include "eMcem_DcmNcfList_S32K3E.h"
#include "eMcem_EimChannels_S32K3E.h"
#else
#include "eMcem_DcmNcfList_S32K3XX.h"
#include "eMcem_EimChannels_S32K3XX.h"
#endif
#include "eMcem_XbicInstanceList_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_TYPES_S32K3XX_SW_MAJOR_VERSION             1
#define EMCEM_TYPES_S32K3XX_SW_MINOR_VERSION             0
#define EMCEM_TYPES_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_TYPES_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_TYPES_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_TYPES_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_Types_S32K3XX.h and S32_SPD version are different"
#endif

/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/* Total count of FCCU NCFs */
#if( SAFETY_BASE_S32K3E == 0 )
#define EMCEM_FCCU_NCF_TOTAL_NUMBER                (8U)
#else
#define EMCEM_FCCU_NCF_TOTAL_NUMBER                (15U)
#endif /* S32K3E == 0 */

/* Total count of all errors */
#define EMCEM_NCF_TOTAL_NUMBER                     ( (DCM_NCF_TOTAL_NUMBER) + (EMCEM_EIM_CHANNEL_COUNT) )

/* Check whether fault ID is in the proper range (FCCU or any) */
#define EMCEM_FAULT_IN_FCCU_RANGE(nFaultId)        ( (nFaultId) < (EMCEM_FCCU_NCF_TOTAL_NUMBER) )

/* Check whether fault ID is in the proper range (DCM or any) */
#define EMCEM_FAULT_IN_DCM_RANGE(nFaultId)         ( (nFaultId) < (DCM_NCF_TOTAL_NUMBER) )

#define EMCEM_FAULT_IN_EIM_RANGE(nFaultId)         ( ((nFaultId) >= (DCM_NCF_TOTAL_NUMBER)) && \
                                                     ((nFaultId) <  (EMCEM_NCF_TOTAL_NUMBER)) \
                                                   )

#define EMCEM_FAULT_IN_RANGE(nFaultId)             ( (EMCEM_FAULT_IN_DCM_RANGE( (nFaultId) )) || \
                                                     (EMCEM_FAULT_IN_EIM_RANGE( (nFaultId) )) \
                                                   )

#define EMCEM_CHANNEL_IN_RANGE(nChannelID)         ( (nChannelID) < EMCEM_ERM_CHANNEL_COUNT )

#define EMCEM_XBIC_INSTANCE_IN_RANGE(xbicInstance) ( (xbicInstance) < EMCEM_XBIC_INSTANCE_COUNT )

/* Check if faultID is within SW_NCF range */
#define EMCEM_FAULT_IN_SW_NCF_RANGE(nFaultId)      ( ((nFaultId) >= (EMCEM_DCM_NCF_7_SW_NCF_0)) && \
                                                     ((nFaultId) <= (EMCEM_DCM_NCF_7_SW_NCF_3)) \
                                                   )

/* SRAM start and end addresses */
/* SRAM0 */
#define EMCEM_SRAM0_START_ADDR                     (0x20400000UL)
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K3E == 1 ) \
   )
#define EMCEM_SRAM0_END_ADDR                       (0x2043FFFFUL)
/* SRAM1 */
#define EMCEM_SRAM1_START_ADDR                     (0x20440000UL)
#define EMCEM_SRAM1_END_ADDR                       (0x2047FFFFUL)
#if( SAFETY_BASE_S32K3E == 0 )
/* SRAM2 */
#define EMCEM_SRAM2_START_ADDR                     (0x20480000UL)
#define EMCEM_SRAM2_END_ADDR                       (0x204BFFFFUL)
#endif /* S32K3E == 0 */
#elif( SAFETY_BASE_S32K389 == 1 )
#define EMCEM_SRAM0_END_ADDR                       (0x2047FFFFUL)
/* SRAM1 */
#define EMCEM_SRAM1_START_ADDR                     (0x20480000UL)
#define EMCEM_SRAM1_END_ADDR                       (0x204FFFFFUL)
/* SRAM2 */
#define EMCEM_SRAM2_START_ADDR                     (0x20500000UL)
#define EMCEM_SRAM2_END_ADDR                       (0x2057FFFFUL)
/* SRAM3 */
#define EMCEM_SRAM3_START_ADDR                     (0x20580000UL)
#define EMCEM_SRAM3_END_ADDR                       (0x205DFFFFUL)
#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
#if( SAFETY_BASE_S32K310 == 1 )
#define EMCEM_SRAM0_END_ADDR                       (0x20403FFFUL)
#elif( SAFETY_BASE_S32K311 == 1 )
#define EMCEM_SRAM0_END_ADDR                       (0x20407FFFUL)
#elif( SAFETY_BASE_S32K312 == 1 )
#define EMCEM_SRAM0_END_ADDR                       (0x20417FFFUL)
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
#define EMCEM_SRAM0_END_ADDR                       (0x2040FFFFUL)
#else /* S32K314, S32K324, S32K344 */
#define EMCEM_SRAM0_END_ADDR                       (0x20427FFFUL)
/* SRAM1 */
#define EMCEM_SRAM1_START_ADDR                     (0x20428000UL)
#define EMCEM_SRAM1_END_ADDR                       (0x2044FFFFUL)
#define EMCEM_SRAM1_ERR_ADDR_ALIGN_OFFSET          (0x00018000UL)
#endif
#endif /* S32K328, S32K338, S32K348, S32K356, S32K358, S32K388, S32K3E */

/*
* Shift and mask used to access fault container slot
* 1 word per slot ~ 32bits = 2^5
*/
#define EMCEM_FAULT_CONTAINER_SHIFT                (5U)
#define EMCEM_FAULT_CONTAINER_MASK                 ((1U << EMCEM_FAULT_CONTAINER_SHIFT) - 1U)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/


/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/* An array containing unified faults reported by FCCU */
typedef uint32 eMcem_FaultArrayContainerType[DCM_FAULT_REGISTER_COUNT];

#if( SAFETY_BASE_S32K3E == 1 )
/**
* @brief     The ERM notification function shall have two parameters and no return value.
* @details   User ERM notification function.
*
* @implements DD_eMcem_ERMNotificationFunction
*
*/
typedef void (*eMcem_ERMNotificationType)(eMcem_ChannelType nChannelId[], uint8 u8ChanCnt);

/**
* @brief    ERM IRQ List struct type.
* @details  eMCEM ERM IRQ list structure type.
*/
typedef struct
{
    uint32            u32IrqStatus;
    eMcem_ChannelType nChannelId;
} eMcem_ErmIrqListType;

/**
* @brief      ERM configuration struct type
* @details    Configuration values of individual ERM configuration registers.
*/
typedef struct
{
    uint32 au32FaultErmCR[EMCEM_ERM_INSTANCE_COUNT * EMCEM_ERM_CR_REGISTER_COUNT];  /**< @brief ERM instances Configuration Registers */
    eMcem_ERMNotificationType  FaultErmNotification;                                /**< @brief ERM Notification Function */
    const eMcem_ErmIrqListType *arrErmIrqList;                                      /**< @brief ERM Interrupt List */
} eMcem_Erm_ConfigType;
#endif /* S32K3E */

/**
* @brief      DCM configuration struct type
* @details    Configuration values of individual DCM configuration registers.
*/
typedef struct
{
    uint32 Fault_Dcm_E[DCM_FAULT_REGISTER_COUNT];                           /**< @brief DCM Enable Registers */
    eMcem_FccuHandlerType Fault_AlarmHandler[DCM_NCF_TOTAL_NUMBER];         /**< @brief DCM Alarm Handlers   */

} eMcem_Dcm_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/


#ifdef __cplusplus
}
#endif

#endif /* EMCEM_TYPES_S32K3XX_H */

/** @} */
