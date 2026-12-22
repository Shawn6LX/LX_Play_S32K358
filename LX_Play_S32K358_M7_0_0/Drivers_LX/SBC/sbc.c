/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
==================================================================================================*/
/**
*   @file       sbc.c
*   @brief      FS26 initialization, startup diagnostics and cyclic supervision.
*
*   @{
*/
/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sbc.h"
#include "CDD_Sbc_fs26.h"
#include "CDD_Sbc_fs26_Regs.h"
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/*!
 * @brief   Device information and saved startup and runtime diagnostic evidence.
 */
static Sbc_InfoType Sbc_xInfo =
{
    .eInitStage         = SBC_INIT_IDLE,
    .u16FsStates        = 0x0U,
    .u8FaultCounter     = 0xFFU,
    .eMcuRstReason      = MCU_RESET_UNDEFINED,
    .u16BootSafeIos1    = 0U,
    .eRstbAttr          = SBC_SIG_UNKNOWN,
    .eFs0bAttr          = SBC_SIG_UNKNOWN,
    .bFs0bLatched       = FALSE,
    .u16Fs0bGrlFlags    = 0U,
    .u16Fs0bReason      = 0U,
    .bWdgFreshErr       = FALSE,   /* Flag: a watchdog refresh failed since boot (FALSE = OK). */
};

/*!
 * @brief   Results of the startup and runtime diagnostic operations.
 */
static Sbc_ResultType Sbc_xResult =
{
    .eSbcInit       = E_NOT_OK,
    .eStateRead     = E_NOT_OK,
    .eFaultRead     = E_NOT_OK,
    .eResetRead     = E_NOT_OK,
    .eRstbClear    = E_NOT_OK,
};
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Clear the latched RSTB event flags by W1C(write one to clear).
 * @details     Clears FS_SAFE_IOS_1 RSTB_EVENT / EXT_RSTB only when observed set,
 *              retaining the other diagnostics, and verifies the write by readback.
 *
 * @param[in]   u16PreSafeIos1: FS_SAFE_IOS_1 snapshot taken before clearing.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_RSTB_W1C(uint16 u16PreSafeIos1)
{
    Std_ReturnType eResult;
    uint16 u16ClearMask;
    uint16 u16NewSafeIos1;

    u16ClearMask = u16PreSafeIos1 & (SBC_FS26_FS_RSTB_EVENT_MASK | SBC_FS26_FS_EXT_RSTB_MASK);

    Sbc_xResult.eRstbClear = E_OK;
    if (0U != u16ClearMask)
    {
        /* Clear only observed events, retain diagnostics. */
        Sbc_xResult.eRstbClear = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                                                             u16ClearMask);
        if (E_OK == Sbc_xResult.eRstbClear)
        {
            /* Double confirm whether Clear has been commited to SBC.  */
            eResult = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16NewSafeIos1);
            if ((E_OK == eResult) && (0U != (u16NewSafeIos1 & u16ClearMask)))
            {
                Sbc_xResult.eRstbClear = E_NOT_OK;
            }
        }
    }
}

/*!
 * @brief       Clear the latched FS0B short diagnostic by W1C(write one to clear).
 * @details     Clears FS_SAFE_IOS_1 FS0B_DIAG only when observed set, after the
 *              assertion reason has been captured, so a later short is detected
 *              again. Verifies the write by readback.
 *
 * @param[in]   u16PreSafeIos1: FS_SAFE_IOS_1 snapshot taken before clearing.
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_FS0B_W1C(uint16 u16PreSafeIos1)
{
    Std_ReturnType eResult;
    uint16 u16ClearMask;
    uint16 u16NewSafeIos1;

    /* Only the FS0B short latch, and only when it is set. */
    u16ClearMask = u16PreSafeIos1 & SBC_FS26_FS_FS0B_DIAG_MASK;

    Sbc_xResult.eFs0bClear = E_OK;
    if (0U != u16ClearMask)
    {
        /* Clear the observed latch, retain the other diagnostics. */
        Sbc_xResult.eFs0bClear = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                                                        u16ClearMask);
        if (E_OK == Sbc_xResult.eFs0bClear)
        {
            /* Double confirm whether Clear has been committed to the SBC. */
            eResult = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16NewSafeIos1);
            if ((E_OK == eResult) && (0U != (u16NewSafeIos1 & u16ClearMask)))
            {
                Sbc_xResult.eFs0bClear = E_NOT_OK;
            }
        }
    }
}

