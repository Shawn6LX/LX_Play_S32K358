/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : LPSPI (SBC transport)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_spi.c
*   @brief      LPSPI master used as transport of the SBC (FS26) module.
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
#include "sbc_spi.h"
#include "Clock_Ip.h"
#include "S32K358_LPSPI.h"
#include "S32K358_SIUL2.h"

/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#if (SBC_CFG_LPSPI_UNIT == 0U)
    #define SBC_SPI_BASE            (IP_LPSPI_0)
    #define SBC_SPI_CLK_NAME        (LPSPI0_CLK)
#elif (SBC_CFG_LPSPI_UNIT == 1U)
    #define SBC_SPI_BASE            (IP_LPSPI_1)
    #define SBC_SPI_CLK_NAME        (LPSPI1_CLK)
#elif (SBC_CFG_LPSPI_UNIT == 2U)
    #define SBC_SPI_BASE            (IP_LPSPI_2)
    #define SBC_SPI_CLK_NAME        (LPSPI2_CLK)
#else
    #error "Unsupported LPSPI unit selected for the SBC module"
#endif

/* SIUL2 MSCR field: SSS[3:0] selects the alternate function (1 = ALT1). */
#define SBC_SPI_MSCR_SSS_MASK       (0x0FU)
#define SBC_SPI_MSCR_IBE_MASK       (0x00080000U)
#define SBC_SPI_MSCR_OBE_MASK       (0x00200000U)

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
/*!
 * @brief       Program the pin mux of one LPSPI pad.
 *
 * @param[in]   pin     : SIUL2 MSCR index (port * 32 + pin).
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_Spi_MuxPin(uint32 pin, boolean isOutput)
{
    uint32 mscrValue;

    mscrValue = ((uint32)SBC_CFG_LPSPI_PIN_MUX) & SBC_SPI_MSCR_SSS_MASK;
    mscrValue |= SBC_SPI_MSCR_IBE_MASK;                    /* input buffer enabled for readback */
    if (TRUE == isOutput)
    {
        mscrValue |= SBC_SPI_MSCR_OBE_MASK;
    }
    IP_SIUL2->MSCR[pin] = mscrValue;
}

/*!
 * @brief       Wait until one LPSPI status flag is set.
 *
 * @param[in]   mask    : Status flag to poll.
 * @param[out]  void
 *
 * @return      E_OK when the flag is set, E_NOT_OK on timeout.
 */
