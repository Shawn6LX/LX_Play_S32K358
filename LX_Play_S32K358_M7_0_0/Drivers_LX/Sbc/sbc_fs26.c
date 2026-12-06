/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC (NXP FS26)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_fs26.c
*   @brief      Device driver of the NXP FS26 SBC.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-06
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sbc_fs26.h"
#include "sbc_spi.h"

/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_FS26_CRC_POLY_U8            (0x1DU)
#define SBC_FS26_READ_RETRY_U8          (3U)
#define SBC_FS26_WD_TOKEN_DEFAULT_U16   (0x5AB2U)
#define SBC_FS26_ABIST_TIMEOUT_MS       (200U)

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
static uint16 SbcFs26_WatchdogToken = SBC_FS26_WD_TOKEN_DEFAULT_U16;
static uint32 SbcFs26_LastResponse = 0U;
static uint32 SbcFs26_SpiErrorCount = 0U;

/*==================================================================================================
*                                 GLOBAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Delay in milliseconds, based on the OsIf system counter.
 *
 * @param[in]   delayMs : Delay in milliseconds.
 * @param[out]  void
 *
 * @return      void
 */
static void SbcFs26_DelayMs(uint32 delayMs)
{
    uint32 current = OsIf_GetCounter(OSIF_COUNTER_SYSTEM);
    uint32 elapsed = 0U;
    uint32 timeout = OsIf_MicrosToTicks(delayMs * 1000U, OSIF_COUNTER_SYSTEM);

    while (elapsed < timeout)
    {
        elapsed += OsIf_GetElapsed(&current, OSIF_COUNTER_SYSTEM);
    }
}

/*!
 * @brief       CRC8 of the FS26 SPI frame (poly 0x1D, init 0xFF, MSB first).
 *
 * @param[in]   pData   : Bytes to protect.
 * @param[in]   length  : Number of bytes.
 * @param[out]  void
 *
 * @return      CRC value.
 */
static uint8 SbcFs26_CalcCrc(const uint8 *pData, uint8 length)
{
    uint8 crc = SBC_FS26_COM_CRC_INIT_U8;
    uint8 byteIdx;
    uint8 bitIdx;

    for (byteIdx = 0U; byteIdx < length; byteIdx++)
    {
        crc ^= pData[byteIdx];
        for (bitIdx = 0U; bitIdx < 8U; bitIdx++)
        {
            if (0U != (crc & 0x80U))
            {
                crc = (uint8)((uint8)(crc << 1U) ^ SBC_FS26_CRC_POLY_U8);
            }
            else
            {
                crc = (uint8)(crc << 1U);
            }
        }
    }

    return crc;
}

/*!
 * @brief       Build and transfer one FS26 frame.
 *
 * @param[in]   isFailSafe : TRUE for the fail-safe register map.
 * @param[in]   address    : Register address.
 * @param[in]   isWrite    : TRUE for a write access.
 * @param[in]   writeData  : Value written (ignored on read).
 * @param[out]  pReadData  : Value read (may be NULL_PTR).
 *
 * @return      E_OK / E_NOT_OK.
 */
