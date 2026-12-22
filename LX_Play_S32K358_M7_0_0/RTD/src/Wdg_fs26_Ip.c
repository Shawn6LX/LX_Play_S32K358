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
*   @file    Wdg_fs26_Ip.c
*   @version 7.0.0
*
*   @brief   AUTOSAR Wdg_43_fs26 - Watchdog External (WDG_EXT) functions for FS26 device
*   @details Contains functions for accessing Fs26 device from the WDG driver perspective
*
*   @addtogroup  Wdg_fs26_IP
*   @{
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
#include "Wdg_43_fs26_Cfg.h"
#include "Wdg_fs26_Ip.h"
#include "Mcal.h"
#include "CDD_Sbc_fs26.h"
/*==================================================================================================
*                                       SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_FS26_IP_VENDOR_ID_C                     43
#define WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION_C      4
#define WDG_FS26_IP_AR_RELEASE_MINOR_VERSION_C      9
#define WDG_FS26_IP_AR_RELEASE_REVISION_VERSION_C   0
#define WDG_FS26_IP_SW_MAJOR_VERSION_C              7
#define WDG_FS26_IP_SW_MINOR_VERSION_C              0
#define WDG_FS26_IP_SW_PATCH_VERSION_C              0
/*==================================================================================================
*                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_fs26_Cfg header file are of the same vendor */
#if (WDG_FS26_IP_VENDOR_ID_C != WDG_43_FS26_VENDOR_ID_CFG_H)
    #error "Wdg_fs26_Ip.c and Wdg_fs26_Cfg.h have different vendor ids"
#endif
/* Check if current file and Wdg_fs26_Cfg header file are of the same Autosar version */
#if ((WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_AR_RELEASE_MINOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_AR_RELEASE_REVISION_VERSION_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of Wdg_fs26_Ip.c and Wdg_fs26_Cfg.h are different"
#endif
/* Check if current file and Wdg_fs26_Cfg header file are of the same Software version */
#if ((WDG_FS26_IP_SW_MAJOR_VERSION_C != WDG_43_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_SW_MINOR_VERSION_C != WDG_43_FS26_SW_MINOR_VERSION_CFG_H) || \
     (WDG_FS26_IP_SW_PATCH_VERSION_C != WDG_43_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of Wdg_fs26_Ip.c and Wdg_fs26_Cfg.h are different"
#endif

/* Check if current file and Wdg_fs26 header file are of the same vendor */
#if (WDG_FS26_IP_VENDOR_ID_C != WDG_FS26_IP_VENDOR_ID)
    #error "Wdg_fs26_Ip.c and Wdg_fs26_Ip.h have different vendor ids"
#endif
/* Check if current file and Wdg_fs26 header file are of the same Autosar version */
#if ((WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION_C    != WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION   ) || \
     (WDG_FS26_IP_AR_RELEASE_MINOR_VERSION_C    != WDG_FS26_IP_AR_RELEASE_MINOR_VERSION   ) || \
     (WDG_FS26_IP_AR_RELEASE_REVISION_VERSION_C != WDG_FS26_IP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_fs26_Ip.c and Wdg_fs26_Ip.h are different"
#endif
/* Check if current file and Wdg_fs26 header file are of the same Software version */
#if ((WDG_FS26_IP_SW_MAJOR_VERSION_C != WDG_FS26_IP_SW_MAJOR_VERSION) || \
     (WDG_FS26_IP_SW_MINOR_VERSION_C != WDG_FS26_IP_SW_MINOR_VERSION) || \
     (WDG_FS26_IP_SW_PATCH_VERSION_C != WDG_FS26_IP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_fs26_Ip.c and Wdg_fs26_Ip.h are different"
#endif

/* Check if current file and Mcal header file are of the same Autosar version */
#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if ((WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION_C != MCAL_AR_RELEASE_MAJOR_VERSION) || \
         (WDG_FS26_IP_AR_RELEASE_MINOR_VERSION_C != MCAL_AR_RELEASE_MINOR_VERSION))
        #error "AutoSar Version Numbers of Wdg_fs26_Ip.c and Mcal.h are different"
    #endif
#endif

/*==================================================================================================
*                          LOCAL S (STRUCTURES, UNIONS, ENUMS)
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

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/
#ifdef WDG_43_FS26_ROM
    #if (1U == WDG_43_FS26_ROM)
        #define WDG_43_FS26_START_SEC_CODE
    #endif
#else
    #if (0U == WDG_43_FS26_RAM)
        #define WDG_43_FS26_START_SEC_RAMCODE
    #endif
#endif
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/**
*   @brief   This function initializes the hardware of WDG module.
*   @details Sets up the values such as timeout value
*
*   @param[in]      pConfigPtr      Pointer to configuration set.
*
*   @return              Std_ReturnType
*   @retval  E_OK        Mode switch executed completely and successfully.
*   @retval  E_NOT_OK    The mode switch encountered errors.
*/
Std_ReturnType Wdg_fs26_Ip_Init(const Wdg_fs26_Ip_ConfigType * pConfigPtr)
{
    Std_ReturnType eStatus = (Std_ReturnType)E_OK;
    Wdg_fs26_Ip_SbcStateType eHwState;

    /* If not in InitFS state, go to InitFS immediately */
    eHwState = Wdg_fs26_Ip_SbcState();
    if ((Wdg_fs26_Ip_SbcStateType)WDG_FS26_FS_STATES_INIT_FS >= eHwState)
    {
        eStatus = Sbc_fs26_GotoInitFS();
        if ((Std_ReturnType)E_OK == eStatus)
        {
            /* Set FS_I_WD_CFG register */
            eStatus = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_I_WD_CFG_ADDR, pConfigPtr->u16WatchdogConfigReg);
            eStatus |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_I_WD_CFG_ADDR + 1U, (uint16)(~pConfigPtr->u16WatchdogConfigReg));

            /* Set FS_WDW_DURATION register */
            eStatus |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, pConfigPtr->u16WatchdogDurationReg);
            eStatus |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR + 1U, (uint16)(~pConfigPtr->u16WatchdogDurationReg));

            /* Set FS_WD_TOKEN register */
            eStatus |= Sbc_fs26_WdChangeToken(pConfigPtr->u16WatchdogSeedReg);
        }
    }
    else if (WDG_FS26_FS_STATES_INVALID <= eHwState)
    {
        eStatus = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
        /*Avoid misra violation*/
    }

    return eStatus;
}

