/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
==================================================================================================*/
/**
 * @file sbc_test.c
 * @brief AN14492 FS26 initialization using the RTD CDD driver.
 */
#include "sbc_test.h"

#if (STD_ON == SBC_TEST_ENABLE)
#include "CDD_Sbc_fs26.h"
#include "CDD_Sbc_fs26_Regs.h"

volatile uint8 result_TestInit = 0;

volatile SbcTest_InfoType SbcTest_xInfo =
{
    E_NOT_OK, E_NOT_OK, E_NOT_OK, E_NOT_OK, 0xFFU, 0U
};

Std_ReturnType SbcTest_Init(void)
{
    Sbc_fs26_RxFrameType xStates = {0};
    uint8 u8FaultCounter = 0xFFU;

    SbcTest_xInfo.eResult = E_NOT_OK;
    /* The project uses the pre-compiled configuration in CDD_Sbc_fs26_PBcfg.c. */
    SbcTest_xInfo.eDriverInit = Sbc_fs26_Init(NULL_PTR);
    if (E_OK != SbcTest_xInfo.eDriverInit)
    {
        result_TestInit = 1U;
        return E_NOT_OK;
    }

    /* Handle an MCU-only reset as well as an FS26 cold start. */
    SbcTest_xInfo.eDeviceInit = Sbc_fs26_GotoInitFS();
    if (E_OK == SbcTest_xInfo.eDeviceInit)
    {
        /* RTD checks BIST, configures INIT_FS registers and watchdog,
         * closes INIT_FS, clears FLT_ERR_CNT and exits Debug mode.
         */
        SbcTest_xInfo.eDeviceInit = Sbc_fs26_InitDevice();
    }

    if (E_OK != Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &xStates))
    {
        result_TestInit = 2U;
        return E_NOT_OK;
    }
    SbcTest_xInfo.u16FsStates = xStates.u16ReadData;
    if ((E_OK != SbcTest_xInfo.eDeviceInit) ||
        (E_OK != Sbc_fs26_GetFaultErrorCounterValue(&u8FaultCounter)))
    {
        result_TestInit = 3U;
        return E_NOT_OK;
    }
    SbcTest_xInfo.u8FaultCounter = u8FaultCounter;

    if ((0U != u8FaultCounter) ||
        (SBC_FS26_FS_FS_STATES_FS0B_ASSERT != (xStates.u16ReadData & SBC_FS26_FS_FS_STATES_MASK)) ||
        (0U != (xStates.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)))
    {
        result_TestInit = 4U;
        return E_NOT_OK;
    }

    /* Release both safety outputs. RTD computes the release key and waits
     * for the outputs to be released.
     */
    SbcTest_xInfo.eRelease = Sbc_fs26_FsxbRelease(SBC_FS26_FS_BOTH);
    if (E_OK != Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &xStates))
    {
        result_TestInit = 5U;
        return E_NOT_OK;
    }
    SbcTest_xInfo.u16FsStates = xStates.u16ReadData;

    if ((E_OK == SbcTest_xInfo.eRelease) &&
        (SBC_FS26_FS_FS_STATES_NORMAL_FS == (xStates.u16ReadData & SBC_FS26_FS_FS_STATES_MASK)) &&
        (0U == (xStates.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK)))
    {
        SbcTest_xInfo.eResult = E_OK;
    }

    return SbcTest_xInfo.eResult;
}
#endif /* SBC_TEST_ENABLE */
