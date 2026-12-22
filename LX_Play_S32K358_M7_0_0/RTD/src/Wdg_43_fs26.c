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
*   @file   Wdg_43_fs26.c
*   @version 7.0.0
*
*   @brief   AUTOSAR Wdg_43_fs26 - contains the data exported by the watchdog module
*   @details Contains the information that will be exported by the module, as requested by Autosar.
*   @implements Wdg_43_fs26.c_Artifact
*
*   @addtogroup Wdg_43_fs26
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
#include "Wdg_43_fs26.h"
#include "SchM_Wdg_43_fs26.h"
#include "Wdg_43_fs26_EnvCfg.h"
#if (STD_ON == WDG_43_FS26_DEV_ERROR_DETECT)
#include "Det.h"
#endif
#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
#include "Dem.h"
#endif
#include "Wdg_43_fs26_CfgExt.h"
/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define WDG_43_FS26_VENDOR_ID_C                      43
#define WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_C       4
#define WDG_43_FS26_AR_RELEASE_MINOR_VERSION_C       9
#define WDG_43_FS26_AR_RELEASE_REVISION_VERSION_C    0
#define WDG_43_FS26_SW_MAJOR_VERSION_C               7
#define WDG_43_FS26_SW_MINOR_VERSION_C               0
#define WDG_43_FS26_SW_PATCH_VERSION_C               0

/*==================================================================================================
                                      FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and Wdg_43_fs26 header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_C != WDG_43_FS26_VENDOR_ID)
    #error "Wdg_43_fs26.c and Wdg_43_fs26.h have different vendor ids"
#endif
/* Check if current file and Wdg_43_fs26 header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION))
    #error "AutoSar Version Numbers of Wdg_43_fs26.c and Wdg_43_fs26.h are different"
#endif
/* Check if current file and Wdg_43_fs26 header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_C != WDG_43_FS26_SW_MAJOR_VERSION) || \
     (WDG_43_FS26_SW_MINOR_VERSION_C != WDG_43_FS26_SW_MINOR_VERSION) || \
     (WDG_43_FS26_SW_PATCH_VERSION_C != WDG_43_FS26_SW_PATCH_VERSION))
    #error "Software Version Numbers of Wdg_43_fs26.c and Wdg_43_fs26.h are different"
#endif

/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same vendor */
#if (WDG_43_FS26_VENDOR_ID_C != WDG_43_FS26_VENDOR_ID_CFG_EXT)
    #error "Wdg_43_fs26.c and Wdg_43_fs26_CfgExt.h have different vendor ids"
#endif
/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same Autosar version */
#if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_C    != WDG_43_FS26_AR_RELEASE_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_AR_RELEASE_REVISION_VERSION_C != WDG_43_FS26_AR_RELEASE_REVISION_VERSION_CFG_EXT))
    #error "AutoSar Version Numbers of Wdg_43_fs26.c and Wdg_43_fs26_CfgExt.h are different"
#endif
/* Check if current file and Wdg_43_fs26_CfgExt header file are of the same Software version */
#if ((WDG_43_FS26_SW_MAJOR_VERSION_C != WDG_43_FS26_SW_MAJOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_MINOR_VERSION_C != WDG_43_FS26_SW_MINOR_VERSION_CFG_EXT) || \
     (WDG_43_FS26_SW_PATCH_VERSION_C != WDG_43_FS26_SW_PATCH_VERSION_CFG_EXT))
    #error "Software Version Numbers of Wdg_43_fs26.c and Wdg_43_fs26_CfgExt.h are different"
#endif

#ifndef DISABLE_MCAL_INTERMODULE_ASR_CHECK
    #if (STD_ON == WDG_43_FS26_DEV_ERROR_DETECT)
        /* Check if current file and Det header file are of the same Autosar version */
        #if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_C != DET_AR_RELEASE_MAJOR_VERSION) || \
             (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_C != DET_AR_RELEASE_MINOR_VERSION))
            #error "AutoSar Version Numbers of Wdg_43_fs26.c and Det.h are different"
        #endif
    #endif

    #if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
        /* Check if current file and Dem header file are of the same Autosar version */
        #if ((WDG_43_FS26_AR_RELEASE_MAJOR_VERSION_C != DEM_AR_RELEASE_MAJOR_VERSION) || \
             (WDG_43_FS26_AR_RELEASE_MINOR_VERSION_C != DEM_AR_RELEASE_MINOR_VERSION))
            #error "AutoSar Version Numbers of Wdg_43_fs26.c and Dem.h are different"
        #endif
    #endif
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