static Std_ReturnType SbcFs26_Transfer(boolean isFailSafe,
                                       uint8 address,
                                       boolean isWrite,
                                       uint16 writeData,
                                       uint16 *pReadData)
{
    uint8 txFrame[SBC_FS26_COM_FRAME_SIZE_U8];
    uint8 rxFrame[SBC_FS26_COM_FRAME_SIZE_U8];
    uint32 txWord;
    uint32 rxWord = 0U;

    txFrame[0] = (uint8)((TRUE == isFailSafe) ? SBC_FS26_COM_FAILSAFE_BIT_U8 : 0x00U);
    txFrame[0] |= (uint8)(address << SBC_FS26_COM_ADDR_SHIFT_U8);
    if (TRUE == isWrite)
    {
        txFrame[0] |= SBC_FS26_COM_CMD_TYPE_MASK_U8;
        txFrame[1] = (uint8)(writeData >> 8U);
        txFrame[2] = (uint8)(writeData & 0x00FFU);
    }
    else
    {
        txFrame[0] &= (uint8)(~SBC_FS26_COM_CMD_TYPE_MASK_U8);
        txFrame[1] = 0x00U;
        txFrame[2] = 0x00U;
    }
    txFrame[3] = SbcFs26_CalcCrc(&txFrame[0], 3U);

    txWord = ((uint32)txFrame[0] << 24U) |
             ((uint32)txFrame[1] << 16U) |
             ((uint32)txFrame[2] <<  8U) |
             ((uint32)txFrame[3]);

    if (E_OK != SBC_Spi_Transfer32(txWord, &rxWord))
    {
        SbcFs26_SpiErrorCount++;
        return E_NOT_OK;
    }

    rxFrame[0] = (uint8)((rxWord >> 24U) & 0xFFU);
    rxFrame[1] = (uint8)((rxWord >> 16U) & 0xFFU);
    rxFrame[2] = (uint8)((rxWord >>  8U) & 0xFFU);
    rxFrame[3] = (uint8)((rxWord       ) & 0xFFU);

    SbcFs26_LastResponse = rxWord;

    if (rxFrame[3] != SbcFs26_CalcCrc(&rxFrame[0], 3U))
    {
        SbcFs26_SpiErrorCount++;
        return E_NOT_OK;
    }

    if (NULL_PTR != pReadData)
    {
        *pReadData = ((uint16)rxFrame[1] << 8U) | ((uint16)rxFrame[2]);
    }

    return E_OK;
}

/*!
 * @brief       Write one INIT_FS register together with its inverted shadow register.
 *
 * @param[in]   address : Register address (the shadow register is address + 1).
 * @param[in]   data    : Value to write.
 * @param[out]  void
 *
 * @return      E_OK / E_NOT_OK.
 */
static Std_ReturnType SbcFs26_WriteInitReg(uint8 address, uint16 data)
{
    Std_ReturnType status;

    status = SbcFs26_Transfer(TRUE, address, TRUE, data, NULL_PTR);
    if (E_OK == status)
    {
        status = SbcFs26_Transfer(TRUE, (uint8)(address + 1U), TRUE, (uint16)(~data), NULL_PTR);
    }

    return status;
}

/*!
 * @brief       Convert a watchdog period in milliseconds to the FS26 encoding.
 *
 * @param[in]   periodMs : Period in milliseconds.
 * @param[out]  void
 *
 * @return      FS_WDW_PERIOD[3:0] value.
 */
static uint16 SbcFs26_WdwPeriodCode(uint16 periodMs)
{
    uint16 code;

    switch (periodMs)
    {
        case 1U:    code = SBC_FS26_FS_WDW_PERIOD_1MS;    break;
        case 2U:    code = SBC_FS26_FS_WDW_PERIOD_2MS;    break;
        case 3U:    code = SBC_FS26_FS_WDW_PERIOD_3MS;    break;
        case 4U:    code = SBC_FS26_FS_WDW_PERIOD_4MS;    break;
        case 6U:    code = SBC_FS26_FS_WDW_PERIOD_6MS;    break;
        case 8U:    code = SBC_FS26_FS_WDW_PERIOD_8MS;    break;
        case 12U:   code = SBC_FS26_FS_WDW_PERIOD_12MS;   break;
        case 16U:   code = SBC_FS26_FS_WDW_PERIOD_16MS;   break;
        case 24U:   code = SBC_FS26_FS_WDW_PERIOD_24MS;   break;
        case 32U:   code = SBC_FS26_FS_WDW_PERIOD_32MS;   break;
        case 64U:   code = SBC_FS26_FS_WDW_PERIOD_64MS;   break;
        case 128U:  code = SBC_FS26_FS_WDW_PERIOD_128MS;  break;
        case 256U:  code = SBC_FS26_FS_WDW_PERIOD_256MS;  break;
        case 512U:  code = SBC_FS26_FS_WDW_PERIOD_512MS;  break;
        default:    code = SBC_FS26_FS_WDW_PERIOD_1024MS; break;
    }

    return code;
}

/*!
 * @brief       Convert a watchdog recovery time in milliseconds to the FS26 encoding.
 *
 * @param[in]   recoveryMs : Recovery time in milliseconds.
 * @param[out]  void
 *
 * @return      FS_WDW_RECOVERY[3:0] value.
 */