/*!
 * @brief       Determine whether the MCU reset was caused by the FS26 RSTB output.
 * @details     SSR-SbcMon-001. Correlates the MCU reset reason with FS_SAFE_IOS_1
 *              before INIT_FS operations can change the reset evidence. Clears
 *              observed RSTB event flags and checks the readback.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Check_RSTB(void)
{
    Sbc_xResult.eResetRead = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                                                   &Sbc_xInfo.u16BootSafeIos1);
    if (E_OK != Sbc_xResult.eResetRead)
    {
        return;
    }

    /* Correlate the MCU external reset reason with the FS26 RSTB event. */
    if ((MCU_F_EXR_RESET == Sbc_xInfo.eMcuRstReason) &&
        (0U != (Sbc_xInfo.u16BootSafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK)))
    {
        Sbc_xInfo.eRstbAttr = SBC_SIG_ASSERTED;
        Sbc_RSTB_W1C(Sbc_xInfo.u16BootSafeIos1);
    }
    else if ((MCU_NO_RESET_REASON != Sbc_xInfo.eMcuRstReason) &&
             (MCU_RESET_UNDEFINED != Sbc_xInfo.eMcuRstReason) &&
             (MCU_MULTIPLE_RESET_REASON != Sbc_xInfo.eMcuRstReason))
    {
        Sbc_xInfo.eRstbAttr = SBC_SIG_NOT_ASSERTED;
    }
    else
    {
        Sbc_xInfo.eRstbAttr = SBC_SIG_UNKNOWN;
    }
}

/*!
 * @brief       Capture the fail-safe diagnostics behind an FS0B assertion.
 * @details     SSR-SbcMon-002. Reads FS_GRL_FLAGS, FS_STATES and FS_SAFE_IOS_1 and
 *              accumulates the matching SBC_FS0B_REASON_* bits into
 *              Sbc_xInfo.u16Fs0bReason, so evidence survives even when the source
 *              flags clear between samples.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_FS0B_ReadReason(void)
{
    uint16 u16FsGrlFlags = 0U;
    uint16 u16FsStates = 0U;
    uint16 u16FsIos1 = 0U;
    uint16 reason = SBC_FS0B_REASON_NONE;

    /* Gather state/reason from Register: FS_GRL_FLAGS */
    if(E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_GRL_FLAGS_ADDR, &u16FsGrlFlags))
    {
        Sbc_xInfo.u16Fs0bGrlFlags = u16FsGrlFlags;
        if ((u16FsGrlFlags & SBC_FS26_FS_FS_COM_G_MASK) == SBC_FS26_FS_FS_COM_G_FAILURE)
        {
            reason |= SBC_FS0B_REASON_SPI_COMM;
        }
        if ((u16FsGrlFlags & SBC_FS26_FS_FS_WD_G_MASK) == SBC_FS26_FS_FS_WD_G_BAD_REFRESH)
        {
            reason |= SBC_FS0B_REASON_WATCHDOG;
        }
        if ((u16FsGrlFlags & SBC_FS26_FS_FS_IO_G_MASK) == SBC_FS26_FS_FS_IO_G_FAILURE)
        {
            reason |= SBC_FS0B_REASON_SAFE_IO;
        }
        if ((u16FsGrlFlags & SBC_FS26_FS_FS_REG_OVUV_G_MASK) == SBC_FS26_FS_FS_REG_OVUV_G_FAILURE)
        {
            reason |= SBC_FS0B_REASON_REG_OVUV;
        }
    }
    /* Gather state/reason from Register: FS_STATES */
    if(E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_STATES_ADDR, &u16FsStates))
    {
        if ((u16FsStates & SBC_FS26_FS_REG_CORRUPT_MASK) == SBC_FS26_FS_REG_CORRUPT_ERROR)
        {
            reason |= SBC_FS0B_REASON_REG_CORRUPT;
        }
        if ((u16FsStates & SBC_FS26_FS_OTP_CORRUPT_MASK) == SBC_FS26_FS_OTP_CORRUPT_ERROR)
        {
            reason |= SBC_FS0B_REASON_OTP_CORRUPT;
        }
        if ((u16FsStates & SBC_FS26_FS_DBG_MODE_MASK) == SBC_FS26_FS_DBG_MODE_DEBUG)
        {
            reason |= SBC_FS0B_REASON_DEBUG_MODE;
        }
    }
    /* Gather state/reason from Register: FS_SAFE_IOS_1 */
    if(E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16FsIos1))
    {
        if ((u16FsIos1 & SBC_FS26_FS_FS0B_DIAG_MASK) == SBC_FS26_FS_FS0B_DIAG_SHORT)
        {
            reason |= SBC_FS0B_REASON_FS0B_SHORT;
        }
    }

    Sbc_xInfo.u16Fs0bReason |= reason;
}