/*==================================================================================================
*                                LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL CONSTANTS
==================================================================================================*/

#define WDG_43_FS26_START_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/**
*  @brief Variable that indicate the current configuration set
*/
static const Wdg_43_fs26_ConfigType * Wdg_fs26_pConfigPtr;

#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
/**
* @brief          DEM errors configuration pointer.
* @details        This is used to report DEM errors in the Wdg external driver.
*/
static const Wdg_fs26_DemConfigType * pDemConfigPtr;
#endif /* STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS */


#define WDG_43_FS26_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
#define WDG_43_FS26_START_SEC_VAR_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

/**
*  @brief Variable that indicated the state of the driver
*/
static Wdg_fs26_DeviceStatusType Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_UNINIT;

#define WDG_43_FS26_STOP_SEC_VAR_INIT_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
#endif /* STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL */

#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
#define WDG_43_FS26_START_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
/**
*  @brief Variable that indicate the watchdog timeout
*/
static Gpt_ValueType Wdg_fs26_u32Timeout;

/**
*  @brief Variable that indicated the Gpt timer period value in ms
*/
static Gpt_ValueType Wdg_fs26_u32GptPeriod;

/**
*  @brief Variable that indicated the temporary Gpt timer period value in ms
*/
static Gpt_ValueType Wdg_fs26_u32NewGptPeriod;

/**
*  @brief Variable that indicated the time elapsed from last Gpt timeout in ms
*/
static volatile Gpt_ValueType Wdg_fs26_u32ElapsedTime;

#define WDG_43_FS26_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

#define WDG_43_FS26_START_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
/**
*  @brief Variable that indicated the current mode
*/
static WdgIf_ModeType Wdg_fs26_eCurrentMode;

#define WDG_43_FS26_STOP_SEC_VAR_CLEARED_UNSPECIFIED
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

#define WDG_43_FS26_START_SEC_VAR_INIT_BOOLEAN
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"

static boolean Wdg_fs26_bSetModeRequest = FALSE;

#define WDG_43_FS26_STOP_SEC_VAR_INIT_BOOLEAN
/**
* @brief Include Memory mapping specification
*/
#include "Wdg_43_fs26_MemMap.h"
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                  LOCAL FUNCTION PROTOTYPES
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

#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
static inline Std_ReturnType Wdg_fs26_ValidateGlobalCall(const Wdg_fs26_ServiceIdType uServiceId);

static inline void Wdg_fs26_EndValidateGlobalCall(Wdg_fs26_ServiceIdType uServiceId,
                                                  Std_ReturnType eValidation);
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
static inline Std_ReturnType Wdg_fs26_ValidateTrigerCondition(void);
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
#endif /*(STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */

#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
static inline Std_ReturnType Wdg_fs26_ValidatePtrInit(const Wdg_43_fs26_ConfigType * pConfigPtr);
    #if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
        static inline Std_ReturnType Wdg_fs26_ValidateTimeout(uint16 u16Timeout);
    #endif /*STD_OFF == WDG_43_FS26_DIRECT_SERVICE*/
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
#if ((STD_ON == WDG_43_FS26_VALIDATE_PARAMS) && (STD_ON == WDG_43_FS26_VERSION_INFO_API))
static inline Std_ReturnType Wdg_fs26_ValidatePtrVersion(const Std_VersionInfoType * pVersioninfo);
#endif /* ((STD_ON == WDG_43_FS26_VALIDATE_PARAMS) && (STD_ON == WDG_43_FS26_VERSION_INFO_API)) */

static inline Std_ReturnType Wdg_fs26_ValidateMode(WdgIf_ModeType eMode,
                                                   Wdg_fs26_ServiceIdType uServiceId,
                                                   Wdg_fs26_ErrorIdType uErrorId);

static Std_ReturnType Wdg_fs26_DoSetMode(WdgIf_ModeType eMode);

