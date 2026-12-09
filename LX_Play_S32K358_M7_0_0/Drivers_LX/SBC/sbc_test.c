/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : SBC, OpenSDA, J-Tag, Buttons, LED, SD Card, Type-C USB...
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V0.0.1
==================================================================================================*/
/**
*   @file       sbc.c
*   @brief      FS26 register access over LPSPI0, synchronous.
*   @author     Shawn.Liu
*   @version    V1.0
*   @date       2026-12-09
*
*   @{
*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                          INCLUDE FILES
==================================================================================================*/
#include "sbc_test.h"

/* Reference implementation only, see the SBC_TEST_ENABLE switch in sbc_test.h. */
#if (STD_ON == SBC_TEST_ENABLE)
/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/
/* The frame buffers are handed to the Spi driver, keep them out of the cache so
 * that a future switch to the DMA (async) path stays coherent. */
#if (STD_ON == SPI_DMA_USED)
#define SPI_START_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Spi_MemMap.h"
#else
#define SPI_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Spi_MemMap.h"
#endif

static uint8 Sbc_au8TxFrame[SBC_FRAME_SIZE_U8];
static uint8 Sbc_au8RxFrame[SBC_FRAME_SIZE_U8];

#if (STD_ON == SPI_DMA_USED)
#define SPI_STOP_SEC_VAR_CLEARED_UNSPECIFIED_NO_CACHEABLE
#include "Spi_MemMap.h"
#else
#define SPI_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Spi_MemMap.h"
#endif

static uint32 Sbc_u32XferNum = 0U;
static uint32 Sbc_u32SpiErrNum = 0U;
static uint32 Sbc_u32CrcErrNum = 0U;
/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Build one 32 bit request frame.
 *
 * @param[in]   bIsFailSafe: domain select, M/FS bit.
 * @param[in]   u8Addr: register address, 0x00 .. 0x3F.
 * @param[in]   u8Cmd: SBC_FRAME_CMD_READ or SBC_FRAME_CMD_WRITE.
 * @param[in]   u16Data: payload, ignored on read.
 * @param[out]  pFrame: 4 bytes, MSB first.
 *
 * @return      void
 */
static void Sbc_BuildFrame(boolean bIsFailSafe, uint8 u8Addr, uint8 u8Cmd, uint16 u16Data, uint8 *pFrame)
{
    pFrame[0] = (uint8)(((TRUE == bIsFailSafe) ? 0x80U : 0x00U) |
                        (uint8)(u8Addr << 1U) |
                        u8Cmd);
    pFrame[1] = (uint8)(u16Data >> 8U);
    pFrame[2] = (uint8)(u16Data & 0x00FFU);
    pFrame[3] = Sbc_CalcCrc(pFrame, (uint8)(SBC_FRAME_SIZE_U8 - 1U));
}
/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
uint8 Sbc_CalcCrc(const uint8 *pData, uint8 u8Len)
{
    uint8 u8Crc = SBC_CRC_INIT_U8;
    uint8 u8Byte = 0U;
    uint8 u8Bit = 0U;

    for (u8Byte = 0U; u8Byte < u8Len; u8Byte++)
    {
        u8Crc ^= pData[u8Byte];
        for (u8Bit = 0U; u8Bit < 8U; u8Bit++)
        {
            if (0U != (u8Crc & 0x80U))
            {
                u8Crc = (uint8)((uint8)(u8Crc << 1U) ^ SBC_CRC_POLY_U8);
            }
            else
            {
                u8Crc = (uint8)(u8Crc << 1U);
            }
        }
    }

    return u8Crc;
}

void Sbc_Init(void)
{
    Sbc_u32XferNum = 0U;
    Sbc_u32SpiErrNum = 0U;
    Sbc_u32CrcErrNum = 0U;
}