static uint16 SbcFs26_WdwRecoveryCode(uint16 recoveryMs)
{
    uint16 code;

    switch (recoveryMs)
    {
        case 32U:   code = SBC_FS26_FS_WDW_RECOVERY_32MS;  break;
        case 64U:   code = SBC_FS26_FS_WDW_RECOVERY_64MS;  break;
        default:    code = SBC_FS26_FS_WDW_RECOVERY_INFINITE; break;
    }

    return code;
}

/*!
 * @brief       Compute the challenger watchdog answer from the token.
 *
 * @param[in]   token : Watchdog token read from FS_WD_TOKEN.
 * @param[out]  void
 *
 * @return      Answer to write into FS_WD_ANSWER.
 */
static uint16 SbcFs26_WdComputeAnswer(uint16 token)
{
    uint32 monitorResult = (uint32)token;

    monitorResult *= 4U;
    monitorResult += 6U;
    monitorResult -= 4U;
    monitorResult = ~monitorResult;
    monitorResult /= 4U;
    monitorResult &= 0x0000FFFFU;

    return (uint16)monitorResult;
}

/*!
 * @brief       Reverse the 16 bits of the watchdog token (release sequence).
 *
 * @param[in]   value : Token value.
 * @param[out]  void
 *
 * @return      Bit reversed value.
 */
