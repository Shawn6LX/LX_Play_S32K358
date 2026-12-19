/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (FS26), OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V2.0.0
==================================================================================================*/
/**
*   @file       sbc.h
*   @brief      FS26 system basis chip monitor, built on the RTD CDD_Sbc_fs26 driver.
*   @details    The module does not drive the SPI bus by itself. Every access goes
*               through the RTD interfaces of CDD_Sbc_fs26:
*                 - Sbc_fs26_Init / Sbc_fs26_InitDevice        (Integration Manual, ch. 4.1)
*                 - Sbc_fs26_WdRefresh                          (watchdog challenger)
*                 - Sbc_fs26_ReadRegister / WriteRegister       (register level access)
*                 - Sbc_fs26_GetFaultErrorCounterValue          (fault error counter)
*                 - Sbc_fs26_FsxbRelease                        (FS0B release sequence)
*                 - Sbc_fs26_SetOperatingMode / SetAmux / SetLDT / SetWakeup / SetRegulatorState
*                 - Sbc_fs26_GetDeviceState / PerformAbist2Check
*               Only the requirement driven supervision around those calls lives here.
*               The requirements are taken from Docs/SBC_Reqs_List.xlsx, each function
*               carries the matching SSR-SbcMon-xxx identifier.
*   @author     Shawn.Liu
*   @version    V2.0
*   @date       2026-12-14
*
*   @{
*/

#ifndef  __SBC_H
#define  __SBC_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                         INCLUDE FILES
==================================================================================================*/
#include "CDD_Sbc_fs26.h"
/*==================================================================================================
*                                       DEFINES AND MACROS
==================================================================================================*/
/**
* @brief   Compile in the SBC monitor at all.
*/
#define SBC_MODULE_ENABLE                   (STD_ON)

/* Leave INIT_FS open in the default Debug_RAM configuration. */
#ifndef SBC_INIT_DEVICE
#define SBC_INIT_DEVICE                     (STD_OFF)
#endif
#if (STD_ON == SBC_INIT_DEVICE) && ((STD_OFF == SBC_FS26_CLOSE_INITFS_ENABLED) || \
                                    (STD_ON == SBC_FS26_DISABLE_WDG_TIMER) || \
                                    (STD_ON == SBC_FS26_EXTERNAL_WDG_USED))
#error "SBC_INIT_DEVICE requires the FS26 CDD to close INIT_FS and manage the watchdog."
#endif

/* Application monitoring periods and thresholds from the SBC requirements. */
#define SBC_FS0B_MONITOR_MS                 (500U)     /* SSR-SbcMon-002 */
#define SBC_SAFETY_MONITOR_MS               (50U)      /* SSR-SbcMon-014/016 */
#define SBC_TSD_MONITOR_MS                  (100U)     /* SSR-SbcMon-020 */
#define SBC_TSD_LIMIT                       (7U)        /* SSR-SbcMon-020 */
#define SBC_CRC_LIMIT                       (3U)        /* SSR-SbcMon-019 */
#define SBC_MCU_RESET_LIMIT                 (6U)        /* SSR-SbcMon-009 */

/* Board-specific device ID. */
#define SBC_DEV_ID_EXPECTED_U8              (0x10U)

/* Latched requests. The application owns system shutdown. */
#define SBC_SHUTDOWN_RESET_LIMIT            (0x01U)
#define SBC_SHUTDOWN_DEBUG_MODE             (0x02U)
#define SBC_SHUTDOWN_RAIL                   (0x04U)
#define SBC_SHUTDOWN_FAULT_LIMIT            (0x08U)
#define SBC_SHUTDOWN_ABIST                  (0x10U)
#define SBC_SHUTDOWN_TEMPERATURE            (0x20U)
/*==================================================================================================
*                              TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*!
 * @brief   MCU reset cause reported by RGM, SSR-SbcMon-001.
 */
typedef enum
{
    SBC_RESET_UNKNOWN = 0U,     /*!< Mcu_GetResetReason was undefined, or the MCU is not initialized. */
    SBC_RESET_PIN_RSTB,         /*!< External reset through the MCU reset pin. */
    SBC_RESET_DEBUG,            /*!< JTAG reset or debug functional reset, debugger. */
    SBC_RESET_SOFTWARE,         /*!< Software functional or destructive reset. */
    SBC_RESET_POWER_ON,         /*!< Power-on reset. */
    SBC_RESET_MULTIPLE,         /*!< More than one reset source logged. */
    SBC_RESET_OTHER             /*!< Any other reset source. */
} Sbc_ResetCauseType;

typedef enum
{
    SBC_RSTB_UNDETERMINED = 0U,
    SBC_RSTB_NOT_ATTRIBUTED,
    SBC_RSTB_ATTRIBUTED
} Sbc_RstbAttributionType;

