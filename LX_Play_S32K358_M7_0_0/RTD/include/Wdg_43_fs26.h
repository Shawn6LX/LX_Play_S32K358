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
*   @file   Wdg_43_fs26.h
*   @version 7.0.0
*
*   @brief   AUTOSAR Wdg_43_fs26 - contains the data exported by the watchdog module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*   @implements Wdg_43_fs26.h_Artifact
*
*   @addtogroup Wdg_43_fs26 Driver
*   @{
*/

#ifndef WDG_43_FS26_H
#define WDG_43_FS26_H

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
#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
    #include "Gpt.h"
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */
#include "Wdg_fs26_Ip.h"
#include "WdgIf_Types.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID                    43
#define WDG_43_FS26_MODULE_ID                    102
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION     4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION     9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION  0
#define WDG_43_FS26_SW_MAJOR_VERSION             7
#define WDG_43_FS26_SW_MINOR_VERSION             0
#define WDG_43_FS26_SW_PATCH_VERSION             0

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_43_fs26 configuration header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID != WDG_43_FS26_VENDOR_ID_CFG_H)
    #error "Wdg_43_fs26.h and Wdg_43_fs26_Cfg.h have different vendor ids"
#endif
/* Check if current file and Wdg_43_fs26 configuration header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_H))
    #error "AutoSar Version Numbers of Wdg_43_fs26.h and Wdg_43_fs26_Cfg.h are different"
#endif
/* Check if current file and Wdg_43_fs26 configuration header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION != WDG_43_FS26_SW_MAJOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_MINOR_VERSION != WDG_43_FS26_SW_MINOR_VERSION_CFG_H) || \
     (WDG_43_FS26_SW_PATCH_VERSION != WDG_43_FS26_SW_PATCH_VERSION_CFG_H))
    #error "Software Version Numbers of Wdg_43_fs26.h and Wdg_43_fs26_Cfg.h are different"
#endif

/* Check if current file and Wdg_43_fs26 IP header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID != WDG_FS26_IP_VENDOR_ID)
    #error "Wdg_43_fs26.h and Wdg_fs26_Ip.h have different vendor ids"
#endif
/* Check if current file and Wdg_43_fs26 IP header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION    != WDG_FS26_IP_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION    != WDG_FS26_IP_AR_RELEASE_MINOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION != WDG_FS26_IP_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_43_fs26.h and Wdg_fs26_Ip.h are different"
#endif
/* Check if current file and Wdg_43_fs26 IP header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION != WDG_FS26_IP_SW_MAJOR_VERSION) || \
     (WDG_43_FS26_SW_MINOR_VERSION != WDG_FS26_IP_SW_MINOR_VERSION) || \
     (WDG_43_FS26_SW_PATCH_VERSION != WDG_FS26_IP_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_43_fs26.h and Wdg_fs26_Ip.h are different"
#endif

#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
    #ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
        /* Check if current file and Mcal header file are of the same Autosar version */
        #if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION != GPT_AR_RELEASE_MAJOR_VERSION) || \
            (WDG_43_FS26_AR_RELEASE_MINOR_VERSION != GPT_AR_RELEASE_MINOR_VERSION))
            #error "AutoSar Version Numbers of Wdg_43_fs26.h and Gpt.h are different"
        #endif

        /* Check if source file and WdgIf_Types header file are of the same Autosar version */
        #if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION    != WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) || \
            (WDG_43_FS26_AR_RELEASE_MINOR_VERSION     != WDGIF_TYPES_AR_RELEASE_MINOR_VERSION))
            #error "AutoSar Version Numbers of Wdg_43_fs26.h and WdgIf_Types.h are different"
        #endif
    #endif
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */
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
* @brief  This enumerated type will contain the service ids for the watchdog functions
* @pre To define WDG_GETVERSION_ID, WDG_VERSION_INFO_API has to be equal to STD_ON
*/
typedef enum
{
    WDG_FS26_INIT_ID                = 0x00U, /**< @brief The service id for the Wdg_43_fs26_InitDevice function, used when using DET */
    WDG_FS26_SETMODE_ID             = 0x01U, /**< @brief The service id for the Wdg_43_fs26_SetMode function, used when using DET */
    WDG_FS26_GPTNOTIFICATION0_ID    = 0x02U, /**< @brief The service id for the Wdg_43_fs26_Cbk_GptNotification function, used when using DET */
    WDG_FS26_SETTRIGGERCONDITION_ID = 0x03U, /**< @brief The service id for the Wdg_43_fs26_SetTriggerCondition function, used when using DET */
    WDG_FS26_GETVERSION_ID          = 0x04U, /**< @brief The service id for the Wdg_GetVersion function, used when using DET */
#if (WDG_43_FS26_DIRECT_SERVICE == STD_ON)
    WDG_FS26_SERVICE_ID             = 0x05U,  /**< @brief The service id for the Wdg_43_fs26_Service function, used when using DET */
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_ON) */
} Wdg_fs26_ServiceIdType;