static uint16 SbcFs26_ReverseBits16(uint16 value)
{
    uint16 result = 0U;
    uint8 idx;

    for (idx = 0U; idx < 16U; idx++)
    {
        result |= (uint16)(((value >> (15U - idx)) & 0x0001U) << idx);
    }

    return result;
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
Std_ReturnType SbcFs26_Init(void)
{
    Std_ReturnType status;
    uint16 deviceId = 0U;
    uint16 progId = 0U;

    status = SbcFs26_ReadMainReg(SBC_FS26_M_DEVICE_ID_ADDR, &deviceId);
    if (E_OK == status)
    {
        status = SbcFs26_ReadMainReg(SBC_FS26_M_PROG_ID_ADDR, &progId);
    }

    if ((E_OK == status) && ((0xFFFFU == deviceId) || (0x0000U == deviceId)))
    {
        /* A floating bus usually reads all ones; an unpowered SBC reads all zeros. */
        status = E_NOT_OK;
    }

    if (E_OK == status)
    {
        /* Cache the current challenger token; it is re-synchronized after every refresh. */
        status = SbcFs26_ReadFsReg(SBC_FS26_FS_WD_TOKEN_ADDR, &SbcFs26_WatchdogToken);
    }

    return status;
}

Std_ReturnType SbcFs26_ReadMainReg(uint8 addr, uint16 *pData)
{
    Std_ReturnType status = E_NOT_OK;
    uint8 retry = SBC_FS26_READ_RETRY_U8;

    while ((0U != retry) && (E_OK != status))
    {
        status = SbcFs26_Transfer(FALSE, addr, FALSE, 0U, pData);
        retry--;
    }

    return status;
}

Std_ReturnType SbcFs26_WriteMainReg(uint8 addr, uint16 data)
{
    return SbcFs26_Transfer(FALSE, addr, TRUE, data, NULL_PTR);
}

Std_ReturnType SbcFs26_ReadFsReg(uint8 addr, uint16 *pData)
{
    Std_ReturnType status = E_NOT_OK;
    uint8 retry = SBC_FS26_READ_RETRY_U8;

    while ((0U != retry) && (E_OK != status))
    {
        status = SbcFs26_Transfer(TRUE, addr, FALSE, 0U, pData);
        retry--;
    }

    return status;
}

Std_ReturnType SbcFs26_WriteFsReg(uint8 addr, uint16 data)
{
    return SbcFs26_Transfer(TRUE, addr, TRUE, data, NULL_PTR);
}

Std_ReturnType SbcFs26_ConfigureInitFs(void)
{
    Std_ReturnType status = E_OK;
    uint16 safeInputs;
    uint16 fssm;
    uint16 wdCfg;
    uint16 window;

    /* Reaction of the voltage monitors (each rail has its own 2-bit field). */
    status  = SbcFs26_WriteInitReg(SBC_FS26_FS_I_OVUV_SAFE_REACTION1_ADDR, (uint16)SBC_CFG_FS26_OVUV_REACTION1);
    status |= SbcFs26_WriteInitReg(SBC_FS26_FS_I_OVUV_SAFE_REACTION2_ADDR, (uint16)SBC_CFG_FS26_OVUV_REACTION2);

    /* FCCU inputs in bi-stable pair mode, polarity matching the S32K3 EOUT (normal = 0:1). */
    safeInputs  = (uint16)(((uint16)SBC_CFG_FS26_FCCU_CFG           << SBC_FS26_FS_FCCU_CFG_SHIFT)           & SBC_FS26_FS_FCCU_CFG_MASK);
    safeInputs |= (uint16)(((uint16)SBC_CFG_FS26_FCCU12_FLT_POL     << SBC_FS26_FS_FCCU12_FLT_POL_SHIFT)     & SBC_FS26_FS_FCCU12_FLT_POL_MASK);
    safeInputs |= (uint16)(((uint16)SBC_CFG_FS26_FCCU12_FS_REACTION << 9U)                                   & SBC_FS26_FS_FCCU12_FS_REACTION_MASK);
    safeInputs |= (uint16)(((uint16)SBC_CFG_FS26_ERRMON_FLT_POL     << 5U)                                   & SBC_FS26_FS_ERRMON_FLT_POLARITY_MASK);
    safeInputs |= (uint16)(((uint16)SBC_CFG_FS26_ERRMON_ACK_TIME    << 3U)                                   & SBC_FS26_FS_ERRMON_ACK_TIME_MASK);
    safeInputs |= (uint16)(((uint16)SBC_CFG_FS26_ERRMON_FS_REACTION << 2U)                                   & SBC_FS26_FS_ERRMON_FS_REACTION_MASK);
    safeInputs |= (uint16)((uint16)SBC_CFG_FS26_FCCU12_FILT                                                  & SBC_FS26_FS_FCCU12_FILT_MASK);
    status |= SbcFs26_WriteInitReg(SBC_FS26_FS_I_SAFE_INPUTS_ADDR, safeInputs);

    /* Fault error counter: limit and reaction (SSR-SbcMon-009 / -011). */
    fssm  = (uint16)(((uint16)SBC_CFG_FS26_FLT_ERR_CNT_LIMIT  << SBC_FS26_FS_FLT_ERR_CNT_LIMIT_SHIFT)  & SBC_FS26_FS_FLT_ERR_CNT_LIMIT_MASK);
    fssm |= (uint16)(((uint16)SBC_CFG_FS26_FLT_ERR_REACTION    << SBC_FS26_FS_FLT_ERR_REACTION_SHIFT)    & SBC_FS26_FS_FLT_ERR_REACTION_MASK);
    fssm |= (uint16)(((uint16)SBC_CFG_FS26_RSTB_DURATION       << SBC_FS26_FS_RSTB_DUR_SHIFT)           & SBC_FS26_FS_RSTB_DUR_MASK);
    fssm |= (uint16)(((uint16)SBC_CFG_FS26_BACKUP_FS0B         << SBC_FS26_FS_BACKUP_FS0B_SHIFT)        & SBC_FS26_FS_BACKUP_FS0B_MASK);
    status |= SbcFs26_WriteInitReg(SBC_FS26_FS_I_FSSM_ADDR, fssm);

    /* Watchdog configuration (SSR-SbcMon-004): limits, reaction and window. */
    wdCfg  = (uint16)(((uint16)SBC_CFG_FS26_WD_ERR_LIMIT    << SBC_FS26_FS_WD_ERR_LIMIT_SHIFT)    & SBC_FS26_FS_WD_ERR_LIMIT_MASK);
    wdCfg |= (uint16)(((uint16)SBC_CFG_FS26_WD_RFR_LIMIT    << SBC_FS26_FS_WD_RFR_LIMIT_SHIFT)    & SBC_FS26_FS_WD_RFR_LIMIT_MASK);
    wdCfg |= (uint16)(((uint16)SBC_CFG_FS26_WD_FS_REACTION  << SBC_FS26_FS_WD_FS_REACTION_SHIFT)  & SBC_FS26_FS_WD_FS_REACTION_MASK);
    status |= SbcFs26_WriteInitReg(SBC_FS26_FS_I_WD_CFG_ADDR, wdCfg);

    window  = (uint16)((SbcFs26_WdwPeriodCode((uint16)SBC_CFG_WD_PERIOD_MS) << SBC_FS26_FS_WDW_PERIOD_SHIFT) & SBC_FS26_FS_WDW_PERIOD_MASK);
    window |= (uint16)(((uint16)SBC_FS26_FS_WDW_DC_31C_68O << SBC_FS26_FS_WDW_DC_SHIFT) & SBC_FS26_FS_WDW_DC_MASK);
    window |= (uint16)((SbcFs26_WdwRecoveryCode((uint16)SBC_CFG_WD_RECOVERY_MS) << SBC_FS26_FS_WDW_RECOVERY_SHIFT) & SBC_FS26_FS_WDW_RECOVERY_MASK);
    status |= SbcFs26_WriteInitReg(SBC_FS26_FS_WDW_DURATION_ADDR, window);

    /* Select the new watchdog token configuration. */
    status |= SbcFs26_WriteFsReg(SBC_FS26_FS_WD_TOKEN_ADDR, SBC_FS26_WD_TOKEN_DEFAULT_U16);
    SbcFs26_WatchdogToken = SBC_FS26_WD_TOKEN_DEFAULT_U16;

    return status;
}

Std_ReturnType SbcFs26_WatchdogRefresh(void)
{
    Std_ReturnType status;
    uint16 answer;
    uint16 nextToken = 0U;

    /* Clear the previous refresh diagnostics so a new bad refresh can be detected. */
    status = SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR,
                                (uint16)(SBC_FS26_FS_BAD_WD_TIMING_MASK | SBC_FS26_FS_BAD_WD_DATA_MASK));
    if (E_OK == status)
    {
        answer = SbcFs26_WdComputeAnswer(SbcFs26_WatchdogToken);
        status = SbcFs26_WriteFsReg(SBC_FS26_FS_WD_ANSWER_ADDR, answer);
    }

    if (E_OK == status)
    {
        /* The FS26 shifts the token after a good refresh, resynchronize with the device. */
        status = SbcFs26_ReadFsReg(SBC_FS26_FS_WD_TOKEN_ADDR, &nextToken);
        if (E_OK == status)
        {
            SbcFs26_WatchdogToken = nextToken;
        }
    }

    return status;
}