static Std_ReturnType Wdg_fs26_DoInit(void);

#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
static void Wdg_fs26_Trigger(void);
static void Wdg_fs26_DoSetTimeoutOffMode(void);
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
/**
* @brief       This function validates the global call
* @details     This service is a non reentrant function used for validating the calls for functions
*              that uses all the channels - Wdg_43_fs26_Init, Wdg_43_fs26_SetMode, Wdg_43_fs26_Cbk_GptNotification0.
*
* @param[in]   uServiceId      The service id of the caller function
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidateGlobalCall(const Wdg_fs26_ServiceIdType uServiceId)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_04();
    if (WDG_FS26_INIT_ID == uServiceId)
    {
        if (WDG_FS26_DEVICE_UNINIT != Wdg_fs26_eDeviceStatus)
        {
            (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0, (uint8)uServiceId, (uint8)WDG_FS26_E_DRIVER_STATE);
            eValid = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            /* Set state to initializing (Init function). */
            Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_INITIALIZING;
        }

    }
    else
    {
        if (WDG_FS26_DEVICE_IDLE != Wdg_fs26_eDeviceStatus)
        {
            (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0, (uint8)uServiceId, (uint8)WDG_FS26_E_DRIVER_STATE);
            eValid = (Std_ReturnType)E_NOT_OK;
        }
        else
        {
            Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_BUSY;
        }
    }
    SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_04();

    return eValid;
}

/**
* @brief       This function ends the validation of the global call.
* @details     This service is a non reentrant function used for end the validation the calls for
*              functions that uses all the channels - Wdg_43_fs26_Init, Wdg_43_fs26_SetMode, Wdg_43_fs26_Cbk_GptNotification0.
*
* @param[in]   eValidation      The function call was previously validated
* @return      void
*/
static inline void Wdg_fs26_EndValidateGlobalCall(Wdg_fs26_ServiceIdType uServiceId,
                                                  Std_ReturnType eValidation)
{
    SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_05();
    /* Set idle state if call was successful. */
    if ((Std_ReturnType)E_OK == eValidation)
    {
        Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_IDLE;
    }
    else
    {
        /* Set idle state after busy. */
        if (WDG_FS26_DEVICE_BUSY == Wdg_fs26_eDeviceStatus)
        {
            Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_IDLE;
        }
        else
        {
            /* Check if driver was initialized. */
            if ((NULL_PTR == Wdg_fs26_pConfigPtr) || (WDG_FS26_INIT_ID == uServiceId))
            {
                Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_UNINIT;
            }
            else
            {
                Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_IDLE;
            }
        }
    }
    SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_05();
}
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief       This function validates the call of Wdg_ChannelSetTriggerCondition function
* @details     This service is a function used for validating the calls for
*              Wdg_ChannelSetTriggerCondition.
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidateTrigerCondition(void)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Check driver state - return error when uninitialized. */
    if ((WDG_FS26_DEVICE_UNINIT == Wdg_fs26_eDeviceStatus) || (WDG_FS26_DEVICE_INITIALIZING == Wdg_fs26_eDeviceStatus))
    {
        (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0, (uint8)WDG_FS26_SETTRIGGERCONDITION_ID, (uint8)WDG_FS26_E_DRIVER_STATE);
        eValid = (Std_ReturnType)E_NOT_OK;
    }

    return eValid;
}
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */

#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
/**
* @brief       This function validate the initialization pointer.
*
* @param[in]   ConfigPtr        Pointer to a selected configuration structure
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidatePtrInit(const Wdg_43_fs26_ConfigType * pConfigPtr)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Check configuration pointer. */
#if (WDG_43_FS26_PRECOMPILE_SUPPORT == STD_ON)
    if (NULL_PTR != pConfigPtr)
#else
    if (NULL_PTR == pConfigPtr)
#endif /* (WDG_PRECOMPILE_SUPPORT == STD_ON) */
    {
        (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0, (uint8)WDG_FS26_INIT_ID, (uint8)WDG_FS26_E_INIT_FAILED);
        eValid = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
        Wdg_fs26_eDeviceStatus = WDG_FS26_DEVICE_INITIALIZING;
    }

    return eValid;
}
    #if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief       This function validate the timeout parameter range.
