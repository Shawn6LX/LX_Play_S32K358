/*====================================================================================================================*/
/*
 *  Copyright (C) 2020 Delta Electronics, Inc. All Rights Reserved.
 */
/**********************************************************************************************************************/
/*
 * Version Info Reference: Sbc_Fs26.h
 */
/*====================================================================================================================*/
/*                                                     Includes                                                       */
/*====================================================================================================================*/
#if 0
#include <string.h>
#include "EcuDiag_SbcFs26.h"
#include "SysServiceTrc.h"
#include "ComIf_Cfg.h"
#include "CDD_Sbc_fs26.h"
#include "Wdg_43_fs26_CfgExt.h"
#include "Wdg_43_fs26_Cfg.h"
#include "Wdg_43_fs26.h"
#include "Wdg_43_fs26_VS_0_PBcfg.h"
#include "OsIf.h"
#include "Gpt.h"
#include "Icu.h"
#include "Dio.h"
#include "Mcu.h"
#include "RTE_Application_Api.h"
#include "RTE_Application_Def.h"

/*====================================================================================================================*/
/*                                                 Macro Definitions                                                  */
/*====================================================================================================================*/
#define SBC_BIT_ASSERT(val,msk) (((val)&(msk))==(msk))
#define SBC_PATH_CHK_TIMEOUT    (1000)

#define SBC_FS26_WDG_REFRESH_TIMEOUT (1U * 1024U)
#define SBC_FS26_WDG_MAX_TIMEOUT     (0xFFFFU)
#define SBC_FS26_FSxB_RISE_TIMEOUT   (0xFU)

#define SBC_FS26_SPI_MASTER_DATA_LEN  4U
#define SBC_FS26_SPI_MASTER_REG_MASK  0x3FU
#define SBC_FS26_SPI_MASTER_READ_BIT  0x00U
#define SBC_FS26_SPI_MASTER_WRITE_BIT 0x01U
#define SBC_FS26_SPI_MASTER_MAIN_BIT  0x00U
#define SBC_FS26_SPI_MASTER_FS_BIT    0x01U

#define SBC_FS26_RST_CHKED_KEY        0xCA94U
/*====================================================================================================================*/
/*                                                Typedef Definitions                                                 */
/*====================================================================================================================*/
typedef Std_ReturnType (*tSbcErrHandler)(uint8 u8PrintFlag);

typedef struct
{
    uint16 u16ErrMsk;
    tSbcErrHandler ErrHandlerFunc;
}tSbcErrHandlerNode;
/*====================================================================================================================*/
/*                                              Imported declarations                                                 */
/*====================================================================================================================*/

/*====================================================================================================================*/
/*                                            Private Variable Definitions                                            */
/*====================================================================================================================*/
#define SYSSERVICE_START_SEC_VAR_INIT_UNSPECIFIED
#include "SysService_MemMap.h"  /*PRQA S 5087*/ /* QAC Annotation: MemMap */

static const uint8 gau8CrcTable[256] = {
    0x00U, 0x1DU, 0x3AU, 0x27U, 0x74U, 0x69U, 0x4EU, 0x53U, 0xE8U, 0xF5U, 0xD2U, 0xCFU, 0x9CU,
    0x81U, 0xA6U, 0xBBU, 0xCDU, 0xD0U, 0xF7U, 0xEAU, 0xB9U, 0xA4U, 0x83U, 0x9EU, 0x25U, 0x38U,
    0x1FU, 0x02U, 0x51U, 0x4CU, 0x6BU, 0x76U, 0x87U, 0x9AU, 0xBDU, 0xA0U, 0xF3U, 0xEEU, 0xC9U,
    0xD4U, 0x6FU, 0x72U, 0x55U, 0x48U, 0x1BU, 0x06U, 0x21U, 0x3CU, 0x4AU, 0x57U, 0x70U, 0x6DU,
    0x3EU, 0x23U, 0x04U, 0x19U, 0xA2U, 0xBFU, 0x98U, 0x85U, 0xD6U, 0xCBU, 0xECU, 0xF1U, 0x13U,
    0x0EU, 0x29U, 0x34U, 0x67U, 0x7AU, 0x5DU, 0x40U, 0xFBU, 0xE6U, 0xC1U, 0xDCU, 0x8FU, 0x92U,
    0xB5U, 0xA8U, 0xDEU, 0xC3U, 0xE4U, 0xF9U, 0xAAU, 0xB7U, 0x90U, 0x8DU, 0x36U, 0x2BU, 0x0CU,
    0x11U, 0x42U, 0x5FU, 0x78U, 0x65U, 0x94U, 0x89U, 0xAEU, 0xB3U, 0xE0U, 0xFDU, 0xDAU, 0xC7U,
    0x7CU, 0x61U, 0x46U, 0x5BU, 0x08U, 0x15U, 0x32U, 0x2FU, 0x59U, 0x44U, 0x63U, 0x7EU, 0x2DU,
    0x30U, 0x17U, 0x0AU, 0xB1U, 0xACU, 0x8BU, 0x96U, 0xC5U, 0xD8U, 0xFFU, 0xE2U, 0x26U, 0x3BU,
    0x1CU, 0x01U, 0x52U, 0x4FU, 0x68U, 0x75U, 0xCEU, 0xD3U, 0xF4U, 0xE9U, 0xBAU, 0xA7U, 0x80U,
    0x9DU, 0xEBU, 0xF6U, 0xD1U, 0xCCU, 0x9FU, 0x82U, 0xA5U, 0xB8U, 0x03U, 0x1EU, 0x39U, 0x24U,
    0x77U, 0x6AU, 0x4DU, 0x50U, 0xA1U, 0xBCU, 0x9BU, 0x86U, 0xD5U, 0xC8U, 0xEFU, 0xF2U, 0x49U,
    0x54U, 0x73U, 0x6EU, 0x3DU, 0x20U, 0x07U, 0x1AU, 0x6CU, 0x71U, 0x56U, 0x4BU, 0x18U, 0x05U,
    0x22U, 0x3FU, 0x84U, 0x99U, 0xBEU, 0xA3U, 0xF0U, 0xEDU, 0xCAU, 0xD7U, 0x35U, 0x28U, 0x0FU,
    0x12U, 0x41U, 0x5CU, 0x7BU, 0x66U, 0xDDU, 0xC0U, 0xE7U, 0xFAU, 0xA9U, 0xB4U, 0x93U, 0x8EU,
    0xF8U, 0xE5U, 0xC2U, 0xDFU, 0x8CU, 0x91U, 0xB6U, 0xABU, 0x10U, 0x0DU, 0x2AU, 0x37U, 0x64U,
    0x79U, 0x5EU, 0x43U, 0xB2U, 0xAFU, 0x88U, 0x95U, 0xC6U, 0xDBU, 0xFCU, 0xE1U, 0x5AU, 0x47U,
    0x60U, 0x7DU, 0x2EU, 0x33U, 0x14U, 0x09U, 0x7FU, 0x62U, 0x45U, 0x58U, 0x0BU, 0x16U, 0x31U,
    0x2CU, 0x97U, 0x8AU, 0xADU, 0xB0U, 0xE3U, 0xFEU, 0xD9U, 0xC4U
};