Sbc_StatusType Sbc_RawTransfer(const uint8 *pTxFrame, uint8 *pRxFrame)
{
    Std_ReturnType eRet = (Std_ReturnType)E_NOT_OK;
    uint8 u8Idx = 0U;

    if ((NULL_PTR == pTxFrame) || (NULL_PTR == pRxFrame))
    {
        return SBC_E_PARAM;
    }

    for (u8Idx = 0U; u8Idx < SBC_FRAME_SIZE_U8; u8Idx++)
    {
        Sbc_au8TxFrame[u8Idx] = pTxFrame[u8Idx];
        Sbc_au8RxFrame[u8Idx] = 0U;
    }

    /* EB channel: the buffer and the element count are given per transfer.
     * The channel is 8 bit wide, 4 elements make one 32 bit FS26 frame. */
    eRet = Spi_SetupEB(SBC_SPI_CHANNEL,
                       (const Spi_DataBufferType *)Sbc_au8TxFrame,
                       (Spi_DataBufferType *)Sbc_au8RxFrame,
                       (Spi_NumberOfDataType)SBC_FRAME_SIZE_U8);

    if ((Std_ReturnType)E_OK == eRet)
    {
        eRet = Spi_SyncTransmit(SBC_SPI_SEQUENCE);
    }

    if ((Std_ReturnType)E_OK != eRet)
    {
        Sbc_u32SpiErrNum++;
        return SBC_E_SPI;
    }

    Sbc_u32XferNum++;
    for (u8Idx = 0U; u8Idx < SBC_FRAME_SIZE_U8; u8Idx++)
    {
        pRxFrame[u8Idx] = Sbc_au8RxFrame[u8Idx];
    }

    return SBC_OK;
}

Sbc_StatusType Sbc_Read(boolean bIsFailSafe, uint8 u8Addr, Sbc_FrameType *pRx)
{
    uint8 au8Tx[SBC_FRAME_SIZE_U8];
    uint8 au8Rx[SBC_FRAME_SIZE_U8];
    Sbc_StatusType eStatus = SBC_E_PARAM;

    if ((NULL_PTR == pRx) || (u8Addr > SBC_ADDR_MAX_U8))
    {
        return SBC_E_PARAM;
    }

    Sbc_BuildFrame(bIsFailSafe, u8Addr, SBC_FRAME_CMD_READ, 0U, au8Tx);
    eStatus = Sbc_RawTransfer(au8Tx, au8Rx);

    if (SBC_OK == eStatus)
    {
        pRx->u8Status = au8Rx[0];
        pRx->u16Data = (uint16)(((uint16)au8Rx[1] << 8U) | (uint16)au8Rx[2]);
        pRx->u8Crc = au8Rx[3];
        pRx->bCrcOk = (Sbc_CalcCrc(au8Rx, (uint8)(SBC_FRAME_SIZE_U8 - 1U)) == au8Rx[3]) ? TRUE : FALSE;

        if (TRUE != pRx->bCrcOk)
        {
            Sbc_u32CrcErrNum++;
            eStatus = SBC_E_CRC;
        }
    }

    return eStatus;
}

Sbc_StatusType Sbc_Write(boolean bIsFailSafe, uint8 u8Addr, uint16 u16Data)
{
    uint8 au8Tx[SBC_FRAME_SIZE_U8];
    uint8 au8Rx[SBC_FRAME_SIZE_U8];
    Sbc_StatusType eStatus = SBC_E_PARAM;

    if (u8Addr > SBC_ADDR_MAX_U8)
    {
        return SBC_E_PARAM;
    }

    Sbc_BuildFrame(bIsFailSafe, u8Addr, SBC_FRAME_CMD_WRITE, u16Data, au8Tx);
    eStatus = Sbc_RawTransfer(au8Tx, au8Rx);

    if (SBC_OK == eStatus)
    {
        if (Sbc_CalcCrc(au8Rx, (uint8)(SBC_FRAME_SIZE_U8 - 1U)) != au8Rx[3])
        {
            Sbc_u32CrcErrNum++;
            eStatus = SBC_E_CRC;
        }
    }

    return eStatus;
}

void Sbc_GetStats(uint32 *pXferNum, uint32 *pSpiErrNum, uint32 *pCrcErrNum)
{
    if (NULL_PTR != pXferNum)
    {
        *pXferNum = Sbc_u32XferNum;
    }
    if (NULL_PTR != pSpiErrNum)
    {
        *pSpiErrNum = Sbc_u32SpiErrNum;
    }
    if (NULL_PTR != pCrcErrNum)
    {
        *pCrcErrNum = Sbc_u32CrcErrNum;
    }
}

#endif /* (STD_ON == SBC_TEST_ENABLE) */

#ifdef __cplusplus
}
#endif

/** @} */