Std_ReturnType SbcFs26_EnterNormal(uint32 timeoutMs)
{
    Std_ReturnType status = E_NOT_OK;
    uint32 elapsed = 0U;
    uint16 state = 0U;
    boolean releaseNeeded = FALSE;

    while (elapsed < timeoutMs)
    {
        if (E_OK == SbcFs26_GetState(&state))
        {
            if ((uint16)SBC_FS26_FS_FS_STATES_NORMAL_FS == (state & (uint16)SBC_FS26_FS_FS_STATES_MASK))
            {
                status = E_OK;
                break;
            }
            if ((uint16)SBC_FS26_FS_FS_STATES_FS0B_ASSERT == (state & (uint16)SBC_FS26_FS_FS_STATES_MASK))
            {
#if (STD_ON == SBC_CFG_RELEASE_FS0B)
                releaseNeeded = TRUE;
#else
                /* FS0B stays asserted by configuration, INIT_FS is closed. */
                status = E_OK;
                break;
#endif
            }
        }

        if ((TRUE == releaseNeeded) && (STD_ON == SBC_CFG_RELEASE_FS0B))
        {
            (void)SbcFs26_ReleaseFs0b();
            releaseNeeded = FALSE;
        }
        else
        {
            (void)SbcFs26_WatchdogRefresh();
        }

        SbcFs26_DelayMs(5U);
        elapsed += 5U;
    }

    return status;
}