static const Icu_ChannelType gaSbcIcuChannels[] = {
    IcuChannel_0,
    IcuChannel_3,
    IcuChannel_4
};
static const    uint8 gu8SbcIcuChannelsLen = (uint8)(sizeof(gaSbcIcuChannels)/sizeof(gaSbcIcuChannels[0]));
static volatile uint8 gu8SbcErrorDetected  = (uint8)FALSE;
static volatile uint8 gu8SbcInit           = (uint8)FALSE;
static volatile uint8 gu8SbcPthChked       = (uint8)FALSE;


#define SYSSERVICE_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "SysService_MemMap.h"  /*PRQA S 5087*/  /* QAC Annotation: MemMap */

/*====================================================================================================================*/
/*                                           Private Function Implementation                                         */
/*====================================================================================================================*/
#define SYSSERVICE_START_SEC_CODE
#include "SysService_MemMap.h"  /*PRQA S 5087*/

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26CalcCrc
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : pu8Data - spi transfer data to cal Crc
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : Crc Value
 * CallByAPI           : SbcFs26DebugRead/SbcFs26DebugWrite
 * Description         : Cal Crc value for spi transfer data
 */
/**********************************************************************************************************************/
static uint8 SbcFs26CalcCrc(const uint8* pu8Data)
{
    uint8 u8Crc      = 0xFFU;      /* Result. */
    uint8 u8TableIdx = 0U; /* Index to the CRC table. */
    uint8 u8DataIdx  = 0U;  /* Index to the data array (memory). */
    uint8 u8DataLen  = 4U;

    for (u8DataIdx = 0U; u8DataIdx < (u8DataLen - 1U); u8DataIdx++)
    {
        u8TableIdx = u8Crc ^ pu8Data[u8DataIdx];
        u8Crc = gau8CrcTable[u8TableIdx];
    }

    return u8Crc;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcErrHandleCom
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Handle Sbc Spi error event
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcErrHandleCom(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle Communication error */
    Std_ReturnType       ReturnValue    = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData         = {0};

    /* Get Detailed reason of error */
    ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &RxData);
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_SPI_FS_CRC_MASK))
        {
            /* Crc error, Clear it */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_SPI_FS_CRC_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_SPI_FS_REQ_MASK))
        {
            /* Spi request error, Try to access register illegal,report and Clear it */
            SBC_DEBUG_TRC(u8PrintFlag, "Illegal SBC reg access occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_SPI_FS_REQ_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_SPI_FS_CLK_MASK))
        {
            /* Clk error, Clear it */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_SPI_FS_CLK_MASK));
        }
    }
    else
    {
        SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcErrHandleWd
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Handle Sbc WDG error event
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcErrHandleWd(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle WDG error */
    Std_ReturnType       ReturnValue    = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData         = {0};

    /* Get Detailed reason of error */
    ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &RxData);
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_BAD_WD_TIMING_MASK))
        {
            /* Feed WDG in wrong time, If occured, should check WDG driver, Clear it */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_BAD_WD_TIMING_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_BAD_WD_DATA_MASK))
        {
            /* Feed Challenge WDG with wrong token, If occured, should check WDG driver, Clear it */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_BAD_WD_DATA_MASK));
        }
    }
    else
    {
        SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcErrHandleFsIo
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Handle Sbc FailSafe I/O error event
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcErrHandleFsIo(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle FailSafe Io error */
    Std_ReturnType       ReturnValue    = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData         = {0};

    /* Get Detailed reason of error */
    ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &RxData);
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_FS0B_DIAG_MASK))
        {
            /* FS0B event occured, Clear it */
            if((Std_ReturnType)E_OK != Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS0B))
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Release FS0B failed\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_FS1B_DIAG_MASK))
        {
            /* FS1B event occured, Clear it */
            if((Std_ReturnType)E_OK != Sbc_fs26_FsxbRelease(SBC_FS26_FS_FS1B))
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Release FS1B failed\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_RSTB_DIAG_MASK))
        {
            /* RSTB event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, (RxData.u16ReadData | SBC_FS26_FS_RSTB_DIAG_MASK));
        }
    }
    else
    {
        SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcErrHandleOvUv
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Handle Sbc OV/UV error event
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcErrHandleOvUv(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle OV/UV error */
    Std_ReturnType       ReturnValue    = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData         = {0};

    /* Get Detailed reason of error */
    ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, &RxData);
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_EXT_UV_MASK))
        {
            /* VMON_EXT UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_EXT UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_EXT_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_EXT_OV_MASK))
        {
            /* VMON_EXT OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_EXT OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_EXT_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_REF_UV_MASK))
        {
            /* VMON_REF UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_REF UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_REF_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_REF_OV_MASK))
        {
            /* VMON_REF OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_REF OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_REF_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_TRK2_UV_MASK))
        {
            /* VMON_TRK2 UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_TRK2 UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_TRK2_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_TRK2_OV_MASK))
        {
            /* VMON_TRK2 OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_TRK2 OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_TRK2_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_TRK1_UV_MASK))
        {
            /* VMON_TRK1 UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_TRK1 UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_TRK1_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_TRK1_OV_MASK))
        {
            /* VMON_TRK1 OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_TRK1 OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_TRK1_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_LDO2_UV_MASK))
        {
            /* VMON_LDO2 UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_LDO2 UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_LDO2_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_LDO2_OV_MASK))
        {
            /* VMON_LDO2 OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_LDO2 OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_LDO2_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_LDO1_UV_MASK))
        {
            /* VMON_LDO1 UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_LDO1 UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_LDO1_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_LDO1_OV_MASK))
        {
            /* VMON_LDO1 OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_LDO1 OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_LDO1_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_CORE_UV_MASK))
        {
            /* VMON_CORE UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_CORE UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_CORE_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_CORE_OV_MASK))
        {
            /* VMON_CORE OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_CORE OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_CORE_OV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_VPRE_UV_MASK))
        {
            /* VMON_VPRE UV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_VPRE UV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_VPRE_UV_MASK));
        }

        if(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_VPRE_OV_MASK))
        {
            /* VMON_VPRE OV event occured, Clear it */
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "VMON_VPRE OV event occured\r\n");
            (void)Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_OVUV_REG_STATUS_ADDR, (RxData.u16ReadData | SBC_FS26_FS_VPRE_OV_MASK));
        }
    }
    else
    {
        SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcErrHandleBist
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Handle Sbc Bist error event
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcErrHandleBist(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle BIST error */
    Std_ReturnType       ReturnValue    = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData         = {0};

    /* Get Detailed reason of error */
    ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_DIAG_SAFETY1_ADDR, &RxData);
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        if(!(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_ABIST1_PASS_MASK)))
        {
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "ABIST1 failed or not executed\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        if(!(SBC_BIT_ASSERT(RxData.u16ReadData , SBC_FS26_FS_ABIST2_PASS_MASK)))
        {
            /* TODO : further more procedure required after SysRs */
            SBC_DEBUG_TRC(u8PrintFlag, "ABIST2 failed or not executed\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        if((RxData.u16ReadData & SBC_FS26_FS_LBIST_STATUS_MASK) != SBC_FS26_FS_LBIST_STATUS_OK)
        {
            /* LBIST Failed */
            if((RxData.u16ReadData & SBC_FS26_FS_LBIST_STATUS_MASK) == SBC_FS26_FS_LBIST_STATUS_BYPASSED)
            {
                /* TODO : further more procedure required after SysRs */
            }
            else if((RxData.u16ReadData & SBC_FS26_FS_LBIST_STATUS_MASK) == SBC_FS26_FS_LBIST_STATUS_FAIL)
            {
                /* TODO : further more procedure required after SysRs */
                SBC_DEBUG_TRC(u8PrintFlag, "LBIST failed\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
            else
            {
                /* Do nothing, since it's a reserve status */
            }
        }
    }
    else
    {
        SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26PathCheck
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26SelfTest
 * Description         : Sbc Path Check
 */
/**********************************************************************************************************************/
static Std_ReturnType SbcFs26PathCheck(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Std_ReturnType       ReturnValue      = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData           = {0};
    uint16               u16SbcFS0BStatus = STD_HIGH;
    uint16               u16SbcFS1BStatus = STD_HIGH;
    uint16               u16SbcFS0BSense  = STD_HIGH;
    uint16               u16SbcFS1BSense  = STD_HIGH;
    uint16               u16SbcRSTBSense  = STD_HIGH;
    uint16               u16DummyCounter  = 0U;
    uint16               u16DummyTimeout  = 0U;

    do
    {
        u16DummyCounter = SBC_FS26_FSxB_RISE_TIMEOUT;
        while(u16DummyCounter != (uint16)0)
        {
            u16DummyCounter--;
        }
        u16SbcFS0BStatus = Dio_ReadChannel(DioConf_DioChannel_SBC_FS0B);
        u16DummyTimeout++;
    }while((u16SbcFS0BStatus == (uint16)STD_LOW) && (u16DummyTimeout < (uint16)SBC_PATH_CHK_TIMEOUT));

    if(u16DummyTimeout == (uint16)SBC_PATH_CHK_TIMEOUT)
    {
        SBC_DEBUG_TRC(u8PrintFlag,"SBC FS0B rise timeout\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
        ReturnValue = E_NOT_OK;
    }
    else
    {
        if(STD_HIGH != Dio_ReadChannel(DioConf_DioChannel_SBC_FS0B))
        {
            SBC_DEBUG_TRC(u8PrintFlag,"SBC FS0B not rise \r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
            ReturnValue = E_NOT_OK;
        }
    }

    ReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS0B_REQ_ASSERT);
    ReturnValue |= Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_FS1B_REQ_ASSERT);
    if(ReturnValue != (Std_ReturnType)E_OK)
    {
        SBC_DEBUG_TRC(u8PrintFlag,"FSxB Assert request Failed\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
        ReturnValue = E_NOT_OK;
    }
    else
    {
        ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &RxData);
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            u16SbcFS0BSense  = (uint16)((RxData.u16ReadData >> SBC_FS26_FS_FS0B_REQ_SHIFT)&((uint16)0x1u));
            u16SbcFS1BSense  = (uint16)((RxData.u16ReadData >> SBC_FS26_FS_FS1B_REQ_SHIFT)&((uint16)0x1u));
            u16SbcFS0BStatus = (uint16)Dio_ReadChannel(DioConf_DioChannel_SBC_FS0B);
            u16SbcFS1BStatus = (uint16)Dio_ReadChannel(DioConf_DioChannel_SBC_FS1B);
            if((u16SbcFS0BSense != u16SbcFS0BStatus) || (u16SbcFS1BSense != u16SbcFS1BStatus) )
            {
                SBC_DEBUG_TRC(u8PrintFlag, "FSxB SelfTest Failed\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
                ReturnValue = E_NOT_OK;
            }
            else
            {
                /* Before we request SBC reset, we need to set RST_CHKED_KEY first */
                ReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_MEMORY0_ADDR, SBC_FS26_RST_CHKED_KEY);
                if(ReturnValue != (Std_ReturnType)E_OK)
                {
                    SBC_DEBUG_TRC(u8PrintFlag,"Failed to write RST_CHKED_KEY\r\n");
                    RTEWriteSbcErrorLine((uint32)__LINE__);
                    ReturnValue = E_NOT_OK;
                }
                else
                {
                    ReturnValue = Sbc_fs26_WriteRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, SBC_FS26_FS_RSTB_REQ_ASSERT);
                    if(ReturnValue == (Std_ReturnType)E_OK)
                    {
                        /* If every thing right, MCU should reset here, so below code only run when something wrong */
                        ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_SAFE_IOS_1_ADDR, &RxData);
                        if(ReturnValue == (Std_ReturnType)E_OK)
                        {
                            u16SbcRSTBSense = (uint16)((RxData.u16ReadData >> SBC_FS26_FS_RSTB_REQ_SHIFT)&((uint16)0x1u));
                            if(u16SbcRSTBSense != STD_LOW)
                            {
                                SBC_DEBUG_TRC(u8PrintFlag, "RSTB request Failed\r\n");
                                RTEWriteSbcErrorLine((uint32)__LINE__);
                            }
                        }
                    }
                    ReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_MEMORY0_ADDR, 0U);
                    if(ReturnValue != (Std_ReturnType)E_OK)
                    {
                        SBC_DEBUG_TRC(u8PrintFlag,"Failed to reset RST_CHKED_KEY\r\n");
                        RTEWriteSbcErrorLine((uint32)__LINE__);
                    }
                    ReturnValue = E_NOT_OK; /* If code run into here, which means RSTB not assert, Path check failed */
                }
            }
        }
        else
        {
            SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
            ReturnValue = E_NOT_OK;
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26Diag
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : main
 * Description         : Diag what event happend and handle it.
 */
/**********************************************************************************************************************/
static void SbcFs26Diag(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Std_ReturnType       ReturnValue     = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData          = {0};
    uint8                u8Index         = (uint8)0;
    uint8                u8ErrorCounter  = (uint8)0;
    uint8                u8SbcStatusCode = (uint8)0;

    static const tSbcErrHandlerNode aSbcErrHandlerLs[] = {
        {SBC_FS26_FS_FS_COM_G_MASK,          SbcErrHandleCom},
        {SBC_FS26_FS_FS_WD_G_MASK,           SbcErrHandleWd},
        {SBC_FS26_FS_FS_IO_G_MASK,           SbcErrHandleFsIo},
        {SBC_FS26_FS_FS_REG_OVUV_G_MASK,     SbcErrHandleOvUv},
        {SBC_FS26_FS_FS_BIST_G_MASK,         SbcErrHandleBist},
    };
    static const uint8 u8SbcErrHandlerLsLen = sizeof(aSbcErrHandlerLs) / sizeof(aSbcErrHandlerLs[0]);

    /* Sbc report error happend, should process here */
    u8SbcStatusCode = SbcFs26GetDeviceState(u8PrintFlag);
    /* This status is unreachable, unless communication failed */
    if(u8SbcStatusCode == (uint8)FS_STATES_INVALID)
    {
        /* Failed to get Sbc status */
        SBC_DEBUG_TRC(u8PrintFlag,"Invalid SBC status\r\n");
        RTERequestLogMsgAdd(RTE_LOGCODE_SBC_INVAL_STATUS, RTE_LOGMSG_TYPE_ERROR, 0, (uint16)u8SbcStatusCode);
    }
    else
    {
        /* Get Detailed reason of error */
        ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_GRL_FLAGS_ADDR, &RxData);
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            for(u8Index = 0; u8Index < u8SbcErrHandlerLsLen; u8Index++)
            {
                if(SBC_BIT_ASSERT(RxData.u16ReadData , aSbcErrHandlerLs[u8Index].u16ErrMsk))
                {
                    /* Error happend, call handler */
                    ReturnValue = aSbcErrHandlerLs[u8Index].ErrHandlerFunc((uint8)TRUE);
                    if(ReturnValue != (Std_ReturnType)E_OK)
                    {
                        u8ErrorCounter++;
                    }
                }
            }

            if(u8ErrorCounter != (uint8)0)
            {
                SBC_DEBUG_TRC(u8PrintFlag,"Failed to handle event\r\n");
                /* The handler will report, if report again will cover the reason */
                /* RTEWriteSbcErrorLine((uint32)__LINE__); */
            }
            else
            {
                /* Clear fault indicator */
                (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED0_RED,   (Dio_LevelType)STD_LOW);
                (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED0_BLUE,  (Dio_LevelType)STD_LOW);
                (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_BLUE,  (Dio_LevelType)STD_LOW);
                (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_GREEN, (Dio_LevelType)STD_LOW);
            }
        }
        else
        {
            /* SBC Communication failed */
            SBC_DEBUG_TRC(u8PrintFlag,"Failed to read SBC reg\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }
    }

    /* When finish error process, should clear error flag */
    gu8SbcErrorDetected = (uint8)FALSE;
}

#define SYSSERVICE_STOP_SEC_CODE
#include "SysService_MemMap.h"  /*PRQA S 5087*/

/*====================================================================================================================*/
/*                                            Global Function Implementation                                          */
/*====================================================================================================================*/
#define SYSSERVICE_START_SEC_CODE /* PRQA S 3614 */ /* QAC Annotation:start  */
#include "SysService_MemMap.h"  /*PRQA S 5087*/ /* QAC Annotation: MemMap */

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26SelfTest
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : SbcFs26Init
 * Description         : Sbc self test
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26SelfTest(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    /* Handle BIST error */
    Std_ReturnType       ReturnValue      = (Std_ReturnType)E_OK;
    Sbc_fs26_RxFrameType RxData           = {0};
    uint8                u8SbcStatusCode  = (uint8)FS_STATES_INVALID;
    Mcu_ResetType        ResetType;

     u8SbcStatusCode = SbcFs26GetDeviceState((uint8)TRUE);
    if(u8SbcStatusCode == (uint8)FS_STATES_INVALID)
    {
        /* Failed to get Sbc status */
        SBC_DEBUG_TRC(u8PrintFlag,"Invalid SBC status\r\n");
        RTERequestLogMsgAdd(RTE_LOGCODE_SBC_INVAL_STATUS, RTE_LOGMSG_TYPE_ERROR, 0, (uint16)u8SbcStatusCode);
        RTEWriteSbcErrorLine((uint32)__LINE__);
        ReturnValue = E_NOT_OK;
    }
    else
    {
        ReturnValue = Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &RxData);
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            if((RxData.u16ReadData & SBC_FS26_FS_DBG_MODE_MASK) != SBC_FS26_FS_DBG_MODE_DEBUG)
            {
                ReturnValue = Sbc_fs26_ReadRegister(FALSE, SBC_FS26_M_MEMORY0_ADDR, &RxData);
                if(ReturnValue == (Std_ReturnType)E_OK)
                {
                    if((RxData.u16ReadData) == SBC_FS26_RST_CHKED_KEY)
                    {
                        ResetType = Mcu_GetResetReason();
                        if(ResetType == MCU_ST_DONE_RESET)
                        {
                            /* Already Check in last reboot, so pass check, clear Chked flag */
                            ReturnValue = Sbc_fs26_WriteRegister(FALSE, SBC_FS26_M_MEMORY0_ADDR, 0U);
                            if(ReturnValue != (Std_ReturnType)E_OK)
                            {
                                SBC_DEBUG_TRC(u8PrintFlag,"Failed to reset RST_CHKED_KEY\r\n");
                                RTEWriteSbcErrorLine((uint32)__LINE__);
                                ReturnValue = E_NOT_OK;
                            }
                            else
                            {
                                SBC_DEBUG_TRC(u8PrintFlag,"Self test succeed\r\n");
                            }
                        }
                    }
                    else
                    {
                        ReturnValue = SbcFs26PathCheck(u8PrintFlag);
                        if(ReturnValue != E_OK)
                        {
                            SBC_DEBUG_TRC(u8PrintFlag,"SbcFs26PathCheck failed\r\n");
                            RTEWriteSbcErrorLine((uint32)__LINE__);
                        }
                    }
                }
            }
        }
        else
        {
            SBC_DEBUG_TRC(u8PrintFlag, "SBC communication failed\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
            ReturnValue = E_NOT_OK;
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26GetDeviceState
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : Sbc Device state
 * CallByAPI           : SbcFs26Runnable100ms
 * Description         : Get Sbc Fs26 device state
 */
/**********************************************************************************************************************/
uint8 SbcFs26GetDeviceState(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Sbc_fs26_RxFrameType RxData        = {0};
    uint8                u8MaskedValue = 0U;
    uint8                u8CurrentState= (uint8)FS_STATES_INVALID;

    if ((Std_ReturnType)E_OK != Sbc_fs26_ReadRegister(TRUE, SBC_FS26_FS_STATES_ADDR, &RxData))
    {
        SBC_DEBUG_TRC(u8PrintFlag, "Failed to get SBC status\r\n");
        RTEWriteSbcErrorLine((uint32)__LINE__);
    }
    else
    {
        u8MaskedValue = (uint8)(RxData.u16ReadData & SBC_FS26_FS_FS_STATES_MASK);

        /* Check the value from FS_STATES register */
        switch (u8MaskedValue)
        {
            case 0x04U:
                /* DEBUG ENTRY */
                u8CurrentState = (uint8)FS_STATES_DEBUG_ENTRY;
                break;
            case 0x06U:
                /* ENABLE MONITORING */
                u8CurrentState = (uint8)FS_STATES_MONITORING;
                break;
            case 0x08U:
                /* RSTB RELEASE */
                u8CurrentState = (uint8)FS_STATES_RSTB_RELEASE;
                break;
            case 0x09U:
                /* FS_INIT */
                u8CurrentState = (uint8)FS_STATES_INIT_FS;
                break;
            case 0x0AU:
                /* FS0B NOT RELEASED */
                u8CurrentState = (uint8)FS_STATES_FS0B_ASSERT;
                break;
            case 0x0BU:
                /* NORMAL_FS */
                u8CurrentState = (uint8)FS_STATES_NORMAL_FS;
                break;
            default:
                /* State not valid. */
                u8CurrentState = (uint8)FS_STATES_INVALID;
                break;
        }
    }

    return u8CurrentState;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26DebugRead
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8RegAddress - Register Data
 *                       u8CrcVal     - Data CRC
 * Param-Name[out]     : pu8ReadData  - Pointer of receive data buffer.
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : Cmd
 * Description         : Read data from SBC via SPI.
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26DebugRead(uint8 u8RegAddress, uint8 u8FsFlag, uint8 *pu8ReadData)
{
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;
    uint8          au8SpiSbcRxBuffer[SBC_FS26_SPI_MASTER_DATA_LEN] = {0};
    uint8          au8SpiSbcTxBuffer[SBC_FS26_SPI_MASTER_DATA_LEN] = {0};

    if (pu8ReadData == (uint8 *)0)
    {
        ReturnValue = E_NOT_OK;
    }
    else
    {
        /* SBC M_DEVICED M/FS[31] 0 register[30-25] 0 R/T[24] 0 data[23:8] 0 crc[7:0] */
        if(u8FsFlag == 1U)
        {
            /* PRQA S 2985 2 */
            au8SpiSbcTxBuffer[0] = ((u8RegAddress & SBC_FS26_SPI_MASTER_REG_MASK) << 1) | (SBC_FS26_SPI_MASTER_FS_BIT << 7) | SBC_FS26_SPI_MASTER_READ_BIT;
        }
        else
        {
            /* PRQA S 2985 2 */
            au8SpiSbcTxBuffer[0] = ((u8RegAddress & SBC_FS26_SPI_MASTER_REG_MASK) << 1) | (SBC_FS26_SPI_MASTER_MAIN_BIT << 7) | SBC_FS26_SPI_MASTER_READ_BIT;
        }
        au8SpiSbcTxBuffer[3] = SbcFs26CalcCrc(au8SpiSbcTxBuffer);

        ReturnValue = SpiMasterTrans((uint8)SPI_MASTER_DEVICE_ID1, au8SpiSbcTxBuffer, au8SpiSbcRxBuffer, SBC_FS26_SPI_MASTER_DATA_LEN);
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            (void)memcpy(pu8ReadData, au8SpiSbcRxBuffer, SBC_FS26_SPI_MASTER_DATA_LEN);
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26DebugWrite
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8RegAddress - Register Data
 *                       pu8ReadData     - Data to write
 * Param-Name[out]     : pu8ReadData  - Pointer of receive data buffer.
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : Cmd
 * Description         : Write data to SBC via SPI.
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26DebugWrite(uint8 u8RegAddress, uint8 u8FsFlag, uint8 *pu8ReadData)
{
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;
    uint8          au8SpiSbcRxBuffer[SBC_FS26_SPI_MASTER_DATA_LEN] = {0};
    uint8          au8SpiSbcTxBuffer[SBC_FS26_SPI_MASTER_DATA_LEN] = {0};

    if (pu8ReadData == (uint8 *)0)
    {
        ReturnValue = E_NOT_OK;
    }
    else
    {
        /* SBC M_DEVICED M/FS[31] 0 register[30-25] 0 R/T[24] 0 data[23:8] 0 crc[7:0] */
        if(u8FsFlag == 1U)
        {
            au8SpiSbcTxBuffer[0] = ((u8RegAddress & SBC_FS26_SPI_MASTER_REG_MASK) << 1) | (SBC_FS26_SPI_MASTER_FS_BIT << 7) | SBC_FS26_SPI_MASTER_WRITE_BIT;
        }
        else
        {
            /* PRQA S 2985 2 */
            au8SpiSbcTxBuffer[0] = ((u8RegAddress & SBC_FS26_SPI_MASTER_REG_MASK) << 1) | (SBC_FS26_SPI_MASTER_MAIN_BIT << 7) | SBC_FS26_SPI_MASTER_WRITE_BIT;
        }
        au8SpiSbcTxBuffer[1] = *pu8ReadData;
        au8SpiSbcTxBuffer[2] = *(++pu8ReadData);
        au8SpiSbcTxBuffer[3] = SbcFs26CalcCrc(au8SpiSbcTxBuffer);

        ReturnValue = SpiMasterTrans((uint8)SPI_MASTER_DEVICE_ID1, au8SpiSbcTxBuffer, au8SpiSbcRxBuffer, SBC_FS26_SPI_MASTER_DATA_LEN);
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            (void)memcpy(pu8ReadData, au8SpiSbcRxBuffer, SBC_FS26_SPI_MASTER_DATA_LEN);
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26Init
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : None
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : main
 * Description         : Initialize SbcFs26.
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26Init(void)
{
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;
    uint8  u8Counter           = (uint8)0;
    uint8  au8TxData[4]        = {0};
    sint32 i32DummyTimeout     = (sint32)800000;

    /* Call OsIf timmer */
    OsIf_Init(NULL_PTR);

    /* Driver initialization. */
    ReturnValue = Sbc_fs26_Init(NULL_PTR);
    if(ReturnValue != (Std_ReturnType)E_OK)
    {
        SBC_DEBUG_TRC((uint8)TRUE, "Sbc Fs26 Driver initialization Failed!\r\n"); /* PRQA S 2741 */
    }

    /* In case of SBC in standby mode, send any spi query to wake SBC first */
    (void)SbcFs26DebugRead((uint8)0, (uint8)FALSE, au8TxData);
    (void)SbcFs26DebugRead((uint8)0, (uint8)FALSE, au8TxData);
    /* Delay about 10ms so SBC could wake up success */
    while(i32DummyTimeout != 0)
    {
        i32DummyTimeout--;
    }

    /* Wdg_43_fs26 initialization */
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        Wdg_43_fs26_Init(&Wdg_fs26_xConfig_VS_0);
    }

    /* Sbc Fs26 device initialization */
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        ReturnValue = Sbc_fs26_InitDevice();
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            SBC_DEBUG_TRC((uint8)TRUE, "Sbc Fs26 device initialization Failed!\r\n"); /* PRQA S 2741 */
        }
    }

    /* Set the Wdg_fs26 driver Timeout */
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        Wdg_43_fs26_SetTriggerCondition(WDG_43_FS26_MAX_TIMEOUT_U16);
    }

    /* Set the Wdg_fs26 operation mode to FAST Mode */
    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        ReturnValue = Wdg_43_fs26_SetMode(WDGIF_FAST_MODE);
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            SBC_DEBUG_TRC((uint8)TRUE, "SBC Wdg Set mode Failed!\r\n"); /* PRQA S 2741 */
        }
    }

    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        ReturnValue = SbcFs26SelfTest((uint8)TRUE);
        if((Std_ReturnType)E_OK != ReturnValue)
        {
            SBC_DEBUG_TRC((uint8)TRUE, "SBC SelfTest Failed!\r\n"); /* PRQA S 2741 */
            Sbc_fs26_Deinit();
        }
        else
        {
            gu8SbcPthChked = (uint8)TRUE;
        }
    }

    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        /* For SBC interrupt error report */
        for(; u8Counter < gu8SbcIcuChannelsLen; u8Counter++)
        {
            Icu_EnableEdgeDetection(gaSbcIcuChannels[u8Counter]);
            Icu_EnableNotification(gaSbcIcuChannels[u8Counter]);
        }
    }

    if(ReturnValue == (Std_ReturnType)E_OK)
    {
        gu8SbcInit = (uint8)TRUE;
    }
    else
    {
        /* If SBC error, Turn on Red LED */
        (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_RED, STD_HIGH);
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26Disable
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : LogSrv/Security_Sign
 * Description         : Disable SbcFs26 WatchDog.
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26Disable(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    uint8 u8Counter = (uint8)0;
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;

    if((gu8SbcInit == (uint8)TRUE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 # Not a issue */
    {
        ReturnValue = Sbc_fs26_DisableWatchdog();
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            /* Disable SBC WatchDog Failed */
            SBC_DEBUG_TRC(u8PrintFlag, "SBC disable WDG Failed!\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        /* Set the Wdg_fs26 operation mode to OFF Mode */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            ReturnValue = Wdg_43_fs26_SetMode(WDGIF_OFF_MODE);
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC set WDG mode Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            Sbc_fs26_Deinit();
            gu8SbcInit = (uint8)FALSE;
        }

        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            /* For SBC interrupt error report */
            for(; u8Counter < gu8SbcIcuChannelsLen; u8Counter++)
            {
                Icu_DisableEdgeDetection(gaSbcIcuChannels[u8Counter]);
                Icu_DisableNotification(gaSbcIcuChannels[u8Counter]);
            }
            (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_RED, STD_HIGH);
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26Enable
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : LogSrv/Security_Sign
 * Description         : Enable SbcFs26 WatchDog.
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26Enable(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;
    uint8 u8Counter = (uint8)0;

    if((gu8SbcInit == (uint8)FALSE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 # Not a issue */
    {
        /* Driver initialization. */
        ReturnValue = Sbc_fs26_Init(NULL_PTR);
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            SBC_DEBUG_TRC(u8PrintFlag, "SBC init Failed!\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            ReturnValue = Sbc_fs26_GotoInitFS();
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC goto init Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* Sbc Fs26 device initialization */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            ReturnValue = Sbc_fs26_InitDevice();
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC init Device Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* Set the Wdg_fs26 operation mode to FAST Mode */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            ReturnValue = Wdg_43_fs26_SetMode(WDGIF_FAST_MODE);
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Set WDG mode Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* For SBC interrupt error report */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            for(u8Counter = 0; u8Counter < gu8SbcIcuChannelsLen; u8Counter++)
            {
                Icu_EnableEdgeDetection(gaSbcIcuChannels[u8Counter]);
                Icu_EnableNotification(gaSbcIcuChannels[u8Counter]);
            }
            gu8SbcInit = (uint8)TRUE;
            (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_RED, STD_LOW);
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26LowPower
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : None
 * Description         : SbcFs26 enter LowPower mode, MCU shutdown.
 *                       using high-level pulse on WAKE1 to wakeup
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26LowPower(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Std_ReturnType ReturnValue = (Std_ReturnType)E_OK;
    uint8 u8Counter = (uint8)0;
    Sbc_fs26_WuSrcType WakeSrc;
    Sbc_fs26_WuPolType WakePol;

    if((gu8SbcInit == (uint8)TRUE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 # Not a issue */
    {
        WakeSrc.bWk1WuEnabled   = (boolean)TRUE;
        WakeSrc.bWk2WuEnabled   = (boolean)FALSE;
        WakeSrc.bGpio1WuEnabled = (boolean)FALSE;
        WakeSrc.bGpio2WuEnabled = (boolean)FALSE;
        WakeSrc.bLdtWuEnabled   = (boolean)FALSE;
        WakeSrc.bCsbWuEnabled   = (boolean)FALSE;

        WakePol.bWk1Polarity    = (boolean)FALSE;
        WakePol.bWk2Polarity    = (boolean)FALSE;
        WakePol.bGpio1Polarity  = (boolean)FALSE;
        WakePol.bGpio2Polarity  = (boolean)FALSE;

        ReturnValue = Sbc_fs26_SetWakeup(WakeSrc, WakePol);
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            SBC_DEBUG_TRC(u8PrintFlag, "SBC Set Wakeup Src Failed!\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            ReturnValue = Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_LPOFF);
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Enter LowPower OFF Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* For SBC interrupt error report, when SBC in StandBy mode, Safe state machine disabled */
        /* So disable all irq */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            Sbc_fs26_Deinit();
            gu8SbcInit = (uint8)FALSE;

            for(; u8Counter < gu8SbcIcuChannelsLen; u8Counter++)
            {
                Icu_DisableEdgeDetection(gaSbcIcuChannels[u8Counter]);
                Icu_DisableNotification(gaSbcIcuChannels[u8Counter]);
            }
            (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_RED, STD_HIGH);
        }
    }

    return ReturnValue;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26StandBy
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u8PrintFlag - whether to print out debug msg
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : E_OK/E_NOT_OK.
 * CallByAPI           : None
 * Description         : SbcFs26 StandBy. MCU Alive, but SBC FailSafe disable.
 *                       using high-level pulse on WAKE1/RST to wakeup
 */
/**********************************************************************************************************************/
Std_ReturnType SbcFs26StandBy(uint8 u8PrintFlag)/* PRQA S 3206 # used in debug mode */
{
    Std_ReturnType ReturnValue   = (Std_ReturnType)E_OK;
    uint8              u8Counter = (uint8)0;
    Sbc_fs26_WuSrcType WakeSrc;
    Sbc_fs26_WuPolType WakePol;

    if((gu8SbcInit == (uint8)TRUE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 # Not a issue */
    {
        /* Set the Wdg_fs26 operation mode to OFF Mode */
        ReturnValue = Wdg_43_fs26_SetMode(WDGIF_OFF_MODE);
        if(ReturnValue != (Std_ReturnType)E_OK)
        {
            SBC_DEBUG_TRC(u8PrintFlag, "SBC Set WDG mode Failed!\r\n");
            RTEWriteSbcErrorLine((uint32)__LINE__);
        }

        /* Set Wakeup Source */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            WakeSrc.bWk1WuEnabled   = (boolean)TRUE;
            WakeSrc.bWk2WuEnabled   = (boolean)FALSE;
            WakeSrc.bGpio1WuEnabled = (boolean)FALSE;
            WakeSrc.bGpio2WuEnabled = (boolean)FALSE;
            WakeSrc.bLdtWuEnabled   = (boolean)FALSE;
            WakeSrc.bCsbWuEnabled   = (boolean)TRUE;

            WakePol.bWk1Polarity    = (boolean)FALSE;
            WakePol.bWk2Polarity    = (boolean)FALSE;
            WakePol.bGpio1Polarity  = (boolean)FALSE;
            WakePol.bGpio2Polarity  = (boolean)FALSE;

            ReturnValue = Sbc_fs26_SetWakeup(WakeSrc, WakePol);
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Set Wakeup Src Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* Disable WDG driver, so it won't feed SBC WDG */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            ReturnValue = Sbc_fs26_SetOperatingMode(SBC_FS26_OPMODE_STANDBY);
            if(ReturnValue != (Std_ReturnType)E_OK)
            {
                SBC_DEBUG_TRC(u8PrintFlag, "SBC Enter StandBy Failed!\r\n");
                RTEWriteSbcErrorLine((uint32)__LINE__);
            }
        }

        /* For SBC interrupt error report, when SBC in StandBy mode, Safe state machine disabled */
        /* So disable all irq */
        if(ReturnValue == (Std_ReturnType)E_OK)
        {
            gu8SbcInit = (uint8)FALSE;
            /* For SBC interrupt error report */
            for(; u8Counter < gu8SbcIcuChannelsLen; u8Counter++)
            {
                Icu_DisableEdgeDetection(gaSbcIcuChannels[u8Counter]);
                Icu_DisableNotification(gaSbcIcuChannels[u8Counter]);
            }

            (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_RED, STD_HIGH);
        }
    }

    return ReturnValue;
}


/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26SetWdgTimeOut
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : u16TimeOut - TimeOut Value
 * Param-Name[out]     : None
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : main
 * Description         : Set Wdg Fs26 TimeOut Value.
 */
/**********************************************************************************************************************/
void SbcFs26SetWdgTimeOut(uint16 u16TimeOut)
{
    if((gu8SbcInit == (uint8)TRUE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 # Not a issue */
    {
        Wdg_43_fs26_SetTriggerCondition(u16TimeOut);
    }
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26Runnable
 * Service ID          : None
 * Sync/Async          : Synchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[in]      : TaskId - Runing task
 * Param-Name[in]      : StateMode - State mode
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : Task Schedule
 * Description         : Sbc Runnable
 */
/**********************************************************************************************************************/
void SbcFs26Runnable(tRteTaskId TaskId, tRteStateMachine StateMode)
{
    uint32 u32ErrorLine    = 0;
    uint32 u32PreErrorLine = 0;

    UNUSED_PARAM(StateMode);

    RTEProgFlowCal(TaskId, RTE_PROGFLOW_MOD_SBC);

    if ((TaskId == RTE_TASK_100MS) && (gu8SbcInit == (uint8)TRUE) && (gu8SbcPthChked == (uint8)TRUE)) /* PRQA S 3415 */
    {
        if(gu8SbcInit == (uint8)TRUE)
        {
            /* Refresh WDG Timeout value first, in case of error handle cost too much time */
            Wdg_43_fs26_SetTriggerCondition(SBC_FS26_WDG_REFRESH_TIMEOUT);
        }

        if(gu8SbcErrorDetected == (uint8)TRUE)
        {
            SbcFs26Diag((uint8)TRUE);
        }

        RTE_Read_SbcErrorLine(&u32ErrorLine);
        if(u32ErrorLine != (uint32)0)
        {
            RTE_Read_SbcPreErrorLine(&u32PreErrorLine);
            /* Report different error */
            if(u32ErrorLine != u32PreErrorLine)
            {
                /* some error happend, report and clear */
                CLI_PRINT("[SBC]: error line: %u\r\n", u32ErrorLine);
                RTEWriteSbcPreErrorLine(u32ErrorLine);
            }
            RTEWriteSbcErrorLine(0U);
        }
    }
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFs26ISR
 * Service ID          : None
 * Sync/Async          : Asynchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[out]     : None
 * Param-Name[in]      : None
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : Interrupt
 * Description         : Sbc error interrupt
 */
/**********************************************************************************************************************/
void SbcFs26ISR(void) /* PRQA S 3408 */
{
    (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED0_RED, (Dio_LevelType)STD_HIGH);

    /* Sbc report error happend, should process error in ISR */
    /* Set Flag and wait for Runnable task to handle it */
    gu8SbcErrorDetected = (uint8)TRUE;
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcWdgRefreshNotify
 * Service ID          : None
 * Sync/Async          : Asynchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[out]     : None
 * Param-Name[in]      : u16RegValue - FS_GRL_FLAGS value
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : Interrupt
 * Description         : Sbc watch dog refresh notification, will be called every refresh
 */
/**********************************************************************************************************************/
void SbcWdgRefreshNotify(const uint16 u16RegValue)
{
    if(SBC_BIT_ASSERT(u16RegValue , SBC_FS26_FS_FS_WD_G_MASK))
    {
        /* Error happend, call handler */
        (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED0_BLUE, (Dio_LevelType)STD_HIGH);
        /* Sbc report error happend, should process error in ISR */
        /* Set Flag and wait for Runnable task to handle it */
        gu8SbcErrorDetected = (uint8)TRUE;
    }
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFS0BISR
 * Service ID          : None
 * Sync/Async          : Asynchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[out]     : None
 * Param-Name[in]      : None
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : Interrupt
 * Description         : Sbc FS0B error interrupt
 */
/**********************************************************************************************************************/
void SbcFS0BISR(void) /* PRQA S 3408 */
{
    (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_BLUE, (Dio_LevelType)STD_HIGH);
    SbcFs26Diag((uint8)FALSE);
}

/**********************************************************************************************************************/
/*
 * FunctionName        : SbcFS1BISR
 * Service ID          : None
 * Sync/Async          : Asynchronous
 * Reentrancy          : Non-reentrant
 * Param-Name[out]     : None
 * Param-Name[in]      : None
 * Param-Name[in/out]  : None
 * Return              : None
 * CallByAPI           : Interrupt
 * Description         : Sbc FS1B error interrupt
 */
/**********************************************************************************************************************/
void SbcFS1BISR(void) /* PRQA S 3408 */
{
    (void)Dio_WriteChannel(DioConf_DioChannel_RGBLED1_GREEN, (Dio_LevelType)STD_HIGH);
    SbcFs26Diag((uint8)FALSE);
}

/* PRQA S 0862  2*/
#define SYSSERVICE_STOP_SEC_CODE /* PRQA S 3614 */ /* QAC Annotation:end  */
#include "SysService_MemMap.h" /*PRQA S 5087*/  /* QAC Annotation: MemMap */

#endif /* 0 */

