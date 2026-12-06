/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
*   Peripheral           : FCCU (bi-stable EOUT to the FS26)
*
*   Toolchain            : S32 Design Studio 3.6.10
*   RTD Version          : S32K3_RTD_7_0_0_QLP03_D2512
*   SW  Version          : V1.0
==================================================================================================*/
/**
*   @file       sbc_fccu.c
*   @brief      FCCU bi-stable output configuration for the FS26 safety path.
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
#include "sbc_fccu.h"
#include "Clock_Ip.h"
#include "S32K358_FCCU.h"
#include "S32K358_SIUL2.h"

/*==================================================================================================
*                      LOCAL TYPEDEFS(STRUCTURES, UNIONS, ENUMS) OR MACROS
==================================================================================================*/
#define SBC_FCCU_CTRL_KEY           (0x5AF0U)   /*!< FCCU operation unlock key                 */
#define SBC_FCCU_OP_SET_NORMAL      (0x02U)     /*!< OPR = OP2, leave the CONFIG state         */
#define SBC_FCCU_OP_SUCCESS         (0x03U)     /*!< OPS = successful                          */
#define SBC_FCCU_TIMEOUT_LOOPS      (200000U)

#define SBC_FCCU_MSCR_IBE_MASK      (0x00080000U)
#define SBC_FCCU_MSCR_OBE_MASK      (0x00200000U)
#define SBC_FCCU_MSCR_SSS_MASK      (0x0FU)

/*==================================================================================================
*                                 LOCAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                 GLOBAL CONSTANTS OR VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                         LOCAL FUNCTIONS
==================================================================================================*/
#if (STD_ON == SBC_CFG_FCCU_ENABLE)
/*!
 * @brief       Route one FCCU EOUT pad to its ALT function.
 *
 * @param[in]   pin : SIUL2 MSCR index.
 * @param[out]  void
 *
 * @return      void
 */
static void SBC_Fccu_MuxPin(uint32 pin)
{
    IP_SIUL2->MSCR[pin] = (((uint32)SBC_CFG_FCCU_PIN_MUX & SBC_FCCU_MSCR_SSS_MASK) |
                           SBC_FCCU_MSCR_IBE_MASK | SBC_FCCU_MSCR_OBE_MASK);
}

/*!
 * @brief       Wait until the FCCU operation completes.
 *
 * @param[in]   void
 * @param[out]  void
 *
 * @return      E_OK when OPS reports success, E_NOT_OK on timeout.
 */
static Std_ReturnType SBC_Fccu_WaitOperation(void)
{
    uint32 loop = SBC_FCCU_TIMEOUT_LOOPS;
    Std_ReturnType status = E_NOT_OK;

    while (0U != loop)
    {
        if (SBC_FCCU_OP_SUCCESS == ((IP_FCCU->CTRL & FCCU_CTRL_OPS_MASK) >> FCCU_CTRL_OPS_SHIFT))
        {
            status = E_OK;
            break;
        }
        loop--;
    }

    return status;
}
#endif /* (STD_ON == SBC_CFG_FCCU_ENABLE) */

/*==================================================================================================
*                                        GLOBAL FUNCTIONS
==================================================================================================*/
Std_ReturnType SBC_Fccu_Init(void)
{
#if (STD_ON == SBC_CFG_FCCU_ENABLE)
    Std_ReturnType status;

    /* FCCU is clocked through its own gate in the MCU configuration (when configured). */
#ifdef CLOCK_IP_HAS_FCCU_IPS_CLK
    Clock_Ip_EnableModuleClock(FCCU_IPS_CLK);
#endif

    /* Route FCCU_ERR0 / FCCU_ERR1. */
    SBC_Fccu_MuxPin((uint32)SBC_CFG_FCCU_ERR0_PIN);
    SBC_Fccu_MuxPin((uint32)SBC_CFG_FCCU_ERR1_PIN);

    /* Bi-stable protocol + normal polarity EOUT0 = 0, EOUT1 = 1. */
    IP_FCCU->CFG = FCCU_CFG_FOM(0x2U) | FCCU_CFG_PS(0x0U);

    /* Enable the EOUT signaling for the non-critical faults (SSR-SbcMon-017). */
    IP_FCCU->NCF_E[0] = 0xFFFFFFFFU;
    IP_FCCU->EOUT_SIG_EN[0] = 0xFFFFFFFFU;

    /* Leave the CONFIG state, the configuration becomes effective in NORMAL state. */
    IP_FCCU->CTRLK = SBC_FCCU_CTRL_KEY;
    IP_FCCU->CTRL = FCCU_CTRL_OPR(SBC_FCCU_OP_SET_NORMAL);

    status = SBC_Fccu_WaitOperation();
    if (E_OK == status)
    {
        status = SBC_Fccu_CheckConfig();
    }

    return status;
#else
    return E_OK;
#endif /* (STD_ON == SBC_CFG_FCCU_ENABLE) */
}

Std_ReturnType SBC_Fccu_CheckConfig(void)
{
#if (STD_ON == SBC_CFG_FCCU_ENABLE)
    uint32 cfg = IP_FCCU->CFG;

    if ((FCCU_CFG_FOM(0x2U) == (cfg & FCCU_CFG_FOM_MASK)) &&
        (0U == (cfg & FCCU_CFG_PS_MASK)))
    {
        return E_OK;
    }
    return E_NOT_OK;
#else
    return E_OK;
#endif /* (STD_ON == SBC_CFG_FCCU_ENABLE) */
}

#ifdef __cplusplus
}
#endif

/** @} */