*
* @param[in]   u16Timeout    timeout window
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidateTimeout(uint16 u16Timeout)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;
    uint16 u16CfgMaxTimeout = WDG_43_FS26_MAX_TIMEOUT_U16;

    /* Check if timeout value is in range. */
    if (u16Timeout > u16CfgMaxTimeout)
    {
        (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0,(uint8)WDG_FS26_SETTRIGGERCONDITION_ID,(uint8)WDG_FS26_E_PARAM_TIMEOUT);
        eValid = (Std_ReturnType)E_NOT_OK;
    }
    return eValid;
}
    #endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
#if ((STD_ON == WDG_43_FS26_VALIDATE_PARAMS) && (STD_ON == WDG_43_FS26_VERSION_INFO_API))
/**
* @brief       This function validate the version info pointer.
*
* @param[in]   versioninfo        Pointer to version info.
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidatePtrVersion(const Std_VersionInfoType * pVersioninfo)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Check version info pointer. */
    if (NULL_PTR == pVersioninfo)
    {
        (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0,(uint8)WDG_FS26_GETVERSION_ID,(uint8)WDG_FS26_E_PARAM_POINTER);
        eValid = (Std_ReturnType)E_NOT_OK;
    }

    return eValid;
}
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) && (STD_ON == WDG_43_FS26_VERSION_INFO_API) */
/**
* @brief       This function validate the mode that will be set up.
*
* @param[in]   Wdg_Mode      The watchdog mode that will be set up.
* @param[in]   uServiceId    The service id of the caller function
* @param[in]   uErrorId      The function call was previously validated
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static inline Std_ReturnType Wdg_fs26_ValidateMode(WdgIf_ModeType eMode,
                                                   Wdg_fs26_ServiceIdType uServiceId,
                                                   Wdg_fs26_ErrorIdType uErrorId)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Check mode parameter range. */
    if (!((WDGIF_OFF_MODE == eMode) || (WDGIF_FAST_MODE == eMode) || (WDGIF_SLOW_MODE == eMode)))
    {
        eValid = (Std_ReturnType)E_NOT_OK;
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
        (void)Det_ReportError((uint16)WDG_43_FS26_MODULE_ID, (uint8)0, (uint8)uServiceId, (uint8)uErrorId);
#else
        (void)uServiceId;
        (void)uErrorId;
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
    }

#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
    if ((uint32)STD_ON == pDemConfigPtr->xModeFailed.state)
    {
        if ((Std_ReturnType)E_NOT_OK == eValid)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_FAILED);
        }
        else
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_PASSED);
        }
    }
#endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */

    /* Check if off mode is allowed. */
    if (WDGIF_OFF_MODE == eMode)
    {
#if (WDG_43_FS26_DISABLE_ALLOWED == STD_OFF)
        eValid = (Std_ReturnType)E_NOT_OK;
    #if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
        if ((uint32)STD_ON == pDemConfigPtr->xDisableRejected.state)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xDisableRejected.id, DEM_EVENT_STATUS_FAILED);
        }
    #endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */
#else
    #if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
        if ((uint32)STD_ON == pDemConfigPtr->xDisableRejected.state)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xDisableRejected.id, DEM_EVENT_STATUS_PASSED);
        }
    #endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */
#endif /* (WDG_43_FS26_DISABLE_ALLOWED == STD_OFF) */
    }

    return eValid;
}

/**
* @brief       This function do set mode for device.
*
* @param[in]   Mode               Mode to set
*
* @return      The validity of the function call
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static Std_ReturnType Wdg_fs26_DoSetMode(WdgIf_ModeType eMode)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Write new watchdog settings to the device. */
    eValid = Wdg_fs26_Ip_SetMode(Wdg_fs26_pConfigPtr->pModeSettings[eMode]);
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
    if ((Std_ReturnType)E_OK == eValid)
    {
        if (WDGIF_OFF_MODE == eMode)
        {
            /* Set new timeout. */
            Wdg_fs26_DoSetTimeoutOffMode();
        }
        else
        {
            if (Wdg_fs26_pConfigPtr->pModeSettings[eMode]->u32TimerValue > Wdg_fs26_u32Timeout)
            {
                eValid = (Std_ReturnType)E_NOT_OK;
            }
            else
            {
                SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_02();
                /* Store new watchdog period. */
                Wdg_fs26_u32NewGptPeriod = (Wdg_fs26_pConfigPtr->pModeSettings[eMode]->u32TimerValue);
                Wdg_fs26_bSetModeRequest = TRUE;
                SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_02();
                if (WDGIF_OFF_MODE == Wdg_fs26_eCurrentMode)
                {
                    /* Start timer if current mode is WDGIF_OFF_MODE - Wdg_fs26_Trigger not being called. */
                    Gpt_StartTimer(Wdg_fs26_pConfigPtr->uTimerChannel, Wdg_fs26_u32NewGptPeriod);
                }
            }
        }
    }
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
    return eValid;
}