/*!
 * @brief       Sample the FS0B pad level and record an assertion.
 * @details     SSR-SbcMon-002. Reads FS_SAFE_IOS_1 and, when the active-low FS0B pad
 *              is asserted, latches the event, captures the reason and clears the
 *              short diagnostic. A failed read marks the level as unknown.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Check_FS0B(void)
{
    uint16 u16SafeIos1;

    /* The RTD driver must be initialized, even if device initialization failed. */
    if (SBC_INIT_ENTER_INIT_FS > Sbc_xInfo.eInitStage)
    {
        return;
    }

    if (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16SafeIos1))
    {
        Sbc_xInfo.eFs0bAttr = SBC_SIG_UNKNOWN;
        return;
    }

    /* FS0B is active low. FS0B_SNS reports the actual pad level. */
    if(SBC_FS26_FS_FS0B_SNS_LOW == (u16SafeIos1 & SBC_FS26_FS_FS0B_SNS_MASK))
    {
        Sbc_xInfo.eFs0bAttr = SBC_SIG_ASSERTED;
        Sbc_xInfo.bFs0bLatched = TRUE;
        Sbc_FS0B_ReadReason();
        // CAN Report
        Sbc_FS0B_W1C(u16SafeIos1);
    }
    else
    {
        Sbc_xInfo.eFs0bAttr = SBC_SIG_NOT_ASSERTED;
    }
}

/*!
 * @brief       Process watchdog service and SPI diagnostics in the 10 ms task.
 * @details     SSR-SbcMon-015: Service the watchdog within the configured window.
 *              SSR-SbcMon-003: Read safety diagnostics after each watchdog refresh
 *              and report diagnostic faults over CAN within 1000 ms.
 *              SSR-SbcMon-019: Check SPI CRC status at each refresh interval
 *              and report errors exceeding SbcMon_CrcCnt consecutive cycles
 *              over CAN within 1000 ms.
 *              The 10 ms task is the scheduling base for watchdog service.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_10ms(void)
{
}

/*!
 * @brief       Monitor power supply rails and the fault error counter every 50 ms.
 * @details     SSR-SbcMon-014: Monitor critical voltage deviations and request
 *              system shutdown within 100 ms if detected.
 *              SSR-SbcMon-016: Read the watchdog fault error counter via SPI and
 *              request system shutdown within 100 ms if it reaches its limit.
 *              The 50 ms polling period follows the reference SBC monitor.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_50ms(void)
{
}

/*!
 * @brief       Monitor the SBC die temperature every 100 ms.
 * @details     SSR-SbcMon-020: Read the temperature via SPI and request system
 *              shutdown within 1000 ms if the critical safety threshold is
 *              exceeded for seven consecutive cycles.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_100ms(void)
{
}

/*!
 * @brief       Monitor the FS0B signal every 500 ms.
 * @details     SSR-SbcMon-002: Check the FS0B status, read the reason via SPI
 *              when FS0B is asserted, and retain the diagnostic evidence.
 *              The CAN application shall report the captured reason within
 *              1000 ms of FS0B assertion.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_500ms(void)
{
    Sbc_Check_FS0B();
}
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialize the FS26 and bring it into NORMAL_FS.
 * @details     Initialize the CDD, capture reset evidence, enter INIT_FS and let
 *              RTD configure the device. Verify FS0B release and the final state.
 *              The startup sequence is performed once per MCU boot.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_Init(void)
{
    Std_ReturnType eResult;
    uint16 u16FsState;
    uint16 u16RegFsSt;

    /* Preserve the startup result and prevent repeated CDD initialization. */
    if (SBC_INIT_IDLE != Sbc_xInfo.eInitStage)
    {
        return;
    }

    Sbc_xInfo.eMcuRstReason = Mcu_GetResetReason();

    Sbc_xInfo.eInitStage = SBC_INIT_DRIVER;