static Std_ReturnType SBC_Spi_WaitFlag(uint32 mask)
{
    uint32 loop = SBC_CFG_LPSPI_TIMEOUT_LOOPS;

    while (0U == (SBC_SPI_BASE->SR & mask))
    {
        if (0U == loop)
        {
            return E_NOT_OK;
        }
        loop--;
    }
    return E_OK;
}

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
Std_ReturnType SBC_Spi_Init(void)
{
    uint64 functionalClockHz;
    uint32 sckDiv;
    uint32 crValue;

    /* Route the four LPSPI0 pads (ALT1). */
    SBC_Spi_MuxPin((uint32)SBC_CFG_LPSPI_PIN_SOUT, TRUE);
    SBC_Spi_MuxPin((uint32)SBC_CFG_LPSPI_PIN_PCS0, TRUE);
    SBC_Spi_MuxPin((uint32)SBC_CFG_LPSPI_PIN_SCK,  TRUE);
    SBC_Spi_MuxPin((uint32)SBC_CFG_LPSPI_PIN_SIN,  FALSE);

    /* Enable the peripheral clock gate (the MCU configuration does not gate LPSPI0 yet). */
    Clock_Ip_EnableModuleClock(SBC_SPI_CLK_NAME);

    /* Reset the LPSPI module. */
    SBC_SPI_BASE->CR = LPSPI_CR_RST_MASK;
    {
        uint32 loop = SBC_CFG_LPSPI_TIMEOUT_LOOPS;
        while ((0U != (SBC_SPI_BASE->CR & LPSPI_CR_RST_MASK)) && (0U != loop))
        {
            loop--;
        }
        if (0U == loop)
        {
            return E_NOT_OK;
        }
    }

    /* Master mode, no automatic PCS, no stall on FIFO underrun. */
    SBC_SPI_BASE->CFGR0 = 0U;
    SBC_SPI_BASE->CFGR1 = LPSPI_CFGR1_MASTER_MASK;

    /* Watermarks only affect interrupts/DMA, keep them at zero. */
    SBC_SPI_BASE->FCR = LPSPI_FCR_TXWATER(0U) | LPSPI_FCR_RXWATER(0U);

    /* SCK = functional clock / ((SCKDIV + 2) * 2^PRESCALE), PRESCALE = 0. */
#if (defined(CLOCK_IP_GET_FREQUENCY_API) && (CLOCK_IP_GET_FREQUENCY_API == STD_ON))
    functionalClockHz = Clock_Ip_GetClockFrequency(SBC_SPI_CLK_NAME);
#else
    functionalClockHz = (uint64)SBC_CFG_LPSPI_FUNCTIONAL_CLOCK_HZ;
#endif
    if (0U == (uint32)functionalClockHz)
    {
        return E_NOT_OK;
    }
    sckDiv = ((uint32)functionalClockHz / (uint32)SBC_CFG_LPSPI_BAUDRATE);
    sckDiv = (sckDiv > 2U) ? (sckDiv - 2U) : 0U;
    if (sckDiv > 255U)
    {
        sckDiv = 255U;
    }
    SBC_SPI_BASE->CCR = LPSPI_CCR_SCKDIV(sckDiv) | LPSPI_CCR_DBT(sckDiv);

    /* 32-bit frame, FS26 SPI mode, PCS0. */
    SBC_SPI_BASE->TCR = LPSPI_TCR_FRAMESZ(31U)                    |
                        LPSPI_TCR_PCS(0U)                         |
                        LPSPI_TCR_CPOL((uint32)SBC_CFG_LPSPI_CPOL) |
                        LPSPI_TCR_CPHA((uint32)SBC_CFG_LPSPI_CPHA);

    /* Clear pending status flags (TCF is write-one-to-clear). */
    SBC_SPI_BASE->SR = LPSPI_SR_TCF_MASK | LPSPI_SR_TDF_MASK | LPSPI_SR_RDF_MASK;

    /* Enable the module. */
    crValue = SBC_SPI_BASE->CR;
    SBC_SPI_BASE->CR = (crValue | LPSPI_CR_MEN_MASK);

    return E_OK;
}

Std_ReturnType SBC_Spi_Transfer32(uint32 txData, uint32 *pRxData)
{
    uint32 rxData = 0U;

    /* TX FIFO must be empty before pushing a new frame. */
    if (E_NOT_OK == SBC_Spi_WaitFlag(LPSPI_SR_TDF_MASK))
    {
        return E_NOT_OK;
    }

    SBC_SPI_BASE->TDR = txData;

    if (E_NOT_OK == SBC_Spi_WaitFlag(LPSPI_SR_RDF_MASK))
    {
        return E_NOT_OK;
    }
    rxData = SBC_SPI_BASE->RDR;

    /* Wait for the end of the frame, the PCS is de-asserted automatically (CONT = 0). */
    if (E_NOT_OK == SBC_Spi_WaitFlag(LPSPI_SR_TCF_MASK))
    {
        return E_NOT_OK;
    }
    SBC_SPI_BASE->SR = LPSPI_SR_TCF_MASK;

    /* FS26 requires a minimum CS high time (tCS2CS) between two frames, about 1 us here. */
    {
        volatile uint32 delayLoop;
        for (delayLoop = 0U; delayLoop < 40U; delayLoop++)
        {
            /* Busy wait. */
        }
    }

    if (NULL_PTR != pRxData)
    {
        *pRxData = rxData;
    }

    return E_OK;
}

#ifdef __cplusplus
}
#endif

/** @} */