/**
* @brief       This function do set mode for device.
*
* @retval      E_OK      The function call is valid
* @retval      E_NOT_OK The function call is invalid
*/
static Std_ReturnType Wdg_fs26_DoInit(void)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
    if (Wdg_fs26_u32Timeout >= Wdg_fs26_u32GptPeriod)
    {
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
        /* Initialize watchdog on the device. */
        eValid = Wdg_fs26_Ip_Init(Wdg_fs26_pConfigPtr->pModeSettings[Wdg_fs26_pConfigPtr->eDefaultMode]);
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
    }
    else
    {
        eValid = (Std_ReturnType)E_NOT_OK;
    }
    if ((Std_ReturnType)E_OK == eValid)
    {
        /* Store default mode watchdog period. */
        Wdg_fs26_eCurrentMode = Wdg_fs26_pConfigPtr->eDefaultMode;
        /* Enable Gpt notification and start timer. */
        Gpt_EnableNotification(Wdg_fs26_pConfigPtr->uTimerChannel);
        /* Start the timer channel only if the mode is not off mode */
        if (WDGIF_OFF_MODE != Wdg_fs26_pConfigPtr->eDefaultMode)
        {
            Gpt_StartTimer(Wdg_fs26_pConfigPtr->uTimerChannel, Wdg_fs26_pConfigPtr->pModeSettings[Wdg_fs26_pConfigPtr->eDefaultMode]->u32TimerValue);
        }
    }
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
    /* Report if transition was successful or not. */
#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
    if ((uint32)STD_ON == pDemConfigPtr->xModeFailed.state)
    {
        if ((Std_ReturnType)E_NOT_OK == eValid)
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_FAILED);
        }
        else
        {
            (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_PASSED);
        }
    }
#endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */

    return eValid;
}
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief   Triggers the Watchdog.
* @details The Wdg_Cbk_GptNotification shall trigger the hardware. It is set up
*          as notification function for the Gpt timer that controls the trigger of
*          the watchdog.
*
* @pre     This API was called by Wdg_43_fs26_Cbk_GptNotification0.
*/
static void Wdg_fs26_Trigger(void)
{
    Wdg_fs26_Ip_SbcStateType eHwState;
    eHwState = Wdg_fs26_Ip_SbcState();

    if((Wdg_fs26_Ip_SbcStateType)WDG_FS26_FS_STATES_INIT_FS == eHwState)
    {
        /* Trigger watchdog immediately in INIT_FS state. */
        Wdg_fs26_Ip_Trigger();
    }
    /* Only calculate timing and implement trigger process if device is not in InitFS state */
    else if (((Wdg_fs26_Ip_SbcStateType)WDG_FS26_FS_STATES_INIT_FS < eHwState) && ((Wdg_fs26_Ip_SbcStateType)WDG_FS26_FS_STATES_INVALID != eHwState))
    {
        SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_00();
        /*Reset Time elapsed value*/
        Wdg_fs26_u32ElapsedTime = 0U;
        /* Check timeout. */
        if (Wdg_fs26_u32Timeout < Wdg_fs26_u32GptPeriod)
        {
            /* Stop Gpt timer. */
            Gpt_StopTimer(Wdg_fs26_pConfigPtr->uTimerChannel);
            SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_00();
        }
        else
        {
            /* Update timeout. */
            Wdg_fs26_u32Timeout = Wdg_fs26_u32Timeout - Wdg_fs26_u32GptPeriod;

            if (TRUE == Wdg_fs26_bSetModeRequest)
            {
                /* Stop Gpt timer. */
                Gpt_StopTimer(Wdg_fs26_pConfigPtr->uTimerChannel);
                Wdg_fs26_bSetModeRequest = FALSE;
                Wdg_fs26_u32GptPeriod = Wdg_fs26_u32NewGptPeriod;
                /* Change Gpt timeout. */
                Gpt_StartTimer(Wdg_fs26_pConfigPtr->uTimerChannel, Wdg_fs26_u32NewGptPeriod);
            }
            SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_00();

            /* Trigger watchdog. */
            Wdg_fs26_Ip_Trigger();
        }
    }
    else
    {
        /*Avoid Misra violation*/
    }
}