#if (STD_ON == SBC_FS26_PRECOMPILE_SUPPORT)
    eResult = Sbc_fs26_Init(NULL_PTR);
#else
    eResult = Sbc_fs26_Init(&Sbc_fs26_xConfigPredefined);
#endif
    if (E_OK != eResult)
    {
        return;
    }

    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_RESET;
    Sbc_Check_RSTB();

    /* Open INIT_FS, including when only the MCU has been reset. */
    Sbc_xInfo.eInitStage = SBC_INIT_ENTER_INIT_FS;
    if (E_OK != Sbc_fs26_GotoInitFS())
    {
        return;
    }

    /* RTD performs BIST checks, INIT register configuration, the first
     * watchdog refresh, fault counter clearing and Debug mode exit.
     */
    Sbc_xInfo.eInitStage = SBC_INIT_DEVICE;
    if (E_OK != Sbc_fs26_InitDevice())
    {
        return;
    }

    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_FS0B;
    Sbc_xResult.eStateRead = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_STATES_ADDR, &u16RegFsSt);
    if (E_OK != Sbc_xResult.eStateRead)
    {
        return;
    }
    Sbc_xInfo.u16FsStates = u16RegFsSt;
    u16FsState = u16RegFsSt & SBC_FS26_FS_FS_STATES_MASK;
    Sbc_xResult.eFaultRead = Sbc_fs26_GetFaultErrorCounterValue(&Sbc_xInfo.u8FaultCounter);
    if ((E_OK != Sbc_xResult.eFaultRead) ||
        (0U != Sbc_xInfo.u8FaultCounter) ||
        ((SBC_FS26_FS_FS_STATES_FS0B_ASSERT != u16FsState) &&
         (SBC_FS26_FS_FS_STATES_NORMAL_FS != u16FsState)) ||
        (0U != (u16RegFsSt & SBC_FS26_FS_DBG_MODE_MASK)))
    {
        return;
    }
    /* RTD computes the release key and waits for FS0B to release. */
    Sbc_xInfo.eInitStage = SBC_INIT_RELEASE;
    eResult = Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);

    Sbc_xResult.eStateRead = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_STATES_ADDR, &u16RegFsSt);
    if (E_OK == Sbc_xResult.eStateRead)
    {
        Sbc_xInfo.u16FsStates = u16RegFsSt;
    }
    if (E_OK != eResult)
    {
        return;
    }

    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_NORMAL;
    if ((E_OK != Sbc_xResult.eStateRead) ||
        (SBC_FS26_FS_FS_STATES_NORMAL_FS != (u16RegFsSt & SBC_FS26_FS_FS_STATES_MASK)) ||
        (0U != (u16RegFsSt & SBC_FS26_FS_DBG_MODE_MASK)))
    {
        return;
    }
    Sbc_xInfo.eInitStage = SBC_INIT_DONE;
    Sbc_xResult.eSbcInit = E_OK;
}