/**
*   @brief   This function switches the mode for Wdg_fs26 module
*   @details Sets up the values such as timeout value
*
*   @param[in]      pConfigPtr      Pointer to configuration set.
*
*   @return              Std_ReturnType
*   @retval  E_OK        Mode switch executed completely and successfully.
*   @retval  E_NOT_OK    The mode switch encountered errors.
*/
Std_ReturnType Wdg_fs26_Ip_SetMode(const Wdg_fs26_Ip_ConfigType * pConfigPtr)
{
    Std_ReturnType eStatus = (Std_ReturnType)E_OK;

    if (SBC_FS26_FS_WDW_PERIOD_INFINITE == (pConfigPtr->u16WatchdogDurationReg & SBC_FS26_FS_WDW_PERIOD_MASK))
    {
        eStatus = Sbc_fs26_DisableWatchdog();
    }
    else
    {
        /* Set FS_WDW_DURATION register */
        eStatus = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR, pConfigPtr->u16WatchdogDurationReg);
        eStatus |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_WDW_DURATION_ADDR + 1U, (uint16)(~pConfigPtr->u16WatchdogDurationReg));
    }

    return eStatus;
}

/**
*   @brief   This function triggers the external watchdog hardware.
*   @details Writes the trigger sequence on the hardware
*
*   @param[in]      void
*
*
*   @return void
*
*   @pre The Wdg module's environment shall make sure that the Wdg module has
*      been initialized before the Wdg_Trigger routine is called (Req: WDG104)
*/
void Wdg_fs26_Ip_Trigger(void)
{
    (void)Sbc_fs26_WdRefresh();
}

/**
*   @brief   This function indicate the current Sbc's state
*   @details Writes the trigger sequence on the hardware
*
*   @param[in]      void
*
*
*   @return void
*/
Wdg_fs26_Ip_SbcStateType Wdg_fs26_Ip_SbcState(void)
{
    Sbc_fs26_DeviceState eState;        /* Device Hw State. */

    eState = Sbc_fs26_GetDeviceState();

    return (Wdg_fs26_Ip_SbcStateType)eState;
}

#ifdef WDG_43_FS26_ROM
    #if (1U == WDG_43_FS26_ROM)
        #define WDG_43_FS26_STOP_SEC_CODE
    #endif
#else
    #if (0U == WDG_43_FS26_RAM)
        #define WDG_43_FS26_STOP_SEC_RAMCODE
    #endif
#endif
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

#ifdef __cplusplus
}
#endif

/** @} */