/**
* @brief  Indicates the additional det errors used by the watchdog driver
*
* @implements  Wdg_fs26_ErrorIdType_enum
*/
typedef enum
{
    WDG_FS26_E_DRIVER_STATE     = 0x10U, /**< @brief API service used in wrong context (e.g. driver not initialized) */
    WDG_FS26_E_PARAM_MODE       = 0x11U, /**< @brief API service called with wrong/inconsistent parameter(s) */
    WDG_FS26_E_PARAM_CONFIG     = 0x12U, /**< @brief API service called with wrong/inconsistent parameter(s) */
    WDG_FS26_E_PARAM_TIMEOUT    = 0x13U, /**< @brief The passed timeout value is higher than the maximum timeout value*/
    WDG_FS26_E_PARAM_POINTER    = 0x14U, /**< @brief API is called with wrong pointer value (e.g. NULL_PTR) */
    WDG_FS26_E_INIT_FAILED      = 0x15U, /**< @brief Invalid configuration set selection */
} Wdg_fs26_ErrorIdType;

/**
* @brief  This enumerated type will contain the watchdog external driver's possible states
*
* @implements  Wdg_fs26_DeviceStatusType_enum
*/
typedef enum
{
    WDG_FS26_DEVICE_UNINIT       = 0x00U, /**< @brief The watchdog driver is not initialized */
    WDG_FS26_DEVICE_IDLE         = 0x01U, /**< @brief The watchdog driver is currently idle, i.e not being triggered or mode changed */
    WDG_FS26_DEVICE_BUSY         = 0x02U, /**< @brief The watchdog driver is currently busy, i.e triggered or switched between modes */
    WDG_FS26_DEVICE_INITIALIZING = 0x03U  /**< @brief The watchdog driver is currently initializing */
} Wdg_fs26_DeviceStatusType;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
/**
* @brief Typedef for DEM error management implemented by MCAL drivers
*/
typedef struct
{
    uint32 state;            /**< enabling/disabling the DEM error: Active=STD_ON/ Inactive=STD_OFF */
    Dem_EventIdType id ;     /**< ID of DEM error (0 if STD_OFF)*/
} Wdg_fs26_DemErrorType;
/**
* @brief            DEM error reporting configuration.
* @details          This structure contains information DEM error reporting.
*/
typedef struct
{
    const Wdg_fs26_DemErrorType xDisableRejected;
    const Wdg_fs26_DemErrorType xModeFailed;
} Wdg_fs26_DemConfigType;
#endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */

/**
* @brief  Defines the configuration structure
*
* @implements  Wdg_43_fs26_ConfigType_struct
*/
typedef struct
{
    /**
    @brief The number of configured channels
    */
    const WdgIf_ModeType eDefaultMode;
#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
    /**
    @brief Gpt Channel configured
    */
    const Gpt_ChannelType uTimerChannel;
    /**
    @brief The frequency of the configured timer channel
    */
    const uint32 u32TriggerSourceClock;
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */
    /**
    @brief Pointer to Watchdog Specific implementation details
    */
#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
    /**< @brief DEM error reporting configuration. */
    const Wdg_fs26_DemConfigType * pDemConfig;
#endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */
    const Wdg_fs26_Ip_ConfigType * pModeSettings[3];
} Wdg_43_fs26_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
#ifdef WDG_43_FS26_CONFIG_EXT
#define WDG_43_FS26_START_SEC_CONFIG_DATA_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
/**
* @brief Extern driver configuration structure.
*/
WDG_43_FS26_CONFIG_EXT