/*!
 * @brief       Schedule the cyclic SBC supervision functions.
 * @details     Called every 10 ms after SBC initialization. Dispatches the
 *              10 ms, 50 ms, 100 ms and 500 ms supervision functions.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void)
{
    static uint16 u16ElapsedMs = 0U;

    u16ElapsedMs += 10U;
    Sbc_MainFunction_10ms();

    if (0U == (u16ElapsedMs % 50U))
    {
        Sbc_MainFunction_50ms();
    }

    if (0U == (u16ElapsedMs % 100U))
    {
        Sbc_MainFunction_100ms();
    }

    if (500U == u16ElapsedMs)
    {
        Sbc_MainFunction_500ms();
        u16ElapsedMs = 0U;
    }
}


/*!
 * @brief       Watchdog refresh failure notification callback (registered in
 *              CDD_Sbc_fs26_PBcfg.c, invoked by the FS26 driver after each
 *              watchdog refresh attempt).
 * @details     The FS26 driver reads back the FS_GRL_FLAGS register after
 *              writing the watchdog answer and passes the raw value here.
 *
 * @param[in]   u16RegValue: Raw FS_GRL_FLAGS register value.
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_WdgRefresh_ErrorNotification(const uint16 u16RegValue)
{
    if ((u16RegValue & SBC_FS26_FS_FS_WD_G_MASK) == SBC_FS26_FS_FS_WD_G_BAD_REFRESH)
    {
        /* Latch the bad-refresh flag --> Error handler in Runnable task. */
        Sbc_xInfo.bWdgFreshErr = TRUE;
    }
}

/*!
 * @brief       Copy the saved startup and runtime monitoring information.
 *
 * @param[in]   void
 * @param[out]  pInfo: Destination for the SBC monitoring information.
 *
 * @return      E_OK:       Snapshot copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetInfo(Sbc_InfoType *pInfo)
{
    if (NULL_PTR == pInfo)
    {
        return E_NOT_OK;
    }
    *pInfo = Sbc_xInfo;

    return E_OK;
}

/*!
 * @brief       Copy the saved initialization and diagnostic operation results.
 *
 * @param[in]   void
 * @param[out]  pResult: Destination for the operation results.
 *
 * @return      E_OK:       Results copied.
 *              E_NOT_OK:   Null destination pointer.
 */
Std_ReturnType Sbc_GetResult(Sbc_ResultType *pResult)
{
    if (NULL_PTR == pResult)
    {
        return E_NOT_OK;
    }
    *pResult = Sbc_xResult;

    return E_OK;
}

/*!
 * @brief       Read one FS26 register through the RTD CDD driver.
 * @details     Wraps Sbc_fs26_ReadRegister for the main or the fail-safe register
 *              map and, when the RTD is built in async transmit mode, waits for the
 *              asynchronous transfer to complete. On failure the output is zeroed.
 *
 * @param[in]   regType: SBC_REG_MAIN for the main map, SBC_REG_FS for the fail-safe map.
 * @param[in]   u8Address: register address.
 * @param[out]  pValue: register content, zeroed on failure.
 *
 * @return      E_OK:       Register read.
 *              E_NOT_OK:   Read failed or transfer still ongoing.
 */
Std_ReturnType Sbc_ReadRegister(Sbc_RegisterType regType, uint8 u8Address, uint16 *pValue)
{
    Std_ReturnType eResult;
    Sbc_fs26_RxFrameType xRx = {0};

#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (SBC_FS26_TRANS_ON_GOING == Sbc_fs26_GetAsyncTransmissionStatus())
    {
        return E_NOT_OK;
    }
#endif

    if(regType == SBC_REG_MAIN)
    {
        eResult = Sbc_fs26_ReadRegister(FALSE, u8Address, &xRx);
    }
    else
    {
        eResult = Sbc_fs26_ReadRegister(TRUE, u8Address, &xRx);
    }
#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (E_OK == eResult)
    {
        eResult = Sbc_WaitAsyncDone();
    }
#endif
    if(E_OK == eResult)
    {
        *pValue = xRx.u16ReadData;
    }
    else
    {
        *pValue = 0U;
    }

    return eResult;
}

/** @} */
