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
/* Initialization-time device information and saved reset evidence. */
static Sbc_InfoType Sbc_xInfo =
{
    .eInitStage     = SBC_INIT_IDLE,
    .u16FsStates    = 0x0U,
    .u8FaultCounter = 0xFFU,
    .eMcuRstReason  = MCU_RESET_UNDEFINED,
    .u16BootSafeIos1 = 0U,
    .eRstbAttr      = SBC_RSTB_UNDETERMINED,
};

/* Results of the initialization and startup diagnostic operations. */
static Sbc_ResultType Sbc_xResult =
{
    .eSbcInit   = E_NOT_OK,
    .eStateRead = E_NOT_OK,
    .eFaultRead = E_NOT_OK,
    .eResetRead = E_NOT_OK,
    .eResetClear = E_NOT_OK,
};
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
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
static void Sbc_CheckResetReason(void)
{
    Sbc_fs26_RxFrameType rxState = {0};
    Std_ReturnType eResult;
    uint16 u16ClearMask;

    Sbc_xResult.eResetRead = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &rxState);
    if (E_OK != Sbc_xResult.eResetRead)
    {
        return;
    }

    Sbc_xInfo.u16BootSafeIos1 = rxState.u16ReadData;

    /* Correlate the MCU external reset reason with the FS26 RSTB event. */
    if ((MCU_F_EXR_RESET == Sbc_xInfo.eMcuRstReason) &&
        (0U != (Sbc_xInfo.u16BootSafeIos1 & SBC_FS26_FS_RSTB_EVENT_MASK)))
    {
        Sbc_xInfo.eRstbAttr = SBC_RSTB_ATTRIBUTED;
    }
    else if ((MCU_NO_RESET_REASON != Sbc_xInfo.eMcuRstReason) &&
             (MCU_RESET_UNDEFINED != Sbc_xInfo.eMcuRstReason) &&
             (MCU_MULTIPLE_RESET_REASON != Sbc_xInfo.eMcuRstReason))
    {
        Sbc_xInfo.eRstbAttr = SBC_RSTB_NOT_ATTRIBUTED;
    }
    else
    {
        Sbc_xInfo.eRstbAttr = SBC_RSTB_UNDETERMINED;
    }

    /* Clear Reset Event flags (W1C).  */
    u16ClearMask = Sbc_xInfo.u16BootSafeIos1 & (SBC_FS26_FS_RSTB_EVENT_MASK | SBC_FS26_FS_EXT_RSTB_MASK);
    Sbc_xResult.eResetClear = E_OK;
    if (0U != u16ClearMask)
    {
        /* Clear only observed events, retain diagnostics. */
        Sbc_xResult.eResetClear = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR,
                                                             u16ClearMask);
        if (E_OK == Sbc_xResult.eResetClear)
        {
            /* Double confirm whether Clear has been commited to SBC.  */
            eResult = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &rxState);
            if ((E_OK == eResult) && (0U != (rxState.u16ReadData & u16ClearMask)))
            {
                Sbc_xResult.eResetClear = E_NOT_OK;
            }
        }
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
 *              when FS0B is asserted, and report it over CAN within 1000 ms.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      void
 */
static void Sbc_MainFunction_500ms(void)
{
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
    Sbc_fs26_RxFrameType rxState = {0};
    Std_ReturnType eResult;
    uint16 u16FsState;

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

    Sbc_CheckResetReason();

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
    Sbc_xResult.eStateRead = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxState);
    if (E_OK != Sbc_xResult.eStateRead)
    {
        return;
    }
    Sbc_xInfo.u16FsStates = rxState.u16ReadData;
    u16FsState = rxState.u16ReadData & SBC_FS26_FS_FS_STATES_MASK;
    Sbc_xResult.eFaultRead = Sbc_fs26_GetFaultErrorCounterValue(&Sbc_xInfo.u8FaultCounter);
    if ((E_OK != Sbc_xResult.eFaultRead) ||
        (0U != Sbc_xInfo.u8FaultCounter) ||
        ((SBC_FS26_FS_FS_STATES_FS0B_ASSERT != u16FsState) &&
         (SBC_FS26_FS_FS_STATES_NORMAL_FS != u16FsState)) ||
        (0U != (rxState.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)))
    {
        return;
    }
    /* RTD computes the release key and waits for FS0B to release. */
    Sbc_xInfo.eInitStage = SBC_INIT_RELEASE;
    eResult = Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B);

    Sbc_xResult.eStateRead = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &rxState);
    if (E_OK == Sbc_xResult.eStateRead)
    {
        Sbc_xInfo.u16FsStates = rxState.u16ReadData;
    }
    if (E_OK != eResult)
    {
        return;
    }
    Sbc_xInfo.eInitStage = SBC_INIT_CHECK_NORMAL;

    if ((E_OK != Sbc_xResult.eStateRead) ||
        (SBC_FS26_FS_FS_STATES_NORMAL_FS != (rxState.u16ReadData & SBC_FS26_FS_FS_STATES_MASK)) ||
        (0U != (rxState.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)))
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
 * @brief       Copy the saved initialization-time device and reset information.
 *
 * @param[in]   void
 * @param[out]  pInfo: Destination for the startup information.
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

/** @} */