Std_ReturnType SbcFs26_ReleaseFs0b(void)
{
    Std_ReturnType status;
    uint16 token = 0U;
    uint16 releaseValue;

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_WD_TOKEN_ADDR, &token);
    if (E_OK == status)
    {
        releaseValue  = (uint16)(~SbcFs26_ReverseBits16(token));
        releaseValue  = (uint16)((releaseValue & SBC_FS26_FS_RELEASE_WD_TOKEN_MASK) |
                                 ((uint16)SBC_FS26_FS_RELEASE_OUTPUT_FS0B & SBC_FS26_FS_RELEASE_FS_OUTPUT_MASK));
        status = SbcFs26_WriteFsReg(SBC_FS26_FS_RELEASE_FS0B_FS1B_ADDR, releaseValue);
    }

    return status;
}

Std_ReturnType SbcFs26_GetFaultErrorCounter(uint8 *pCounter)
{
    Std_ReturnType status;
    uint16 value = 0U;

    if (NULL_PTR == pCounter)
    {
        return E_NOT_OK;
    }

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_I_FSSM_ADDR, &value);
    if (E_OK == status)
    {
        *pCounter = (uint8)((value & SBC_FS26_FS_FLT_ERR_CNT_MASK) >> SBC_FS26_FS_FLT_ERR_CNT_SHIFT);
    }

    return status;
}

Std_ReturnType SbcFs26_GetState(uint16 *pState)
{
    Std_ReturnType status;
    uint16 value = 0U;

    if (NULL_PTR == pState)
    {
        return E_NOT_OK;
    }

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_STATES_ADDR, &value);
    if (E_OK == status)
    {
        *pState = (uint16)(value & SBC_FS26_FS_FS_STATES_MASK);
    }

    return status;
}

Std_ReturnType SbcFs26_IsDebugMode(boolean *pDebug)
{
    Std_ReturnType status;
    uint16 value = 0U;

    if (NULL_PTR == pDebug)
    {
        return E_NOT_OK;
    }

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_STATES_ADDR, &value);
    if (E_OK == status)
    {
        *pDebug = ((value & SBC_FS26_FS_DBG_MODE_MASK) != 0U) ? TRUE : FALSE;
    }

    return status;
}

Std_ReturnType SbcFs26_ExitDebugMode(void)
{
    return SbcFs26_WriteFsReg(SBC_FS26_FS_STATES_ADDR, SBC_FS26_FS_EXIT_DBG_MODE_MASK);
}

Std_ReturnType SbcFs26_ClearDiagFlags(void)
{
    Std_ReturnType status;

    status  = SbcFs26_WriteFsReg(SBC_FS26_FS_OVUV_REG_STATUS_ADDR, SBC_FS26_FS_OVUV_ALL_MASK);
    status |= SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR,
                                 (uint16)(SBC_FS26_FS_SPI_FS_CRC_MASK | SBC_FS26_FS_SPI_FS_REQ_MASK |
                                          SBC_FS26_FS_SPI_FS_CLK_MASK | SBC_FS26_FS_FS_OSC_DRIFT_MASK |
                                          SBC_FS26_FS_BAD_WD_TIMING_MASK | SBC_FS26_FS_BAD_WD_DATA_MASK));
    status |= SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY2_ADDR,
                                 (uint16)(SBC_FS26_FS_ERRMON_MASK | SBC_FS26_FS_ERRMON_ACK_MASK |
                                          SBC_FS26_FS_FCCU1_MASK | SBC_FS26_FS_FCCU2_MASK |
                                          SBC_FS26_FS_FCCU12_MASK));

    return status;
}

