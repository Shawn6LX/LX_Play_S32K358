/**
*   @file    eMcem_Cfg.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Configuration Source.
*   @details This file implements eMcem configuration.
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
*   Copyright 2019-2024 NXP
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
#include "S32_SAF_Version.h"
#include "eMcem_Cfg.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_CFG_SW_MAJOR_VERSION_C               1
#define EMCEM_CFG_SW_MINOR_VERSION_C               0
#define EMCEM_CFG_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SAF version header file are of the same Software version */
#if ((EMCEM_CFG_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_CFG_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_CFG_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of eMcem_Cfg.c and S32_SPD version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
/* Enable/Disable Configuration bit values */
#define EMCEM_ENABLED               (1UL)
#define EMCEM_DISABLED              (0UL)

/* Configuration Bit/Tuple manipulation macros */
#define EMCEM_CONFIG_VAL_1BIT( shl, val )            (((uint32)((val)&1UL)) << ((shl)%32U))
#define EMCEM_CONFIG_VAL_2BITS( shl, val )           (((uint32)((val)&3UL)) << ((2U*(shl))%32U))


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#define EMCEM_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "eMcem_MemMap.h"

static const eMcem_Fccu_ConfigType Fccu_Config_0 =
{
    /* Configuration Register */
    (uint32)(
        EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_CFG_EOUT_AFTER_RESET, EMCEM_DISABLED ) |
        EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_CFG_INDICATION_MODE, EMCEM_DISABLED ) |
        EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_CFG_POLARITY, EMCEM_FCCU_CFG_POLARITY_E1HE0L ) |
        EMCEM_FCCU_CFG_EOUT_BISTABLE
    ),    /* Configuration Register = 0x00000080UL */

    /* NCF Recovery Timeout Register = 65535 [48MHz IRC ticks] (1365 [us]) */
    (uint32)0x0000FFFFUL,

    /* Configuration Timeout Register = 5 (5461 [us]) */
    (uint32)0x00000005UL,

    /* EOUT DeltaT Signal Duration Register = 0 [us] */
    (uint32)0UL,

    /* Configuration State Timeout IRQ Enable Register = Disabled */
    (uint32)EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_CFG_IRQ_EN, EMCEM_DISABLED ),

    /* eMcem Tmin Counter Method */
    (uint32)EMCEM_FCCU_EOUT_TMIN_USE_OSIF_COUNTER_DUMMY,

    /* Tmin Dummy Counter Method Count Value = 50 */
    (uint32)0x00000032UL,

    /* NCF Enable Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_0_M7_HSE_LOCKUP, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_1_GASKET_ERROR_XBAR, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_2_RAM_ERROR, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_3_FLASH_ERROR, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_4_VOLTAGE_ERROR, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_5_DBG_TEST_MONITORING, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_6_INTM_ERROR, EMCEM_DISABLED ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_ENABLED )
        )     /* NCF Enable Register 0 = 0x00000080UL */
    },

    /* NCF Cfg Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_0_M7_HSE_LOCKUP, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_1_GASKET_ERROR_XBAR, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_2_RAM_ERROR, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_3_FLASH_ERROR, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_4_VOLTAGE_ERROR, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_5_DBG_TEST_MONITORING, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_6_INTM_ERROR, EMCEM_FCCU_RECOVERY_SW ) |
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_FCCU_RECOVERY_SW )
        )     /* NCF Cfg Register 0 = 0x000000FFUL */
    },

    /* NCF Alarm Interrupt Enable Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_DISABLED )
        )     /* NCF Alarm Interrupt Enable Register 0 */
    },

    /* NCF NMI Enable Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_DISABLED )
        )     /* NCF NMI Enable Register 0 */
    },

    /* NCF Recovery Timeout Enable Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_DISABLED )
        )     /* NCF Recovery Timeout Enable Register 0 */
    },

    /* NCF EOUT Signaling Enable Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_ENABLED )
        )     /* NCF EOUT Signaling Enable Register 0 = 0x00000080UL */
    },

    /* NCF Reaction Type Registers */
    {
        (uint32)(
            EMCEM_CONFIG_VAL_2BITS( EMCEM_FCCU_NCF_7_SW_FAULT, EMCEM_FCCU_REACTION_NORESETREACTION )
        )     /* NCF Reaction Type Register 0 */
    },

    /* FCCU Alarm Handler Functions */
    {
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR,
        NULL_PTR
    },

    /* NMI notification function */
    NULL_PTR
};

static const eMcem_Dcm_ConfigType Dcm_Config_0 =
{
    /* DCM Enable Registers */
    {
        (uint32)0UL,    /* DCM Enable Register 0 */

        (uint32)0UL,    /* DCM Enable Register 1 */

        (uint32)(
            EMCEM_CONFIG_VAL_1BIT( EMCEM_DCM_NCF_7_SW_NCF_0, EMCEM_ENABLED )
        ),    /* DCM Enable Register 2 = 0x00000020UL */

        (uint32)0UL,    /* DCM Enable Register 3 */

        (uint32)0UL,    /* DCM Enable Register 4 */

        (uint32)0UL     /* DCM Enable Register 5 */
    },

    /* DCM Alarm Handler Functions */
    {
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler,
        &eMcemDefaultAlarmHandler
    }
};

const eMcem_ConfigType eMcem_Config_0 =
{
    NULL_PTR,          /* Configuration Timeout Notification function */
    EMCEM_NO_LOCK,     /* FCCU Configuration Lock Type */
    &Fccu_Config_0,    /* FCCU Configuration */
    &Dcm_Config_0,     /* DCM Configuration */
};

#define EMCEM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "eMcem_MemMap.h"

/*==================================================================================================
*                                   GLOBAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/
#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

const uint32 eMcem_au32StaticFaultMasks[9U] = { 0x57FDFFDDU, 0xFFFCFFFDU, 0xFFF2BFFEU, 0x44000008U, 0x50001800U, 0x0000000FU, 0x0001FFFFU, 0x00001C1FU, 0xFCBEFFEFU };

#define EMCEM_STOP_SEC_CONST_32
#include "eMcem_MemMap.h"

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

