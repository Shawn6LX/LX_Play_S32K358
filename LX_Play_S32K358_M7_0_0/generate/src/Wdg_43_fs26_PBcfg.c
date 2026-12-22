/*==================================================================================================
*   Project              : RTD AUTOSAR 4.9
*   Platform             : CORTEXM
*   Peripheral           : FS26
*   Dependencies         : 
*
*   Autosar Version      : 4.9.0
*   Autosar Revision     : ASR_REL_4_9_REV_0000
*   Autosar Conf.Variant :
*   SW Version           : 7.0.0
*   Build Version        : S32K3_RTD_7_0_0_D2605_ASR_REL_4_9_REV_0000_20260529
*
*   Copyright 2020 - 2026 NXP
*
==================================================================================================*/
/**
* @file    Wdg_43_fs26_PBcfg.c
* @version 7.0.0
*
* @brief   AUTOSAR Wdg_43_fs26 - contains the data exported by the watchodg module
* @details Contains the information that will be exported by the module, as requested by Autosar.
*
* @addtogroup  Wdg_fs26_HLD
* @{
*/
#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "Wdg_43_fs26_CfgExt.h"
#include "Wdg_43_fs26.h"
#include "CDD_Sbc_fs26_Regs.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_PBCFG_C                    43
#define WDG_43_FS26_MODULE_ID_PBCFG_C                    102
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_C     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_C     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_C  0
#define WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_C             7
#define WDG_43_FS26_SW_MINOR_VERSION_PBCFG_C             0
#define WDG_43_FS26_SW_PATCH_VERSION_PBCFG_C             0

/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_43_fs26 header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_PBCFG_C != WDG_43_FS26_VENDOR_ID)
    #error "Wdg_43_fs26_PBcfg.c and Wdg_43_fs26.h have different vendor ids"
#endif

/* Check if current file and Wdg_43_fs26 header file are of the same module id */
#if (WDG_43_FS26_MODULE_ID_PBCFG_C != WDG_43_FS26_MODULE_ID)
    #error "Wdg_43_fs26_PBcfg.c and Wdg_43_fs26.h have different module ids"
#endif

/* Check if current file and Wdg_43_fs26 header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_MINOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_43_fs26_PBcfg.c and Wdg_43_fs26.h are different"
#endif
/* Check if current file and Wdg_43_fs26 header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_C != WDG_43_FS26_SW_MAJOR_VERSION) || \
     (WDG_43_FS26_SW_MINOR_VERSION_PBCFG_C != WDG_43_FS26_SW_MINOR_VERSION) || \
     (WDG_43_FS26_SW_PATCH_VERSION_PBCFG_C != WDG_43_FS26_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_43_fs26_PBcfg.c and Wdg_43_fs26.h are different"
#endif

/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_PBCFG_C != WDG_43_FS26_VENDOR_ID_CFG_EXT)
    #error "Wdg_43_fs26_PBcfg.c and Wdg_43_fs26_CfgExt.h have different vendor ids"
#endif

/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT))
    #error "AutoSar Version Numbers of Wdg_43_fs26_PBcfg.c and Wdg_43_fs26_CfgExt.h are different"
#endif
/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_C != WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_MINOR_VERSION_PBCFG_C != WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_PATCH_VERSION_PBCFG_C != WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT))
    #error "Software Version Numbers of Wdg_43_fs26_PBcfg.c and Wdg_43_fs26_CfgExt.h are different"
#endif

/* Check if current file and CDD_Sbc_fs26_Regs header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_PBCFG_C != SBC_FS26_REG_VENDOR_ID)
    #error "Wdg_43_fs26_PBcfg.c and CDD_Sbc_fs26_Regs.h have different vendor ids"
#endif

/* Check if current file and CDD_Sbc_fs26_Regs header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_PBCFG_C != SBC_FS26_REG_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_PBCFG_C != SBC_FS26_REG_AR_RELEASE_MINOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_PBCFG_C != SBC_FS26_REG_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_43_fs26_PBcfg.c and CDD_Sbc_fs26_Regs.h are different"
#endif
/* Check if current file and CDD_Sbc_fs26_Regs header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_PBCFG_C != SBC_FS26_REG_SW_MAJOR_VERSION) || \
     (WDG_43_FS26_SW_MINOR_VERSION_PBCFG_C != SBC_FS26_REG_SW_MINOR_VERSION) || \
     (WDG_43_FS26_SW_PATCH_VERSION_PBCFG_C != SBC_FS26_REG_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_43_fs26_PBcfg.c and CDD_Sbc_fs26_Regs.h are different"
#endif
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                     GLOBAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL CONSTANTS
==================================================================================================*/
#define WDG_43_FS26_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
static const Wdg_fs26_Ip_ConfigType Wdg_fs26_OffModeSettings =
{
    /* The FS_I_WD_CFG configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WD_ERR_LIMIT_6
      | SBC_FS26_FS_WD_RFR_LIMIT_1
      | SBC_FS26_FS_WD_FS_REACTION_RSTB_FS0B
    ),
    /* The FS_WDW_DURATION register configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WDW_DC_62C_37O
      | SBC_FS26_FS_WDW_RECOVERY_64MS
      | SBC_FS26_FS_WDW_PERIOD_INFINITE
    ),
    /* The FS_WD_TOKEN configuration. */
    (uint16)0x5AB2U,
    /* The timer value */
    (uint32)0U
};
static const Wdg_fs26_Ip_ConfigType Wdg_fs26_SlowModeSettings =
{
    /* The FS_I_WD_CFG configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WD_ERR_LIMIT_6
      | SBC_FS26_FS_WD_RFR_LIMIT_1
      | SBC_FS26_FS_WD_FS_REACTION_RSTB_FS0B
    ),
    /* The FS_WDW_DURATION register configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WDW_DC_50C_50O
      | SBC_FS26_FS_WDW_RECOVERY_64MS
      | SBC_FS26_FS_WDW_PERIOD_1024MS
    ),
    /* The FS_WD_TOKEN configuration. */
    (uint16)0x5AB2U,
    /* The timer value */
    (uint32)0x1D4C000U
};
static const Wdg_fs26_Ip_ConfigType Wdg_fs26_FastModeSettings =
{
    /* The FS_I_WD_CFG configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WD_ERR_LIMIT_6
      | SBC_FS26_FS_WD_RFR_LIMIT_1
      | SBC_FS26_FS_WD_FS_REACTION_RSTB_FS0B
    ),
    /* The FS_WDW_DURATION register configuration. */
    (((uint16)0x0000U)
      | SBC_FS26_FS_WDW_DC_50C_50O
      | SBC_FS26_FS_WDW_RECOVERY_64MS
      | SBC_FS26_FS_WDW_PERIOD_256MS
    ),
    /* The FS_WD_TOKEN configuration. */
    (uint16)0x5AB2U,
    /* The timer value */
    (uint32)0x753000U
};

const Wdg_43_fs26_ConfigType Wdg_fs26_xConfigPredefined =
{
    WDGIF_OFF_MODE,
#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
    (Gpt_ChannelType)GptConf_GptChannelConfiguration_GptChannelConfiguration_Wdg_fs26,    (Gpt_ValueType)40000,
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */
#if (WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS == STD_OFF)
    &Wdg_fs26_DemConfig,
#endif
    {&Wdg_fs26_OffModeSettings, &Wdg_fs26_SlowModeSettings, &Wdg_fs26_FastModeSettings}
};

#define WDG_43_FS26_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
/*==================================================================================================
*                                       GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */

