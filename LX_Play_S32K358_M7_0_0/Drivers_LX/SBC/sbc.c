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
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/*!
 * @brief   Device information and saved startup and runtime diagnostic evidence.
 */
static Sbc_InfoType Sbc_xInfo =
{
    .eInitStage         = SBC_INIT_IDLE,
    .u8FaultCounter     = 0xFFU,
    .eMcuRstReason      = MCU_RESET_UNDEFINED,
    .u16BootSafeIos1    = 0U,
    .eFccu              = SBC_FCCU_UNKNOWN,
    .eRstbAttr          = SBC_SIG_UNKNOWN,
    .eFs0bAttr          = SBC_SIG_UNKNOWN,
    .bFs0bLatched       = FALSE,
    .u16Fs0bGrlFlags    = 0U,
    .u16Fs0bReason      = 0U,
    .u16SafetyFault     = 0U,
    .bWdgErr            = FALSE,
    .u8WdgErrCnt        = 0U,
    .u8CrcErrCnt        = 0U,
    .bCrcErrThresh      = FALSE,
    .u8TsdStreak        = 0U,
    .bTsdAlarm          = FALSE,
    .u8ShutdownReason   = SBC_SHUTDOWN_NONE,
};

/*!
 * @brief   Results of the startup and runtime diagnostic operations.
 */
static Sbc_ResultType Sbc_xResult =
{
    .eSbcInit       = E_NOT_OK,
    .eRegRead       = E_OK,
    .eRstbClear     = E_NOT_OK,
    .eFs0bClear     = E_NOT_OK,
};

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
static Sbc_AmuxType Sbc_xAmux =
{
    .AmuxChannel    = SBC_FS26_AMUXCHAN_DISABLED,
    .ResultBuffer   = {0U},
    .bAdcReady      = FALSE,
    .bAdcPending    = FALSE,
    .u16DieTempRaw  = 0U,
};
#endif
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Retain all shutdown requests from startup and cyclic supervision.
 * @details     The system shutdown action belongs to the application.
 */
static void Sbc_LatchShutdownReason(Sbc_ShutdownType eReason)
{
    Sbc_xInfo.u8ShutdownReason |= (uint8)eReason;
}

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
            /* A failed readback cannot confirm that the reset flags cleared. */
            eResult = Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16NewSafeIos1);
            if ((E_OK != eResult) || (0U != (u16NewSafeIos1 & u16ClearMask)))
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
            if ((E_OK != eResult) || (0U != (u16NewSafeIos1 & u16ClearMask)))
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
    uint16 u16SafeIos1;

    if (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16SafeIos1))
    {
        return;
    }

    Sbc_xInfo.eMcuRstReason = Mcu_GetResetReason();
    Sbc_xInfo.u16BootSafeIos1 = u16SafeIos1;

    /* Correlate the MCU external reset reason with the FS26 RSTB event. */
    if ((MCU_F_EXR_RESET == Sbc_xInfo.eMcuRstReason) &&
        ((u16SafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK) == SBC_FS26_FS_RSTB_EVENT_RESET))
    {
        Sbc_xInfo.eRstbAttr = SBC_SIG_ASSERTED;
        Sbc_RSTB_W1C(u16SafeIos1);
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
 * @brief       Read the FS26 FCCU pair diagnostics at startup.
 * @details     SSR-SbcMon-007: Use only FCCU12 to detect a pair fault. Capture
 *              both real-time levels from the same FS_DIAG_SAFETY2 sample.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK:       No pair fault detected.
 *              E_NOT_OK:   Register read failed or FCCU12 reported a fault.
 */
static Std_ReturnType Sbc_Check_FCCU(void)
{
    Std_ReturnType eResult = E_OK;
    uint16 u16DiagSafety2 = 0U;

    if (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_DIAG_SAFETY2_ADDR, &u16DiagSafety2))
    {
        Sbc_xInfo.eFccu = SBC_FCCU_UNKNOWN;
        return E_NOT_OK;
    }

    Sbc_xInfo.eFccu = (Sbc_FccuType)(u16DiagSafety2 & SBC_FCCU_DIAG_MASK);

    if (SBC_FS26_FS_FCCU12_ERROR == (u16DiagSafety2 & SBC_FS26_FS_FCCU12_MASK))
    {
        eResult = E_NOT_OK;
    }

    return eResult;
}

/*!
 * @brief       Check the FS26 analog self-test results at startup.
 * @details     SSR-SbcMon-018. Request shutdown if ABIST1 failed or a completed
 *              on-demand ABIST2 failed. An SPI read error stops initialization
 *              without reporting an ABIST failure.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK:       No ABIST failure detected.
 *              E_NOT_OK:   Register read failed or an ABIST failure was detected.
 */
static Std_ReturnType Sbc_Check_ABIST(void)
{
    uint16 u16DiagSafety1 = 0U;

    if (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &u16DiagSafety1))
    {
        return E_NOT_OK;
    }

    if ((SBC_FS26_FS_ABIST1_PASS_FAIL == (u16DiagSafety1 & SBC_FS26_FS_ABIST1_PASS_MASK)) ||
        ((SBC_FS26_FS_ABIST2_DONE_PASS == (u16DiagSafety1 & SBC_FS26_FS_ABIST2_DONE_MASK)) &&
         (SBC_FS26_FS_ABIST2_PASS_FAIL == (u16DiagSafety1 & SBC_FS26_FS_ABIST2_PASS_MASK))))
    {
        Sbc_LatchShutdownReason(SBC_SHUTDOWN_ABIST);
        return E_NOT_OK;
    }

    return E_OK;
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
static void Sbc_FS0B_Monitor(void)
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
 * @brief       Check for latched SBC safety faults every 500 ms.
 * @details     SSR-SbcMon-003: Check the FS_GRL_FLAGS fault bits latched by
 *              Sbc_WdgRefresh_Notification() after each watchdog refresh.
 *              The CAN application shall report faults within 1000 ms of
 *              detection.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_SafetyDiag_Monitor(void)
{
    if(Sbc_xInfo.u16SafetyFault != 0U)
    {
        // CAN Report
    }
}

/*!
 * @brief       Service the SBC watchdog and monitor its error counter.
 * @details     SSR-SbcMon-015: extends the GPT-based WDG service deadline so
 *              the driver keeps answering the challenge. SSR-SbcMon-016: reads
 *              FS_I_WD_CFG.WD_ERR_CNT and requests a system shutdown when the
 *              configured error limit is reached.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Wdg_Monitor(void)
{
    uint16 u16WdCfg = 0U;

    Wdg_43_fs26_SetTriggerCondition(SBC_WDG_REFRESH_TIMEOUT);

    /* SSR-SbcMon-016: read the watchdog error counter from FS_I_WD_CFG. */
    if (E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_I_WD_CFG_ADDR, &u16WdCfg))
    {
        Sbc_xInfo.u8WdgErrCnt =
            (uint8)((u16WdCfg & SBC_FS26_FS_WD_ERR_CNT_MASK) >> SBC_FS26_FS_WD_ERR_CNT_SHIFT);
    }

    if (Sbc_xInfo.u8WdgErrCnt >= SBC_WDG_ERROR_CNT_LIMIT)
    {
        Sbc_LatchShutdownReason(SBC_SHUTDOWN_WDG_ERR_LIMIT);
    }
}

/*!
 * @brief       Monitor the SPI CRC error latch on the watchdog cadence.
 * @details     SSR-SbcMon-019: reads FS_DIAG_SAFETY1.SPI_FS_CRC at each refresh
 *              window, clears the latch (W1C) and counts consecutive error
 *              cycles. The application reports the CAN warning within 1000 ms
 *              once the error threshold is reached.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_SPI_CRC_Monitor(void)
{
    uint16 u16DiagSafety1 = 0U;

    /* SSR-SbcMon-019: sample the SPI CRC error latch each refresh window,
     * clear it (W1C) and count consecutive error cycles. */
    if (E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &u16DiagSafety1))
    {
        if (SBC_FS26_FS_SPI_FS_CRC_ERROR == (u16DiagSafety1 & SBC_FS26_FS_SPI_FS_CRC_MASK))
        {
            if (Sbc_xInfo.u8CrcErrCnt < 0xFFU)
            {
                Sbc_xInfo.u8CrcErrCnt++;
            }
            /* Clear only SPI_FS_CRC; preserve other W1C diagnostics. */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR,
                                         SBC_FS26_FS_SPI_FS_CRC_MASK);
            if (SBC_WDG_CRC_ERR_LIMIT <= Sbc_xInfo.u8CrcErrCnt)
            {
                Sbc_xInfo.bCrcErrThresh = TRUE;    /* App layer: CAN warning within 1000 ms. */
            }
        }
        else
        {
            Sbc_xInfo.u8CrcErrCnt = 0U;
        }
    }
}

/*!
 * @brief       Monitor the FS26 die temperature warning every 100 ms.
 * @details     SSR-SbcMon-020: samples M_STATUS.TWARN_S (die temperature above
 *              the warning threshold). After SBC_TSD_LIMIT consecutive warning
 *              cycles the temperature shutdown is latched so the application
 *              can trigger the system shutdown within 1000 ms.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_Temperature_Monitor(void)
{
    uint16 u16Status = 0U;

    /* A failed read leaves the streak unchanged. */
    if (E_OK != Sbc_ReadRegister(SBC_REG_MAIN, SBC_FS26_M_STATUS_ADDR, &u16Status))
    {
        return;
    }

    if (SBC_FS26_M_TWARN_S_ABOVE == (u16Status & SBC_FS26_M_TWARN_S_MASK))
    {
        if (Sbc_xInfo.u8TsdStreak < SBC_TSD_LIMIT)
        {
            Sbc_xInfo.u8TsdStreak++;
        }
        if (SBC_TSD_LIMIT <= Sbc_xInfo.u8TsdStreak)
        {
            Sbc_xInfo.bTsdAlarm = TRUE;
            Sbc_LatchShutdownReason(SBC_SHUTDOWN_TEMPERATURE);
        }
    }
    else
    {
        Sbc_xInfo.u8TsdStreak = 0U;
    }
}

#if (SBC_DIE_TEMP_ENABLED == STD_ON)

/*!
 * @brief       Register the AMUX result buffer independently of the initial SPI selection.
 * @details     A later successful CLI selection can recover from a failed AMUX write.
 */
static void Sbc_Adc_Init(void)
{
    if ((E_OK == Sysctrl_xResult.AdcInit) &&
        (E_OK == Adc_SetupResultBuffer(SBC_DIE_TEMP_GROUP, Sbc_xAmux.ResultBuffer)))
    {
        Sbc_xAmux.bAdcReady = TRUE;
        (void)Sbc_SetAmuxChannel(SBC_FS26_AMUXCHAN_DIE_TEMP);
    }
}

/*!
 * @brief       Clear the whole temperature sample without losing a pending conversion.
 */
static void Sbc_DieTemp_Invalidate(void)
{
    Sbc_xAmux.u16DieTempRaw = 0U;
    Sbc_xInfo.u16DieTempMv = 0U;
    Sbc_xInfo.s16DieTempDeciC = 0;
}

/*!
 * @brief       Start one PTD4 conversion only while AMUX outputs the central die temperature.
 * @details     Leave a manual CLI selection intact and allow AMUX to settle after a change.
 */
static void Sbc_DieTemp_Start(void)
{
    uint16 u16Amux = 0U;

    if (FALSE == Sbc_xAmux.bAdcReady)
    {
        return;
    }

    /* Check whether AMUX is configured to DIE_TEMP. */
    if ((SBC_FS26_AMUXCHAN_DIE_TEMP != Sbc_xAmux.AmuxChannel) ||
        (E_OK != Sbc_ReadRegister(SBC_REG_MAIN, SBC_FS26_M_AMUX_CTRL_ADDR, &u16Amux)) ||
        ((SBC_FS26_M_AMUX_EN_ENABLED | SBC_FS26_M_AMUX_DIE_TEMP) !=
         (u16Amux & (SBC_FS26_M_AMUX_EN_MASK | SBC_FS26_M_AMUX_MASK))))
    {
        Sbc_DieTemp_Invalidate();
        return;
    }

    Adc_StartGroupConversion(SBC_DIE_TEMP_GROUP);
    Sbc_xAmux.bAdcPending = TRUE;
}

/*!
 * @brief       Collect the one-shot result on the next 100 ms tick without busy waiting.
 * @details     In polling mode Adc_ReadGroup checks the hardware completion flag.
 *              FS26 tables 114/115 specify 2055 mV at 25 deg C and -5.88 mV/deg C.
 */
static void Sbc_DieTemp_Monitor(void)
{
    float32 f32Mv;
    float32 f32DeciC;

    if (FALSE == Sbc_xAmux.bAdcPending)
    {
        return;
    }

    Sbc_xAmux.bAdcPending = FALSE;
    if (E_OK != Adc_ReadGroup(SBC_DIE_TEMP_GROUP, Sbc_xAmux.ResultBuffer))
    {
        Adc_StopGroupConversion(SBC_DIE_TEMP_GROUP);
        Sbc_DieTemp_Invalidate();
        return;
    }

    if ((0U == Sbc_xAmux.ResultBuffer[0]) ||
        (SBC_DIE_TEMP_ADC_MAX <= Sbc_xAmux.ResultBuffer[0]))
    {
        Sbc_DieTemp_Invalidate();
        return;
    }

    f32Mv = (float32)Sbc_xAmux.ResultBuffer[0] * SBC_DIE_TEMP_VREF_MV / (float32)SBC_DIE_TEMP_ADC_MAX;
    f32DeciC = (25.0F + ((2055.0F - f32Mv) / 5.88F)) * 10.0F;
    Sbc_xInfo.u16DieTempMv = (uint16)(f32Mv + 0.5F);
    Sbc_xInfo.s16DieTempDeciC = (sint16)(f32DeciC + ((f32DeciC < 0.0F) ? -0.5F : 0.5F));
    Sbc_xAmux.u16DieTempRaw = Sbc_xAmux.ResultBuffer[0];
}
#endif

/*!
 * @brief       Periodic watchdog, SPI CRC and die temperature supervision.
 * @details     SSR-SbcMon-015/016/019/020: services the SBC watchdog, monitors
 *              the watchdog error counter, the SPI CRC status and the die
 *              temperature every 100 ms.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_100ms(void)
{
    Sbc_Wdg_Monitor();
    Sbc_SPI_CRC_Monitor();
    Sbc_Temperature_Monitor();
#if (SBC_DIE_TEMP_ENABLED == STD_ON)
    Sbc_DieTemp_Monitor();
#endif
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
    Sbc_FS0B_Monitor();
    Sbc_SafetyDiag_Monitor();
#if (SBC_DIE_TEMP_ENABLED == STD_ON)
    Sbc_DieTemp_Start();
#endif
}

/*!
 * @brief       Assert and release FS0B to prove the fail-safe output path end to end.
 * @details     SSR-SbcMon-010. Clears a residual short latch, requests FS0B
 *              assertion through FS0B_REQ, then verifies on both sides that FS0B
 *              is asserted: FS26 pad sense low with no short (SBC side) and the
 *              MCU FS0B input pin reads low (Dio side). Releasing FS0B is confirmed
 *              on the MCU pin as well. Runs once at the end of Sbc_Init.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when the FS0B path was proven, E_NOT_OK otherwise.
 */
static Std_ReturnType Sbc_Fs0bPath_Check(void)
{
    Std_ReturnType eResult = E_NOT_OK;
    uint16 u16Ios = 0U;
    uint32 u32Poll;

    /* W1C residual latched bits, then request FS0B assertion. */
    if ((E_OK == Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_DIAG_MASK)) &&
        (E_OK == Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_REQ_MASK)))
    {
        /* Wait 1ms for FS0B short Diagnotic. */
        Sysctrl_DelayMs(1U);

        if ((E_OK == Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_SAFE_IOS_1_ADDR, &u16Ios)) &&
            (0U == (u16Ios & (SBC_FS26_FS_FS0B_DIAG_MASK | SBC_FS26_FS_FS0B_SNS_MASK |
                                SBC_FS26_FS_FS0B_DRV_MASK))) &&
            (STD_LOW == Dio_ReadChannel(DioConf_DioChannel_FS26_FS0B)))
        {
            eResult = E_OK;
        }

        /* Release FS0B again and confirm the MCU pin returns high. */
        if ((E_OK == Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B)) &&
            (E_OK == eResult))
        {
            /* Check whether FS0B is released --> back to High. */
            if (STD_HIGH != Dio_ReadChannel(DioConf_DioChannel_FS26_FS0B))
            {
                eResult = E_NOT_OK;
            }
        }
    }

    Sbc_xInfo.bFs0bPathOk = (eResult == E_OK) ? TRUE: FALSE;

    return eResult;
}
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Initialize the FS26 and bring it into NORMAL_FS.
 * @details     Initialize the CDD, capture reset evidence, enter INIT_FS and let
 *              RTD configure the device and release FS0B. Confirm NORMAL_FS.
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
    Std_ReturnType eFccuResult;
    uint16 u16RegFsSt;

    /* Preserve the startup result and prevent repeated CDD initialization. */
    if (SBC_INIT_IDLE != Sbc_xInfo.eInitStage)
    {
        return;
    }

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

    /* SSR-SbcMon-004/013: configure the external watchdog inside the INIT_FS
     * phase (FS_I_WD_CFG, FS_WDW_DURATION and challenger seed), AN14492 fig.1.
     * After INIT_FS is closed these INIT registers are write-protected. */
    Wdg_43_fs26_Init(NULL);

    /* SSR-SbcMon-007: RTD writes FS_I_SAFE_INPUTS in INIT_FS (pair mode,
     * fault polarity 0/1, FS0B only) and releases FS0B after initialization. */
    Sbc_xInfo.eInitStage = SBC_INIT_DEVICE;
    eResult = Sbc_fs26_InitDevice();

    /* SSR-SbcMon-007/018: Capture both ABIST and FCCU even if FS26 initialization failed. */
    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_FCCU;
    eFccuResult = Sbc_Check_FCCU();
    if ((E_OK != Sbc_Check_ABIST()) || (E_OK != eFccuResult) || (E_OK != eResult))
    {
        return;
    }

    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_NORMAL;
    if ((E_OK != Sbc_fs26_GetFaultErrorCounterValue(&Sbc_xInfo.u8FaultCounter)) ||
        (E_OK != Sbc_ReadRegister(SBC_REG_FS, SBC_FS26_FS_STATES_ADDR, &u16RegFsSt)))
    {
        return;
    }

    /* SSR-SbcMon-012: If SBC is in debug mode, MCU shall trigger system shutdown. */
    if (SBC_FS26_FS_DBG_MODE_DEBUG == (u16RegFsSt & SBC_FS26_FS_DBG_MODE_MASK))
    {
        Sbc_LatchShutdownReason(SBC_SHUTDOWN_DEBUG_MODE);
        return;
    }

    if ((0U != Sbc_xInfo.u8FaultCounter) ||
        (SBC_FS26_FS_FS_STATES_NORMAL_FS != (u16RegFsSt & SBC_FS26_FS_FS_STATES_MASK)))
    {
        return;
    }

    /* SSR-SbcMon-010: prove the FS0B path once; leave eInitStage at CHECK_NORMAL on failure. */
    if (E_OK != Sbc_Fs0bPath_Check())
    {
        return;
    }

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
    Sbc_Adc_Init();
#endif

    Sbc_xInfo.eInitStage = SBC_INIT_DONE;
    Sbc_xResult.eSbcInit = E_OK;
}

/*!
 * @brief       Schedule the cyclic SBC supervision functions.
 * @details     Called every 100 ms after SBC initialization.
 *              Dispatches 100 ms and 500 ms supervision functions.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_MainFunction(void)
{
    static uint8 u8Ticks100ms = 0U;

    /* System startup skips the SBC driver if MCU FCCU initialization fails. */
    if (SBC_INIT_IDLE == Sbc_xInfo.eInitStage)
    {
        return;
    }

    Sbc_MainFunction_100ms();

    u8Ticks100ms++;
    if (5U == u8Ticks100ms)
    {
        Sbc_MainFunction_500ms();
        u8Ticks100ms = 0U;
    }
}


/*!
 * @brief       Latch safety faults after a watchdog refresh.
 * @details     SSR-SbcMon-003. RTD passes FS_GRL_FLAGS after a successful read.
 *
 * @param[in]   u16RegValue: Raw FS_GRL_FLAGS register value.
 * @param[out]  void
 *
 * @return      void
 */
void Sbc_WdgRefresh_Notification(const uint16 u16RegValue)
{
    Sbc_xInfo.u16SafetyFault |= (uint16)(u16RegValue & SBC_SAFETY_FAULT_MASK);
    if ((u16RegValue & SBC_FS26_FS_FS_WD_G_MASK) == SBC_FS26_FS_FS_WD_G_BAD_REFRESH)
    {
        Sbc_xInfo.bWdgErr = TRUE;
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

#if (SBC_DIE_TEMP_ENABLED == STD_ON)
Std_ReturnType Sbc_GetAmux(Sbc_AmuxType *pAmux)
{
    if (NULL_PTR == pAmux)
    {
        return E_NOT_OK;
    }
    *pAmux = Sbc_xAmux;

    return E_OK;
}

Std_ReturnType Sbc_SetAmuxChannel(Sbc_fs26_AmuxChanType channel)
{
    Sbc_xAmux.AmuxChannel = channel;

    return Sbc_fs26_SetAmux(channel, SBC_FS26_AMUXDIV_LOW);
}
#endif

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

    if (NULL_PTR == pValue)
    {
        return E_NOT_OK;
    }

#ifdef SBC_FS26_ASYNC_TRANSMIT
    if (SBC_FS26_TRANS_ON_GOING == Sbc_fs26_GetAsyncTransmissionStatus())
    {
        return E_NOT_OK;
    }
#endif

    if (SBC_REG_MAIN == regType)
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
    if (E_OK == eResult)
    {
        *pValue = xRx.u16ReadData;
    }
    else
    {
        *pValue = 0U;
        Sbc_xResult.eRegRead = E_NOT_OK;
    }

    return eResult;
}

/** @} */