Std_ReturnType SbcFs26_RunAbist(boolean *pPassed)
{
    Std_ReturnType status;
    uint16 diag1 = 0U;
    uint32 elapsed = 0U;
    boolean done = FALSE;

    if (NULL_PTR == pPassed)
    {
        return E_NOT_OK;
    }
    *pPassed = FALSE;

    /* Clear a previous result, then select the regulators and launch the ABIST on demand. */
    status = SbcFs26_WriteFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR,
                                (uint16)(SBC_FS26_FS_ABIST2_DONE_MASK | SBC_FS26_FS_ABIST2_PASS_MASK));
    if (E_OK == status)
    {
        status = SbcFs26_WriteFsReg(SBC_FS26_FS_ABIST_ON_DEMAND_ADDR,
                                    (uint16)((uint16)SBC_CFG_FS26_ABIST2_MASK | SBC_FS26_FS_LAUNCH_ABIST2_MASK));
    }
    if (E_OK != status)
    {
        return status;
    }

    while (elapsed < SBC_FS26_ABIST_TIMEOUT_MS)
    {
        status = SbcFs26_ReadFsReg(SBC_FS26_FS_DIAG_SAFETY1_ADDR, &diag1);
        if (E_OK != status)
        {
            return status;
        }
        if (0U != (diag1 & SBC_FS26_FS_ABIST2_DONE_MASK))
        {
            done = TRUE;
            break;
        }
        SbcFs26_DelayMs(2U);
        elapsed += 2U;
    }

    if (TRUE == done)
    {
        *pPassed = ((0U != (diag1 & SBC_FS26_FS_ABIST2_PASS_MASK))) ? TRUE : FALSE;
        status = E_OK;
    }
    else
    {
        /* The test did not complete in the INIT_FS window: not executed, not a failure. */
        status = E_NOT_OK;
    }

    return status;
}

Std_ReturnType SbcFs26_CheckRstbPath(boolean *pPassed)
{
    Std_ReturnType status;
    uint16 safeIos1 = 0U;
    uint16 request;

    if (NULL_PTR == pPassed)
    {
        return E_NOT_OK;
    }
    *pPassed = FALSE;

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1);
    if (E_OK != status)
    {
        return status;
    }

    request  = (uint16)(safeIos1 & (uint16)(~SBC_FS26_FS_RSTB_REQ_MASK));
    request |= SBC_FS26_FS_RSTB_REQ_ASSERT;
    status = SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, request);
    if (E_OK != status)
    {
        return status;
    }

    /* A working RSTB path resets the MCU here; if the code continues, check the diagnostic. */
    SbcFs26_DelayMs(1U);
    status = SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1);
    if (E_OK == status)
    {
        *pPassed = (0U == (safeIos1 & SBC_FS26_FS_RSTB_DIAG_MASK)) ? TRUE : FALSE;
        /* Release the request in case the SBC did not reset the MCU. */
        (void)SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, (uint16)(safeIos1 & (uint16)(~SBC_FS26_FS_RSTB_REQ_MASK)));
    }

    return status;
}

Std_ReturnType SbcFs26_CheckFs0bPath(boolean *pPassed)
{
    Std_ReturnType status;
    uint16 safeIos1 = 0U;
    uint16 request;

    if (NULL_PTR == pPassed)
    {
        return E_NOT_OK;
    }
    *pPassed = FALSE;

    status = SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1);
    if (E_OK != status)
    {
        return status;
    }

    request  = (uint16)(safeIos1 & (uint16)(~SBC_FS26_FS_FS0B_REQ_MASK));
    request |= SBC_FS26_FS_FS0B_REQ_ASSERT;
    status = SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, request);
    if (E_OK != status)
    {
        return status;
    }

    SbcFs26_DelayMs(1U);
    status = SbcFs26_ReadFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, &safeIos1);
    if (E_OK == status)
    {
        *pPassed = (0U == (safeIos1 & SBC_FS26_FS_FS0B_DIAG_MASK)) ? TRUE : FALSE;
        (void)SbcFs26_WriteFsReg(SBC_FS26_FS_SAFE_IOS_1_ADDR, (uint16)(safeIos1 & (uint16)(~SBC_FS26_FS_FS0B_REQ_MASK)));
    }

    return status;
}

uint32 SbcFs26_GetLastResponse(void)
{
    return SbcFs26_LastResponse;
}

uint16 SbcFs26_GetWatchdogToken(void)
{
    return SbcFs26_WatchdogToken;
}

uint16 SbcFs26_GetWatchdogAnswer(void)
{
    return SbcFs26_WdComputeAnswer(SbcFs26_WatchdogToken);
}

uint32 SbcFs26_GetSpiErrorCount(void)
{
    return SbcFs26_SpiErrorCount;
}

#ifdef __cplusplus
}
#endif

/** @} */