/*!
 * @brief   Snapshot of the SBC monitor.
 */
typedef struct
{
    Std_ReturnType          eInitResult;        /*!< Result of Sbc_fs26_Init. */
    Std_ReturnType          eInitDeviceResult;  /*!< Result of Sbc_fs26_InitDevice, E_NOT_OK when skipped. */
    Sbc_fs26_DeviceState    eDevState;          /*!< Last FS_STATES decoded state. */
    uint16                  u16DeviceId;        /*!< M_DEVICEID, see SBC_FS26_M_DEV_ID_MASK. */
    uint16                  u16ProgId;          /*!< M_PROGID. */
    uint16                  u16GrlFlags;        /*!< Last FS_GRL_FLAGS. */
    uint16                  u16SafeIos1;        /*!< Last FS_SAFE_IOS_1. */
    uint16                  u16BootSafeIos1;    /*!< FS_SAFE_IOS_1 before clearing startup flags. */
    uint16                  u16BootGrlFlags;
    uint16                  u16BootDiagSafety1;
    uint16                  u16BootDiagSafety2;
    uint16                  u16BootOvuvStatus;
    uint32                  u32McuResetRaw;
    uint16                  u16SafeInputs;      /*!< Last FS_I_SAFE_INPUTS, FCCU configuration evidence. */
    uint16                  u16DiagSafety2;     /*!< FCCU diagnostics and live pin levels. */
    uint16                  u16Fssm;            /*!< Latest FS_I_FSSM. */
    uint16                  u16Fs0bGrlFlags;    /*!< Diagnostic reason captured during FS0B assertion. */
    uint16                  u16Fs0bDiagSafety1;
    uint16                  u16Fs0bDiagSafety2;
    uint16                  u16Fs0bOvuvStatus;
    uint16                  u16OvuvStatus;      /*!< Latest rail fault detail. */
    uint16                  u16ComFlg;          /*!< Last M_COM_FLG. */
    uint16                  u16ThermalStatus;   /*!< Last M_STATUS, including live TWARN_S. */
    uint16                  u16McuResetCount;   /*!< Warm resets retained in FS26 M_MEMORY1. */
    uint16                  u16WdgWindowMs;     /*!< Window configured in RTD. */
    uint8                   u8FaultCounter;     /*!< Last fault error counter value. */
    uint8                   u8FaultCounterLimit;/*!< Active limit decoded from FS_I_FSSM. */
    uint8                   u8ShutdownRequests; /*!< SBC_SHUTDOWN_* bit mask. */
    boolean                 bWatchdogServiceable;
    boolean                 bWatchdogEnabled;   /*!< TRUE once INIT_FS has been closed. */
    boolean                 bRSTBEvent;         /*!< FS26 RSTB_EVENT (latched). */
    boolean                 bExtRSTB;           /*!< FS26 External Reset. */
    Sbc_ResetCauseType      eResetCause;        /*!< SSR-SbcMon-001: reset cause from Mcu_GetResetReason(). */
    Sbc_RstbAttributionType eRstbAttribution;   /*!< RGM and SPI evidence. Attribution assumes a connected RSTB path. */
    Std_ReturnType          eBootResetReadResult;
    Std_ReturnType          eBootResetClearResult;
    Std_ReturnType          eBootDiagnosticsResult;
    Std_ReturnType          eMcuResetCountResult;
    boolean                 bInitDeviceRequested; /*!< TRUE once Sbc_fs26_InitDevice was called. */
    boolean                 bDeviceStateValid;
    boolean                 bDebugMode;         /*!< FS_STATES.DBG_MODE. */
    boolean                 bAbistAlarm;
    boolean                 bSafeInputsMatchRtd;
    boolean                 bFaultConfigMatchesRtd;
    boolean                 bFccuDiagValid;
    boolean                 bFccuPairFault;
    boolean                 bFccu1High;
    boolean                 bFccu2High;
    boolean                 bFs0bAsserted;
    boolean                 bFs0bReasonValid;
    boolean                 bSafetyDiagAlarm;
    boolean                 bRstbPathChecked;   /*!< SSR-SbcMon-008 done. */
    boolean                 bRstbPathOk;        /*!< SSR-SbcMon-008 result. */
    boolean                 bFs0bPathChecked;   /*!< SSR-SbcMon-010 done. */
    boolean                 bFs0bPathOk;        /*!< SSR-SbcMon-010 result. */
    boolean                 bCrcAlarm;          /*!< SSR-SbcMon-019: too many consecutive SPI CRC errors. */
    boolean                 bTsdAlarm;          /*!< SSR-SbcMon-020: thermal warning persisted. */
    boolean                 bFaultLimitReached; /*!< SSR-SbcMon-016: fault counter reached the limit. */
    boolean                 bRailAlarm;         /*!< SSR-SbcMon-014: voltage monitoring reported a fault. */
    uint32                  u32RefreshCnt;      /*!< Watchdog refreshes requested. */
    uint32                  u32RefreshErrCnt;   /*!< Watchdog refreshes refused or reported bad. */
    uint32                  u32GrlFaultCnt;     /*!< Refresh intervals with a refresh or diagnostic fault. */
    uint32                  u32CrcErrStreak;    /*!< Current consecutive SPI error streak. */
    uint32                  u32CrcErrCnt;       /*!< Total SPI error samples. */
    uint32                  u32Fs0bAssertCnt;   /*!< FS0B assertions seen by the 500 ms monitor. */
    uint32                  u32TsdStreak;       /*!< Current consecutive thermal warning streak. */
} Sbc_InfoType;
/*==================================================================================================
*                                     FUNCTION PROTOTYPES
==================================================================================================*/
/*!
 * @brief       Initialise the FS26 driver and the supervision.
 * @details     Integration Manual chapter 4.1 order: MCU, Port, Mcl and Spi are up
 *              before this call, then Sbc_fs26_Init() -> (optional InitDevice()).
 *              Reads the identification, the reset cause, the fail-safe flags and
 *              the FCCU configuration, then optionally closes INIT_FS.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void);

/*!
 * @brief       Cyclic supervision, call it from the SBC task.
 * @details     One call performs, at the configured periods: watchdog refresh plus
 *              safety diagnostic read (SSR-SbcMon-003/015/019), FS0B monitor
 *              (SSR-SbcMon-002), rail and fault error counter monitor
 *              (SSR-SbcMon-014/016), and thermal monitor (SSR-SbcMon-020).
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void);

/*!
 * @brief       Refresh the external watchdog once.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the refresh, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RefreshWatchdog(void);

/*!
 * @brief       Close the INIT_FS window and start the watchdog.
 * @details     Uses Sbc_fs26_InitDevice() once the device is in INIT_FS and
 *              the RTD watchdog configuration supports the service task.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the device reached NORMAL_FS, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_CloseInitFs(void);

/*!
 * @brief       Disable the watchdog, debug only.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_DisableWatchdog(void);

/*!
 * @brief       Read one FS26 register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: TRUE for the fail-safe map, FALSE for the main map.
 * @param[in]   u8Addr: register address.
 * @param[out]  pData: register content.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReadReg(boolean bIsFailSafe, uint8 u8Addr, uint16 *pData);

/*!
 * @brief       Write one FS26 register through the RTD driver.
 *
 * @param[in]   bIsFailSafe: TRUE for the fail-safe map, FALSE for the main map.
 * @param[in]   u8Addr: register address.
 * @param[in]   u16Data: value to write.
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_WriteReg(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data);

/*!
 * @brief       Read the fault error counter. SSR-SbcMon-011/016.
 *
 * @param[in]   void
 * @param[out]  pCounter: counter value.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetFaultCounter(uint8 *pCounter);

/*!
 * @brief       Release the fail-safe outputs (FS0B) through the RTD sequence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the SBC accepted the release, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ReleaseFs0b(void);

/*!
 * @brief       RSTB path self-check. SSR-SbcMon-008.
 * @details     Stores a key in M_MEMORY0 and requests RSTB assertion. At the next
 *              boot the key is evaluated with the MCU and FS26 reset evidence.
 *              If the request returns without an MCU reset, the check fails.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_RstbPathCheck(void);

/*!
 * @brief       FS0B path self-check. SSR-SbcMon-010.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the path was proven, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_Fs0bPathCheck(void);

/*!
 * @brief       Read the whole supervision snapshot.
 * @details     The snapshot contains evidence for CAN reporting and latched
 *              shutdown requests. Call from the SBC task context.
 *
 * @param[in]   void
 * @param[out]  pInfo: destination, must not be NULL_PTR.
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo);

/*!
 * @brief       Text of a device state, for logging and CLI output.
 *
 * @param[in]   eState: device state.
 * @param[out]  void
 *
 * @return      Read only string, never NULL_PTR.
 */
const char *Sbc_StateName(Sbc_fs26_DeviceState eState);

/*!
 * @brief       Clear the FS26 RSTB event, external reset and pad diagnostic flags.
 * @details     Uses write-one-to-clear bits after capturing the startup evidence.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK on success, E_NOT_OK otherwise.
 */
Std_ReturnType Sbc_ClearResetFlags(void);

/*!
 * @brief       Text of a reset cause.
 *
 * @param[in]   eCause: reset cause.
 * @param[out]  void
 *
 * @return      Read only string, never NULL_PTR.
 */
const char *Sbc_ResetCauseName(Sbc_ResetCauseType eCause);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /*  __SBC_H */