/**
* @brief   Set timeout value when wdg is in off mode.
*
* @pre     This API was called by Wdg_fs26_DoSetMode.
*/
static void Wdg_fs26_DoSetTimeoutOffMode(void)
{
    Gpt_ValueType uElapsedTime = (Gpt_ValueType)0U;

    Gpt_StopTimer(Wdg_fs26_pConfigPtr->uTimerChannel);
    SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_06();
    /* Read current Gpt time. */
    uElapsedTime =  Gpt_GetTimeElapsed(Wdg_fs26_pConfigPtr->uTimerChannel);
    /* Check if Roll-over occur in Gpt hardware*/
    if (Wdg_fs26_u32ElapsedTime <= uElapsedTime)
    {
        Wdg_fs26_u32ElapsedTime = uElapsedTime;
    }
    else
    {
        Wdg_fs26_u32ElapsedTime = uElapsedTime + Wdg_fs26_u32GptPeriod;
    }
    /* Set new timeout. */
    Wdg_fs26_u32Timeout = ((Gpt_ValueType)(Wdg_fs26_u32ElapsedTime) > Wdg_fs26_u32Timeout) ? 0U : (Wdg_fs26_u32Timeout - Wdg_fs26_u32ElapsedTime);
    SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_06();
}
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/
/**
* @brief   This function initializes the WDG External module.
* @details The @p Wdg_43_fs26_Init function shall initialize the Wdg External module and the
*          watchdog hardware, i.e. it shall set the default watchdog mode and
*          timeout period as provided in the configuration set.
*
* @param[in] ConfigPtr     Pointer to configuration set.
*
*/
/** @implements Wdg_43_fs26_Init_Activity */
void Wdg_43_fs26_Init(const Wdg_43_fs26_ConfigType * ConfigPtr)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    eValid = Wdg_fs26_ValidateGlobalCall(WDG_FS26_INIT_ID);

    if ((Std_ReturnType)E_OK == eValid)
    {
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */

#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
        /* Check configuration pointer. */
        eValid = Wdg_fs26_ValidatePtrInit(ConfigPtr);

        if ((Std_ReturnType)E_OK == eValid)
        {
#else
        (void)ConfigPtr;
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */

#if (STD_ON == WDG_43_FS26_PRECOMPILE_SUPPORT)
            /* Use predefined configuration pointer. */
            Wdg_fs26_pConfigPtr = &Wdg_fs26_xConfigPredefined;
            (void)ConfigPtr;
#else
            Wdg_fs26_pConfigPtr = ConfigPtr;
#endif /* STD_ON == WDG_43_FS26_PRECOMPILE_SUPPORT */

#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
            /* Get a local copy of the DEM error reporting structure. */
            pDemConfigPtr = Wdg_fs26_pConfigPtr->pDemConfig;
#endif /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */

            /* Check default mode. */
            eValid = Wdg_fs26_ValidateMode(Wdg_fs26_pConfigPtr->eDefaultMode, WDG_FS26_INIT_ID, WDG_FS26_E_PARAM_CONFIG);
            if ((Std_ReturnType)E_OK == eValid)
            {
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
                SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_01();
                /* Set watchdog timeout. */
                Wdg_fs26_u32Timeout = (Gpt_ValueType)(WDG_43_FS26_INITIAL_TIMEOUT_U16 * Wdg_fs26_pConfigPtr->u32TriggerSourceClock);
                Wdg_fs26_u32GptPeriod = (Wdg_fs26_pConfigPtr->pModeSettings[Wdg_fs26_pConfigPtr->eDefaultMode]->u32TimerValue);
                Wdg_fs26_u32ElapsedTime = 0U;
                SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_01();
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
                eValid = Wdg_fs26_DoInit();
            }
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
        }
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    }

    Wdg_fs26_EndValidateGlobalCall(WDG_FS26_INIT_ID, eValid);
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
}