#define WDG_43_FS26_STOP_SEC_CONFIG_DATA_UNSPECIFIED
/**
 * @brief Include Memory mapping specification
 */
#include "Wdg_43_fs26_MemMap.h"
#endif

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#ifdef WDG_43_FS26_ROM
    #if (WDG_43_FS26_ROM == 1U)
        #define WDG_43_FS26_START_SEC_CODE
    #endif
#else
    #if (WDG_43_FS26_RAM == 0U)
        #define WDG_43_FS26_START_SEC_RAMCODE
    #endif
#endif
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/**
* @brief   This function initializes the WDG module.
* @details The @p Wdg_43_fs26_Init function shall initialize the Wdg module and the
*          watchdog hardware, i.e. it shall set the default watchdog mode and
*          timeout period as provided in the configuration set.
*
* @param[in] ConfigPtr     Pointer to configuration set.
*/
void Wdg_43_fs26_Init(const Wdg_43_fs26_ConfigType * ConfigPtr);

/**
* @brief   Switches the watchdog into the mode Mode.
* @details By choosing one of a limited number of statically configured
*          settings (e.g. toggle or window watchdog, different timeout periods)
*          the Wdg module and the watchdog hardware can be switched between the
*          following two different watchdog modes using the Wdg_43_fs26_SetMode function:
*          - WDGIF_OFF_MODE,
*          - WDGIF_SLOW_MODE,
*          - WDGIF_FAST_MODE.
*           If Wdg_43_fs26_SetMode() was called with attempt to switch from WDG_SLOW_MODE/WDG_FAST_MODE to WDG_OFF_MODE, user must be aware of the change in the SBC's pin signals (FS0B,FS1B would be asserted low)
*
* @param[in] Mode      One of the following statically configured modes:<br>
                       -# WDGIF_OFF_MODE,
*                      -# WDGIF_SLOW_MODE,
*                      -# WDGIF_FAST_MODE.
*
* @return              Std_ReturnType.
* @retval  E_OK        Mode switch executed completely and successfully.
* @retval  E_NOT_OK    The mode switch encountered errors.
*
*/
Std_ReturnType Wdg_43_fs26_SetMode(WdgIf_ModeType Mode);

#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
/**
* @brief   Reset the watchdog timeout counter according to the timeout value passed.
* @details
*
* @param[in] timeout Timeout value (milliseconds) for setting the trigger counter.
*/
void Wdg_43_fs26_SetTriggerCondition(uint16 timeout);
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */

#if (WDG_43_FS26_VERSION_INFO_API == STD_ON)

/**
* @brief   Returns the version information of the module.
* @details The Wdg_43_fs26_GetVersionInfo function shall return the version
*          information of this module. The version information includes:
*          - Module Id,
*          - Vendor Id,
*          - Vendor specific version numbers.
*
* @pre     This function is only required if the WDG_VERSION_INFO_API has to be
*          equal STD_ON.
*
* @param[in,out] versioninfo   Pointer to where to store the version
*                              information of this module.
*/
void Wdg_43_fs26_GetVersionInfo(Std_VersionInfoType * versioninfo);

#endif /* WDG_43_FS26_VERSION_INFO_API == STD_ON */

#if (WDG_43_FS26_DIRECT_SERVICE == STD_OFF)
/**
* @brief   This is the callback function for GPT .
* @details This is the function that is called by the GPT interrupt when it finishes the execution of the timer.
*
* @pre     This API has to be set up as notification for the Gpt channels that is set up for Wdg.
*/
void Wdg_43_fs26_Cbk_GptNotification0(void);
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_OFF) */

#if (WDG_43_FS26_DIRECT_SERVICE == STD_ON)
/**
* @brief   Services the Watchdog. SID is 0x05
* @details This function shall trigger the hardware. It will allow the servicing of wdg without using external hardware trigger.
*
* @pre     This API will be used if the direct service for wdg is used.
*/
void Wdg_43_fs26_Service(void);
#endif /* (WDG_43_FS26_DIRECT_SERVICE == STD_ON) */

#ifdef WDG_43_FS26_ROM
    #if (WDG_43_FS26_ROM == 1U)
        #define WDG_43_FS26_STOP_SEC_CODE
    #endif
#else
    #if (WDG_43_FS26_RAM == 0U)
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

#endif /* WDG_WDG_WDG_43_FS26_H */
/** @} */
