/*==================================================================================================
*   Project              : LX_Play_S32K358
*   Platform             : Cortex-M7
*   Board                : FRDM-A-S32K358
==================================================================================================*/
#ifndef SBC_TEST_H
#define SBC_TEST_H

#include "Std_Types.h"

#ifndef SBC_TEST_ENABLE
#define SBC_TEST_ENABLE (STD_OFF)
#endif

#if (STD_ON == SBC_TEST_ENABLE)

#ifdef __cplusplus
extern "C" {
#endif

/* Initialization results for debugger and CLI observation. */
typedef struct
{
    Std_ReturnType eDriverInit;
    Std_ReturnType eDeviceInit;
    Std_ReturnType eRelease;
    Std_ReturnType eResult;
    uint8 u8FaultCounter;
    uint16 u16FsStates;
} SbcTest_InfoType;

extern volatile SbcTest_InfoType SbcTest_xInfo;

Std_ReturnType SbcTest_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* SBC_TEST_ENABLE */
#endif /* SBC_TEST_H */