/**
* @brief   Switches the watchdog into the mode Mode.
* @details By choosing one of a limited number of statically configured
*          settings (e.g. toggle or window watchdog, different timeout periods)
*          the Wdg module and the watchdog hardware can be switched between the
*          following two different watchdog modes using the Wdg_43_fs26_SetMode
*          function:<br>
           - WDGIF_OFF_MODE,
*          - WDGIF_SLOW_MODE,
*          - WDGIF_FAST_MODE.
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
/** @implements Wdg_43_fs26_SetMode_Activity */
Std_ReturnType Wdg_43_fs26_SetMode(WdgIf_ModeType Mode)
{
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    eValid = Wdg_fs26_ValidateGlobalCall(WDG_FS26_SETMODE_ID);
    if ((Std_ReturnType)E_OK == eValid)
    {
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
        /* Check mode parameter range. */
        eValid = Wdg_fs26_ValidateMode(Mode, WDG_FS26_SETMODE_ID, WDG_FS26_E_PARAM_MODE);

        if ((Std_ReturnType)E_OK == eValid)
        {
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
            if (Wdg_fs26_pConfigPtr->pModeSettings[Wdg_fs26_eCurrentMode]->u32TimerValue <= Wdg_fs26_u32Timeout)
            {
                if (Wdg_fs26_eCurrentMode != Mode)
                {
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
                    eValid = Wdg_fs26_DoSetMode(Mode);
#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
                }
            }
            else
            {
                eValid = (Std_ReturnType)E_NOT_OK;
            }

            if ((Std_ReturnType)E_OK == eValid)
            {
                /* Store current mode */
                Wdg_fs26_eCurrentMode = Mode;
            }
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */
            /* Report if transition was successful or not. */
#if (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS)
            if ((uint32)STD_ON == pDemConfigPtr->xModeFailed.state)
            {
                if ((Std_ReturnType)E_NOT_OK == eValid)
                {
                    (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_FAILED);
                }
                else
                {
                    (void)Dem_SetEventStatus((Dem_EventIdType)pDemConfigPtr->xModeFailed.id, DEM_EVENT_STATUS_PASSED);
                }
            }
#endif  /* (STD_OFF == WDG_43_FS26_DISABLE_DEM_REPORT_ERROR_STATUS) */
        }
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    }

    Wdg_fs26_EndValidateGlobalCall(WDG_FS26_SETMODE_ID, eValid);
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
    return eValid;
}

#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief   Reset the watchdog timeout counter according to the timeout value passed.
* @details
*
* @param[in] timeout Timeout value (milliseconds) for setting the trigger counter.
*
*/
/** @implements Wdg_43_fs26_SetTriggerCondition_Activity */
void Wdg_43_fs26_SetTriggerCondition(uint16 timeout)
{
    Gpt_ValueType uElapsedTime = (Gpt_ValueType)0U;
#if ((STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) || (STD_ON == WDG_43_FS26_VALIDATE_PARAMS))
    Std_ReturnType eValid = (Std_ReturnType)E_OK;
#endif
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
        /* Check driver state. */
        eValid = Wdg_fs26_ValidateTrigerCondition();

        if ((Std_ReturnType)E_OK == eValid)
        {
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
            /* Check timeout parameter range. */
            eValid = Wdg_fs26_ValidateTimeout(timeout);

            if ((Std_ReturnType)E_OK == eValid)
            {
#endif
                SchM_Enter_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_03();
                /* Read current Gpt time. */
                uElapsedTime =  Gpt_GetTimeElapsed(Wdg_fs26_pConfigPtr->uTimerChannel);
                /* Check if Roll-over occur in Gpt hardware*/
                if (Wdg_fs26_u32ElapsedTime <= uElapsedTime)
                {
                    Wdg_fs26_u32ElapsedTime = uElapsedTime;
                }
                else
                {
                    Wdg_fs26_u32ElapsedTime = uElapsedTime + Wdg_fs26_u32GptPeriod;
                }
                /* Stop timer if timed out, otherwise set new timeout. */
                if (((Gpt_ValueType)(Wdg_fs26_u32ElapsedTime) > Wdg_fs26_u32Timeout) || ((uint16)0 == timeout))
                {
                    Wdg_fs26_u32Timeout = (Gpt_ValueType)0U;
                    Gpt_StopTimer(Wdg_fs26_pConfigPtr->uTimerChannel);
                }
                else
                {
                    Wdg_fs26_u32Timeout = (Gpt_ValueType)((Gpt_ValueType)timeout * Wdg_fs26_pConfigPtr->u32TriggerSourceClock) + Wdg_fs26_u32ElapsedTime;
                }
                SchM_Exit_Wdg_43_fs26_WDG_EXCLUSIVE_AREA_03();
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
            }
#endif
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
        }
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
}
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */

#if (STD_ON == WDG_43_FS26_VERSION_INFO_API)

/**
* @brief   Returns the version information of the module.
* @details The Wdg_43_fs26_GetVersionInfo function shall return the version
*          information of this module. The version information includes:
*          - Module Id,
*          - Vendor Id,
*          - Vendor specific version numbers.
*
* @pre     This function is only required if the WDG_43_FS26_VERSION_INFO_API has to be equal STD_ON.
*
* @param[in,out] versioninfo   Pointer to where to store the version information of this module.
*
*/
/** @implements Wdg_43_fs26_GetVersionInfo_Activity */
void Wdg_43_fs26_GetVersionInfo(Std_VersionInfoType * versioninfo)
{
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    /* Check versioninfo pointer. */
    eValid = Wdg_fs26_ValidatePtrVersion(versioninfo);

    /* Store version information. */
    if ((Std_ReturnType)E_OK == eValid)
    {
#endif /*(STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
        versioninfo->vendorID         = (uint16)WDG_43_FS26_VENDOR_ID;
        versioninfo->moduleID         = (uint8)WDG_43_FS26_MODULE_ID;
        versioninfo->sw_major_version = (uint8)WDG_43_FS26_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = (uint8)WDG_43_FS26_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = (uint8)WDG_43_FS26_SW_PATCH_VERSION;
#if (STD_ON == WDG_43_FS26_VALIDATE_PARAMS)
    }
#endif /*(STD_ON == WDG_43_FS26_VALIDATE_PARAMS) */
}
#endif /*(STD_ON == WDG_43_FS26_VERSION_INFO_API) */

#if (STD_OFF == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief   This is the callback function for GPT .
* @details This is the function that is called by the GPT interrupt when it finishes the execution of the timer.
*
* @pre     This API has to be set up as notification for the Gpt channels that is set up for Wdg.
*/
/** @implements Wdg_43_fs26_Cbk_GptNotification0_Activity */
void Wdg_43_fs26_Cbk_GptNotification0(void)
{
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    Std_ReturnType eValid = (Std_ReturnType)E_OK;

    eValid = Wdg_fs26_ValidateGlobalCall(WDG_FS26_GPTNOTIFICATION0_ID);

    if ((Std_ReturnType)E_OK == eValid)
    {
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
        /* Trigger watchdog. */
        Wdg_fs26_Trigger();
#if (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL)
    }

    Wdg_fs26_EndValidateGlobalCall(WDG_FS26_GPTNOTIFICATION0_ID, eValid);
#endif /* (STD_ON == WDG_43_FS26_VALIDATE_GLOBAL_CALL) */
}
#endif /* (STD_OFF == WDG_43_FS26_DIRECT_SERVICE) */

#if (STD_ON == WDG_43_FS26_DIRECT_SERVICE)
/**
* @brief   Services the Watchdog.
* @details This function shall trigger the hardware. It will allow the servicing of wdg without using external hardware trigger.
*
* @pre     This API will be used if the direct service for wdg is used.
*/
void Wdg_43_fs26_Service(void)
{
        /* Trigger watchdog. */
        Wdg_fs26_Ip_Trigger();
}
#endif /* (STD_ON == WDG_43_FS26_DIRECT_SERVICE) */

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
