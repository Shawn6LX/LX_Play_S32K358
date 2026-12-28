/**
*   @file    SafetyBase_S32K3XX_SAF.h
*   @version 1.0.6
*
*   @brief   S32_SPD SafetyBase - Module specific platform header file.
*   @details This file defines platform specific HW registers and unions for SAF product.
*            This file is not intended to be used by a user application as the content is verified
*            for internal SAF use only. Please use HW system header files from RTD product instead.
*
*   @addtogroup SAFETY_BASE_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2017-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly
*   in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifndef SAFETY_BASE_S32K3XX_SAF_H
#define SAFETY_BASE_S32K3XX_SAF_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 Please keep this SAF modules order in the content below:

 Bist
 Bist+others - shared
 eMcem
 eMcem+others - shared
 mSel
 mSel+others - shared
 SafetyBase
 SafetyBase+others - shared
 sBoot
 sBoot+others - shared
 sCheck
 sCheck+others - shared
 sReco
 sReco+others - shared

 Notes:
 Registers and unions are overtaken from AMP Header Files bitbucket project.
 For registers and unions created by SAF member, please use prefix SAFETYBASE_
 If some macros are reused right from RTD Base, don't paste the content here, rather include the RTD header file and here just put a note which IPs are reused by your module from RTD Base.
*/

/******************* List of IPs used by each SAF module  *******************
* Bist - as per @usage in this file:
* Bist - reused from RTD Base:
* Bist - defined in the module's source code:
* eMcem - as per @usage in this file:                   EIM, FCCU, SRAM, DCM_GPR, XBIC
* eMcem - reused from RTD Base:                         none
* eMcem - defined in the module's source code:          FCCU, ERM
* mSel - as per @usage in this file:                    none
* mSel - reused from RTD Base:                          none
* mSel - defined in the module's source code:           none
* SafetyBase - as per @usage in this file:              none
* SafetyBase - reused from RTD Base:                    none
* SafetyBase - defined in the module's source code:     none
* sBoot - as per @usage in this file:                   CMU_FC, CMU_FM, eDMA, EMAC, FCCU, GMAC, FLEXCAN, MC_CGM, MC_RGM, PIT, SCB, SIUL2, SPI, STM, SWT, XRDC
*                                                       Rm(XRDC), Port(SIUL) - configuration plugin outputs
* sBoot - reused from RTD Base:
* sBoot - defined in the module's source code:
* sCheck - as per @usage in this file:                  EIM, FCCU, INTM, FLASH, SRAM, XBIC, SCB, CMU_FC, CMU_FM, ERM, EDMA, MSCM, STM, MC_RGM, SWT, XRDC, MC_CGM, GPR
* sCheck - reused from RTD Base:
* sCheck - defined in the module's source code:
* sReco - as per @usage in this file:                   MC_ME
* sReco - reused from RTD Base:                         none
* sReco - defined in the module's source code:          none
****************************************************************/



/**
* @page misra_violations MISRA-C:2012 violations
*
* @section safetybase_s32k3xx_h_REF0601
* Violates MISRA 2012 Required Rule 6.1, Bitfields of any underlying type are allowed by supported
* compilers.
*
*/


/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "S32_SAF_Version.h"
#include "Std_Types.h"
#include "SafetyBase_Cfg.h"


/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define SAFETY_BASE_S32K3XX_SW_MAJOR_VERSION             1
#define SAFETY_BASE_S32K3XX_SW_MINOR_VERSION             0
#define SAFETY_BASE_S32K3XX_SW_PATCH_VERSION             6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((SAFETY_BASE_S32K3XX_SW_MAJOR_VERSION != S32_SAF_SW_MAJOR_VERSION) || \
     (SAFETY_BASE_S32K3XX_SW_MINOR_VERSION != S32_SAF_SW_MINOR_VERSION) || \
     (SAFETY_BASE_S32K3XX_SW_PATCH_VERSION != S32_SAF_SW_PATCH_VERSION))
#error "Software Version Numbers of SafetyBase_S32K3XX.h and S32_SPD version are different"
#endif


/*==================================================================================================
*                                          CONSTANTS
==================================================================================================*/
#if (SAFETY_BASE_S32K3XX == 1)

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/**
 * MC_ME
 * @usage: sReco
*/
#define MC_ME_BASE_ADDR         (0x402DC000UL)
#define MC_ME                   (*(volatile struct MC_ME_tag *)MC_ME_BASE_ADDR)


/**
 * FCCU
 * @usage: eMcem, sCheck, sBoot
*/
#define FCCU_BASE_ADDR          (0x40384000UL)
#define FCCU                    (*(volatile struct FCCU_tag *) FCCU_BASE_ADDR)

#define FCCU_NCF_E                  FCCU.NCF_E
#define FCCU_NCF_TOE                FCCU.NCF_TOE
#define FCCU_EOUT_SIG_EN            FCCU.EOUT_SIG_EN
#define FCCU_NMI_EN                 FCCU.NMI_EN
#define FCCU_NCFS_CFG               FCCU.NCFS_CFG

/**
 * EIM
 * @usage: sCheck, eMcem
*/
#define EIM_EICHD_WORDS_PER_CHANNEL 9U
#define EIM_CHANNELS_COUNT          32U
#define EIM_ADDR                (0x40258000UL) /* Used for S32K322/S32K324/S32K344/S32K342/S32K341/S32K314/S32K312/S32K311/S32K310 platforms */
#define EIM                     (*(volatile struct EIM_tag *)EIM_ADDR)
#define EIM_0_ADDR              (0x4050C000UL)
#define EIM_0                   (*(volatile struct EIM_tag *)EIM_0_ADDR)
#define EIM_1_ADDR              (0x40510000UL)
#define EIM_1                   (*(volatile struct EIM_tag *)EIM_1_ADDR)
#define EIM_2_ADDR              (0x40514000UL)
#define EIM_2                   (*(volatile struct EIM_tag *)EIM_2_ADDR)
#define EIM_3_ADDR              (0x40518000UL)
#define EIM_3                   (*(volatile struct EIM_tag *)EIM_3_ADDR)


/**
 * DCM_GPR
 * @usage: eMcem
*/
#define DCM_BASE_ADDR           (0x402AC000UL)
#define DCM_GPR                 (*(volatile struct DCM_GPR_tag *) DCM_BASE_ADDR)


/**
 * SRAM
 * @usage: eMcem, sCheck
*/
#if(1 == SAFETY_BASE_S32K389)
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM1_BASE_ADDR         (0x20480000UL)
#define SRAM2_BASE_ADDR         (0x20500000UL)
#define SRAM3_BASE_ADDR         (0x20580000UL)
#define SRAM0_SIZE              (0x00080000UL) /* 512 KB */
#define SRAM1_SIZE              (0x00080000UL) /* 512 KB */
#define SRAM2_SIZE              (0x00080000UL) /* 512 KB */
#define SRAM3_SIZE              (0x00060000UL) /* 384 KB */
#elif ( (1 == SAFETY_BASE_S32K328) || (1 == SAFETY_BASE_S32K338) || (1 == SAFETY_BASE_S32K348) || (1 == SAFETY_BASE_S32K356) || (1 == SAFETY_BASE_S32K358) || (1 == SAFETY_BASE_S32K388) )
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM1_BASE_ADDR         (0x20440000UL)
#define SRAM2_BASE_ADDR         (0x20480000UL)
#define SRAM0_SIZE              (0x00040000UL) /* 256 KB */
#define SRAM1_SIZE              (0x00040000UL) /* 256 KB */
#define SRAM2_SIZE              (0x00040000UL) /* 256 KB */
#elif ( (1 == SAFETY_BASE_S32K314) || (1 == SAFETY_BASE_S32K324) || (1 == SAFETY_BASE_S32K344) )
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM1_BASE_ADDR         (0x20428000UL)
#define SRAM0_SIZE              (0x00028000UL) /* 160 KB */
#define SRAM1_SIZE              (0x00028000UL) /* 160 KB */
#elif (1 == SAFETY_BASE_S32K312)
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM0_SIZE              (0x00018000UL) /* 96 KB */
#elif ( (1 == SAFETY_BASE_S32K341) || (1 == SAFETY_BASE_S32K322) || (1 == SAFETY_BASE_S32K342) )
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM0_SIZE              (0x00010000UL) /* 64 KB */
#elif ( (1 == SAFETY_BASE_S32K310) )
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM0_SIZE              (0x00004000UL) /* 16 KB */
#else
#define SRAM0_BASE_ADDR         (0x20400000UL)
#define SRAM0_SIZE              (0x00008000UL) /* 32 KB */
#endif /* ( (1 == SAFETY_BASE_S32K328) || (1 == SAFETY_BASE_S32K338) || (1 == SAFETY_BASE_S32K348) || (1 == SAFETY_BASE_S32K356) || (1 == SAFETY_BASE_S32K358) || (1 == SAFETY_BASE_S32K388) ) */

#define SRAM_SIZE               (SRAM0_SIZE + SRAM1_SIZE + SRAM2_SIZE)


/**
 * XBIC
 * @usage: eMcem, sCheck
*/
#define XBIC_MAIN               (*(volatile struct XBIC_tag *)0x40204000UL)
#define XBIC_PERIPHERAL         (*(volatile struct XBIC_tag *)0x40208000UL)
#define XBIC_EDMA               (*(volatile struct XBIC_tag *)0x40404000UL)
#define XBIC_M7_TCM             (*(volatile struct XBIC_tag *)0x40400000UL)
#define XBIC_PRAM_TCM           (*(volatile struct XBIC_tag *)0x40408000UL)
#define XBIC_AXBS_ACE_HSE       (*(volatile struct XBIC_tag *)0x40008000UL)
#define XBIC_AXBS_ACE           (*(volatile struct XBIC_tag *)0x4040C000UL)


/**
 * ERM
 * @usage: sCheck, eMcem
*/
#define ERM                     (*(volatile struct ERM_tag *) 0x4025C000UL)
#define ERM_1                   (*(volatile struct ERM_tag *) 0x4000C000UL)


/**
 * CMU FC
 * @usage: sCheck, sBoot
*/
#define CMU_FC_BASE_ADDR            (0x402BC000UL)
#define NUM_CMU_FC_INSTANCES        (7U)
#define CMU_FC_SIZEOF               (0x20U)
#define CMU_FC_REF(index)           (*(volatile struct CMU_FC_tag *) (CMU_FC_BASE_ADDR + (((index) % NUM_CMU_FC_INSTANCES) * CMU_FC_SIZEOF)))

#define CMU_FC_0 CMU_FC_REF(0U)
#define CMU_FC_3 CMU_FC_REF(3U)
#define CMU_FC_4 CMU_FC_REF(4U)
#define CMU_FC_6 CMU_FC_REF(6U)


/**
 * CMU FM
 * @usage: sCheck, sBoot
*/
#define CMU_FM_BASE_ADDR            (0x402BC000UL)
#define NUM_CMU_FM_INSTANCES        (3U)
#define CMU_FM_SIZEOF               (0x20U)
#define CMU_FM_REF(index)           (*(volatile struct CMU_FM_tag *) (CMU_FM_BASE_ADDR + (((index) % NUM_CMU_FM_INSTANCES) * CMU_FM_SIZEOF)))

#define CMU_FM_1 CMU_FM_REF(1U)
#define CMU_FM_2 CMU_FM_REF(2U)


/**
 * eDMA_0
 * @usage: sCheck, sBoot
*/
#define EDMA_0_MP_BASE_ADDR         (0x4020C000UL)
#define EDMA_0_TCD_GRP1_BASE_ADDR   (0x40210000UL)
#define EDMA_0_TCD_GRP2_BASE_ADDR   (0x40410000UL)
#define EDMA_0_MP                   (*(volatile struct eDMA_MP_tag *)  EDMA_0_MP_BASE_ADDR)
#define EDMA_0_TCD_GRP1             (*(volatile struct eDMA_0_TCD_GRP1_tag *) EDMA_0_TCD_GRP1_BASE_ADDR)
#define EDMA_0_TCD_GRP2             (*(volatile struct eDMA_0_TCD_GRP2_tag *) EDMA_0_TCD_GRP2_BASE_ADDR)

#define AES_EDMA_FEED_MP_BASE_ADDR  (0x403C2000UL)
#define AES_EDMA_FEED_TCD_BASE_ADDR (0x403D1000UL)
#define AES_EDMA_FEED_MP            (*(volatile struct eDMA_MP_tag *)  AES_EDMA_FEED_MP_BASE_ADDR)
#define AES_EDMA_FEED_TCD           (*(volatile struct eDMA_TCD_tag *)  AES_EDMA_FEED_TCD_BASE_ADDR)

#define AES_EDMA_RESULT_MP_BASE_ADDR  (0x403C5000UL)
#define AES_EDMA_RESULT_TCD_BASE_ADDR (0x403D5000UL)
#define AES_EDMA_RESULT_MP            (*(volatile struct eDMA_MP_tag *)  AES_EDMA_RESULT_MP_BASE_ADDR)
#define AES_EDMA_RESULT_TCD           (*(volatile struct eDMA_TCD_tag *)  AES_EDMA_RESULT_TCD_BASE_ADDR)

/**
 * EMAC
 * @usage: sBoot
*/
#define EMAC_0_BASE_ADDRESS         (0x40480000UL)
#define EMAC_0                      (*(volatile struct EMAC_tag *)EMAC_0_BASE_ADDRESS)

/**
 * GMAC
 * @usage: sBoot
*/
#define GMAC_0 (*(volatile struct GMAC_tag *) 0x40484000UL)
#define GMAC_1 (*(volatile struct GMAC_tag *) 0x40488000UL)



/**
 * FLASH
 * @usage: sCheck
*/
#define FLASH                       (*(volatile struct FLASH_tag *) 0x402EC000UL)
#define FLASH_1                     (*(volatile struct FLASH_tag *) 0x40580000UL)
#define PFLASH                      (*(volatile struct PFLASH_tag *) 0x40268000UL)
#define PFLASH_1                    (*(volatile struct PFLASH_tag *) 0x40068000UL)


/**
 * INTM
 * @usage: sCheck
*/
#define INTM_0_BASE_ADDRESS         (0x4027C000UL)
#define INTM_0                      (*(volatile struct INTM_tag *)INTM_0_BASE_ADDRESS)


/**
 * MSCM
 * @usage: sCheck
*/
#define MSCM_BASE_ADDR              (0x40260000UL)
#define MSCM                        (*(volatile struct MSCM_tag *) MSCM_BASE_ADDR)


/**
 * MC_CGM
 * @usage: sCheck, sBoot
*/
#define MC_CGM_0_BASE_ADDR          (0x402D8000UL)
#define MC_CGM_0                    (*(volatile struct MC_CGM_tag *) MC_CGM_0_BASE_ADDR)


/**
 * MC_RGM
 * @usage: sCheck, sBoot
*/
#define MC_RGM_BASE_ADDR            (0x4028C000UL)
#define MC_RGM                      (*(volatile struct MC_RGM_tag *) MC_RGM_BASE_ADDR)


/**
 * MU - Messaging Unit
 * @usage:
*/
#define MUB_0_BASE_ADDR             (0x4038C000UL)
#define MUB_1_BASE_ADDR             (0x404EC000UL)
#define MUB_2_BASE_ADDR             (0x400BC000UL)
#define MUB_0                       (*(volatile struct MUB_tag *) MUB_0_BASE_ADDR)
#define MUB_1                       (*(volatile struct MUB_tag *) MUB_1_BASE_ADDR)
#define MUB_2                       (*(volatile struct MUB_tag *) MUB_2_BASE_ADDR)


/**
 * PIT
 * @usage: sBoot
*/
#define PIT_0_BASE_ADDR             (0x400B0000UL)
#define PIT_1_BASE_ADDR             (0x400B4000UL)
#define PIT_2_BASE_ADDR             (0x402FC000UL)
#define PIT_3_BASE_ADDR             (0x40300000UL)
#define PIT_0                       (*(volatile struct PIT_tag *) PIT_0_BASE_ADDR)
#define PIT_1                       (*(volatile struct PIT_tag *) PIT_1_BASE_ADDR)
#define PIT_2                       (*(volatile struct PIT_tag *) PIT_2_BASE_ADDR)
#define PIT_3                       (*(volatile struct PIT_tag *) PIT_3_BASE_ADDR)

/**
 * SPI
 * @usage: sBoot
*/
#define SPI_0_BASE_ADDR           (0x40358000UL)
#define SPI_1_BASE_ADDR           (0x4035C000UL)
#define SPI_2_BASE_ADDR           (0x40360000UL)
#define SPI_3_BASE_ADDR           (0x40364000UL)
#define SPI_4_BASE_ADDR           (0x404BC000UL)
#define SPI_5_BASE_ADDR           (0x404C0000UL)

#define SPI_0                     (*(volatile struct SPI_tag *) SPI_0_BASE_ADDR)
#define SPI_1                     (*(volatile struct SPI_tag *) SPI_1_BASE_ADDR)
#define SPI_2                     (*(volatile struct SPI_tag *) SPI_2_BASE_ADDR)
#define SPI_3                     (*(volatile struct SPI_tag *) SPI_3_BASE_ADDR)
#define SPI_4                     (*(volatile struct SPI_tag *) SPI_4_BASE_ADDR)
#define SPI_5                     (*(volatile struct SPI_tag *) SPI_5_BASE_ADDR)

/**
 * FLEXCAN
 * @usage: sBoot
 */
#define CANFD_0_BASE_ADDR           (0x40304000UL)
#define CANFD_1_BASE_ADDR           (0x40308000UL)
#define CANFD_2_BASE_ADDR           (0x4030C000UL)
#define CANFD_3_BASE_ADDR           (0x40310000UL)
#define CANFD_4_BASE_ADDR           (0x40314000UL)
#define CANFD_5_BASE_ADDR           (0x40318000UL)
#define CANFD_6_BASE_ADDR           (0x4031C000UL)
#define CANFD_7_BASE_ADDR           (0x40320000UL)
#define CANFD_8_BASE_ADDR           (0x40570000UL)
#define CANFD_9_BASE_ADDR           (0x40574000UL)
#define CANFD_10_BASE_ADDR          (0x40578000UL)
#define CANFD_11_BASE_ADDR          (0x4057C000UL)
#define CANFD_0                     (*(volatile struct FLEXCAN_tag *) CANFD_0_BASE_ADDR)
#define CANFD_1                     (*(volatile struct FLEXCAN_tag *) CANFD_1_BASE_ADDR)
#define CANFD_2                     (*(volatile struct FLEXCAN_tag *) CANFD_2_BASE_ADDR)
#define CANFD_3                     (*(volatile struct FLEXCAN_tag *) CANFD_3_BASE_ADDR)
#define CANFD_4                     (*(volatile struct FLEXCAN_tag *) CANFD_4_BASE_ADDR)
#define CANFD_5                     (*(volatile struct FLEXCAN_tag *) CANFD_5_BASE_ADDR)
#define CANFD_6                     (*(volatile struct FLEXCAN_tag *) CANFD_6_BASE_ADDR)
#define CANFD_7                     (*(volatile struct FLEXCAN_tag *) CANFD_7_BASE_ADDR)
#define CANFD_8                     (*(volatile struct FLEXCAN_tag *) CANFD_8_BASE_ADDR)
#define CANFD_9                     (*(volatile struct FLEXCAN_tag *) CANFD_9_BASE_ADDR)
#define CANFD_10                    (*(volatile struct FLEXCAN_tag *) CANFD_10_BASE_ADDR)
#define CANFD_11                    (*(volatile struct FLEXCAN_tag *) CANFD_11_BASE_ADDR)

/**
 * SCB
 * @usage: sCheck, sBoot
*/
#define SCB                         (*(volatile struct SCB_tag *)0xE000E000UL)
#define SCB_BFSR_PRECISERR_MASK     (0x02U)
#define SCB_BFSR_IMPRECISERR_MASK   (0x04U)
#define SCB_BFSR_BFARVALID_MASK     (0x80U)

/**
 * STM
 * @usage: sCheck, sBoot
*/
#define STM_0_BASE_ADDR             (0x40274000UL)
#define STM_1_BASE_ADDR             (0x40474000UL)
#define STM_2_BASE_ADDR             (0x40478000UL)
#define STM_3_BASE_ADDR             (0x4047C000UL)
#define STM_0                       (*(volatile struct STM_tag *) STM_0_BASE_ADDR)
#define STM_1                       (*(volatile struct STM_tag *) STM_1_BASE_ADDR)
#define STM_2                       (*(volatile struct STM_tag *) STM_2_BASE_ADDR)
#define STM_3                       (*(volatile struct STM_tag *) STM_3_BASE_ADDR)


/**
 * SWT
 * @usage: sCheck, sBoot
*/
#define SWT_0_BASE_ADDR             (0x40270000UL)
#define SWT_1_BASE_ADDR             (0x4046C000UL)
#define SWT_2_BASE_ADDR             (0x40470000UL)
#define SWT_3_BASE_ADDR             (0x40070000UL)
#define SWT_0                       (*(volatile struct SWT_tag *) SWT_0_BASE_ADDR)
#define SWT_1                       (*(volatile struct SWT_tag *) SWT_1_BASE_ADDR)
#define SWT_2                       (*(volatile struct SWT_tag *) SWT_2_BASE_ADDR)
#define SWT_3                       (*(volatile struct SWT_tag *) SWT_3_BASE_ADDR)


/**
 * XRDC
 * @usage: sCheck
*/
#define XRDC_MASTERS_MAX_NUM        (64U)
#define XRDC_MRCFG_MAX_NUM          (16U)
#define XRDC_DERR_MAX_NUM           (48U)
#define XRDC_PID_MAX_NUM            (64U)
#define XRDC_MDA_MAX_NUM            (8U)
#define XRDC_PAC_MAX_NUM            (4U)
#define XRDC_PDAC_MAX_NUM           (128U)
#define XRDC_MRC_MAX_NUM            (16U)
#define XRDC_MRGD_MAX_NUM           (16U)
#define XRDC_DOMAINS_MAX_NUM        (8U)
#define NUM_XRDC_INSTANCES          (1U)
#define XRDC_BASE_ADDR              (0x40278000UL)
#define XRDC                        (*(volatile struct XRDC_tag *)XRDC_BASE_ADDR)


/**
 * XRDC
 * @usage: sBoot
*/
#define SAFETYBASE_XRDC_MDA_DID_SELECT_SHIFT_U32                ((uint32)4)
#define SAFETYBASE_XRDC_DID_BYPASS_SHIFT_U32                    ((uint32)8)
#define SAFETYBASE_XRDC_DID_FIELD_USED                          ((uint32)0x00000000<<SAFETYBASE_XRDC_MDA_DID_SELECT_SHIFT_U32)
#define SAFETYBASE_XRDC_DID_BYPASS_NOT_USED                     ((uint32)0x00000000<<SAFETYBASE_XRDC_DID_BYPASS_SHIFT_U32)


#if (   (SAFETY_BASE_S32K310 == 1) \
     || (SAFETY_BASE_S32K311 == 1) \
     || (SAFETY_BASE_S32K312 == 1))
  #define SAFETYBASE_XRDC_DOMAIN_COUNT                          (uint32)(0x2UL)

#elif (   (SAFETY_BASE_S32K358 == 1) \
       || (SAFETY_BASE_S32K348 == 1) \
       || (SAFETY_BASE_S32K338 == 1) \
       || (SAFETY_BASE_S32K328 == 1))
  #define SAFETYBASE_XRDC_DOMAIN_COUNT                          (uint32)(0x4UL)

#elif (   (SAFETY_BASE_S32K388 == 1) \
       || (SAFETY_BASE_S32K389 == 1))
  #define SAFETYBASE_XRDC_DOMAIN_COUNT                          (uint32)(0x5UL)

#else
  #define SAFETYBASE_XRDC_DOMAIN_COUNT                          (uint32)(0x3UL)
#endif

#define SAFETYBASE_XRDC_MAX_MRCS                                ((uint32)0x6)
#define SAFETYBASE_XRDC_MAX_MDACS                               ((uint32)0xA)


#define SAFETYBASE_XRDC_PDAC_GROUPS_ARRAY_NAME                  PdacGroupsSizesArray

#if (SAFETY_BASE_S32K312 == 1)
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x12UL)

#elif (   (SAFETY_BASE_S32K310 == 1) \
     || (SAFETY_BASE_S32K311 == 1))
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x13UL)

#elif (SAFETY_BASE_S32K338 == 1)
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x1AUL)

#elif (   (SAFETY_BASE_S32K341 == 1) \
       || (SAFETY_BASE_S32K342 == 1) \
       || (SAFETY_BASE_S32K322 == 1))
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x1BUL)

#elif (   (SAFETY_BASE_S32K328 == 1) \
       || (SAFETY_BASE_S32K358 == 1) \
       || (SAFETY_BASE_S32K356 == 1))
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x1CUL)

#elif (   (SAFETY_BASE_S32K314 == 1) \
       || (SAFETY_BASE_S32K324 == 1) \
       || (SAFETY_BASE_S32K344 == 1) \
       || (SAFETY_BASE_S32K348 == 1))
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x1DUL)

#elif (SAFETY_BASE_S32K388 == 1)
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x22UL)

#elif (SAFETY_BASE_S32K389 == 1)
  #define SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE                (uint32)(0x23UL)
#endif

#define SAFETYBASE_XRDC_PDAC_GROUPS_SIZES                       {\
                                                                  SAFETYBASE_XRDC_0_PDAC_GROUP_DESC_SIZE\
                                                                }

#define SAFETYBASE_XRDC_PDAC_GROUP_DESC_SIZE(instance)          (SAFETYBASE_XRDC_PDAC_GROUPS_ARRAY_NAME[instance])

#define SAFETYBASE_XRDC_MDACFG_OFFSET                           ((uint32)0x100U)
#define SAFETYBASE_XRDC_MDACFG_ADDR_ADDR32(instance,idx)        ((uint32)(XRDC_MOD_BASEADDR_ADDR32((instance)) + (uint32)SAFETYBASE_XRDC_MDACFG_OFFSET + (uint32)(idx)))


/**
 * SIUL2
 * @usage: sBoot
 */
#define SAFETYBASE_SIUL2_0_BASE_ADDR  ((uint32) 0x40290000UL)

#define SIUL2_BASE_ADDRS_ARRAY_NAME     SiulAddrs

#define IP_SIUL2_BASE_ADDRS_ARRAY {\
                                SAFETYBASE_SIUL2_0_BASE_ADDR,\
                                  }

#define SAFETYBASE_SIUL2_MSCR_ADDR32(instance, pin) ((uint32)SIUL2_BASE_ADDRS_ARRAY_NAME[instance] + (uint32)0x0240UL + (uint32)((pin)<<2))


/**
 * GPR
 * @usage: sCheck
*/
#define CONFIG_GPR (*(volatile struct CONFIGURATION_GPR_tag *) 0x4039C000UL)

/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/**
* @brief        MC_CGM's available clock sources.
* @details      Specifies the unified clock sources's IDs to be used for all the MC_CGM's muxes.
*/
typedef enum
{
    MC_CGM_ClockSource_FIRC = 0,
    MC_CGM_ClockSource_SIRC = 1,
    MC_CGM_ClockSource_FXOSC = 2,
    MC_CGM_ClockSource_SXOSC = 4,
    MC_CGM_ClockSource_PLL_PHI0 = 8,
    MC_CGM_ClockSource_PLL_PHI1 = 9,
    MC_CGM_ClockSource_CORE_CLK = 16,
    MC_CGM_ClockSource_HSE_CLK = 19,
    MC_CGM_ClockSource_AIPS_PLAT_CLK = 22,
    MC_CGM_ClockSource_AIPS_SLOW_CLK = 23,
    MC_CGM_ClockSource_EMAC_RMII_TX_CLK = 24,
    MC_CGM_ClockSource_EMAC_RX_CLK = 25
} t_MC_CGM_ClockSource;

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/
/**
* @brief          vuint8 type is declared as volatile unsigned char.
* @details        This is done to fulfill MISRA 2012 Required Rule 6.4 - Bit fields shall only be
*                 defined to be of type unsigned int or signed int.
*/
typedef volatile unsigned char  vuint8;

/**
* @brief          vuint16 type is declared as volatile unsigned short.
* @details        This is done to fulfill MISRA 2012 Required Rule 6.4 - Bit fields shall only be
*                 defined to be of type unsigned int or signed int.
*/
typedef volatile unsigned short vuint16;

/**
* @brief          vuint32 type is declared as volatile unsigned int.
* @details        This is done to fulfill MISRA 2012 Required Rule 6.4 - Bit fields shall only be
*                 defined to be of type unsigned int or signed int.
*/
typedef volatile unsigned int   vuint32;

/**
* @brief          vuint64 type is declared as volatile unsigned long long.
* @details        This is done to fulfill MISRA 2012 Required Rule 6.4 - Bit fields shall only be
*                 defined to be of type unsigned int or signed int.
*/
typedef volatile unsigned long long vuint64;

/* ============================================================================
   =============================== Module: MC_ME ==============================
   ============================================================================
   * @usage: sReco
*/
typedef union MC_ME_CTL_KEY_union_tag
{ /* Control Key Register */
    vuint32 R;
    struct
    {
        vuint32 KEY : 16;                  /* Control key */
        vuint32 _unused_16 : 16;           /* Reserved */
    } B;
} MC_ME_CTL_KEY_tag;

typedef union MC_ME_MODE_CONF_union_tag
{ /* Mode Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 DEST_RST : 1;              /* Destructive reset request */
        vuint32 FUNC_RST : 1;              /* Functional reset request */
        vuint32 _unused_2 : 14;            /* Reserved */
        vuint32 _unused_16 : 16;           /* Reserved */
    } B;
} MC_ME_MODE_CONF_tag;

typedef union MC_ME_MODE_UPD_union_tag
{ /* Mode Update Register */
    vuint32 R;
    struct
    {
        vuint32 MODE_UPD : 1;              /* Mode update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_MODE_UPD_tag;

typedef union MC_ME_PRTN0_PCONF_union_tag
{ /* Partition 0 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 PCE : 1;                   /* Partition clock enable */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 _unused_2 : 1;             /* Reserved */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN0_PCONF_tag;

typedef union MC_ME_PRTN0_PUPD_union_tag
{ /* Partition 0 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 PCUD : 1;                  /* Partition clock update */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 _unused_2 : 1;             /* Reserved */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN0_PUPD_tag;

typedef union MC_ME_PRTN0_STAT_union_tag
{ /* Partition 0 Status Register */
    vuint32 R;
    struct
    {
        vuint32 PCS : 1;                   /* Partition clock status */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 _unused_2 : 1;             /* Reserved */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN0_STAT_tag;

typedef union MC_ME_PRTN0_COFB0_STAT_union_tag
{ /* Partition 0 COFB Set 0 Clock Status Register */
    vuint32 R;
    struct
    {
        vuint32 BLOCK0 : 1;                /* IP block status */
        vuint32 BLOCK1 : 1;                /* IP block status */
        vuint32 BLOCK2 : 1;                /* IP block status */
        vuint32 BLOCK3 : 1;                /* IP block status */
        vuint32 BLOCK4 : 1;                /* IP block status */
        vuint32 BLOCK5 : 1;                /* IP block status */
        vuint32 BLOCK6 : 1;                /* IP block status */
        vuint32 BLOCK7 : 1;                /* IP block status */
        vuint32 BLOCK8 : 1;                /* IP block status */
        vuint32 BLOCK9 : 1;                /* IP block status */
        vuint32 BLOCK10 : 1;               /* IP block status */
        vuint32 BLOCK11 : 1;               /* IP block status */
        vuint32 BLOCK12 : 1;               /* IP block status */
        vuint32 BLOCK13 : 1;               /* IP block status */
        vuint32 BLOCK14 : 1;               /* IP block status */
        vuint32 BLOCK15 : 1;               /* IP block status */
        vuint32 BLOCK16 : 1;               /* IP block status */
        vuint32 BLOCK17 : 1;               /* IP block status */
        vuint32 BLOCK18 : 1;               /* IP block status */
        vuint32 BLOCK19 : 1;               /* IP block status */
        vuint32 BLOCK20 : 1;               /* IP block status */
        vuint32 BLOCK21 : 1;               /* IP block status */
        vuint32 BLOCK22 : 1;               /* IP block status */
        vuint32 BLOCK23 : 1;               /* IP block status */
        vuint32 BLOCK24 : 1;               /* IP block status */
        vuint32 BLOCK25 : 1;               /* IP block status */
        vuint32 BLOCK26 : 1;               /* IP block status */
        vuint32 BLOCK27 : 1;               /* IP block status */
        vuint32 BLOCK28 : 1;               /* IP block status */
        vuint32 BLOCK29 : 1;               /* IP block status */
        vuint32 BLOCK30 : 1;               /* IP block status */
        vuint32 BLOCK31 : 1;               /* IP block status */
    } B;
} MC_ME_PRTN0_COFB0_STAT_tag;

typedef union MC_ME_PRTN0_COFB0_CLKEN_union_tag
{ /* Partition 0 COFB Set 0 Clock Enable Register */
    vuint32 R;
    struct
    {
        vuint32 REQ0 : 1;                  /* Clock enable */
        vuint32 REQ1 : 1;                  /* Clock enable */
        vuint32 REQ2 : 1;                  /* Clock enable */
        vuint32 REQ3 : 1;                  /* Clock enable */
        vuint32 REQ4 : 1;                  /* Clock enable */
        vuint32 REQ5 : 1;                  /* Clock enable */
        vuint32 REQ6 : 1;                  /* Clock enable */
        vuint32 REQ7 : 1;                  /* Clock enable */
        vuint32 REQ8 : 1;                  /* Clock enable */
        vuint32 REQ9 : 1;                  /* Clock enable */
        vuint32 REQ10 : 1;                 /* Clock enable */
        vuint32 REQ11 : 1;                 /* Clock enable */
        vuint32 REQ12 : 1;                 /* Clock enable */
        vuint32 REQ13 : 1;                 /* Clock enable */
        vuint32 REQ14 : 1;                 /* Clock enable */
        vuint32 REQ15 : 1;                 /* Clock enable */
        vuint32 REQ16 : 1;                 /* Clock enable */
        vuint32 REQ17 : 1;                 /* Clock enable */
        vuint32 REQ18 : 1;                 /* Clock enable */
        vuint32 REQ19 : 1;                 /* Clock enable */
        vuint32 REQ20 : 1;                 /* Clock enable */
        vuint32 REQ21 : 1;                 /* Clock enable */
        vuint32 REQ22 : 1;                 /* Clock enable */
        vuint32 REQ23 : 1;                 /* Clock enable */
        vuint32 REQ24 : 1;                 /* Clock enable */
        vuint32 REQ25 : 1;                 /* Clock enable */
        vuint32 REQ26 : 1;                 /* Clock enable */
        vuint32 REQ27 : 1;                 /* Clock enable */
        vuint32 REQ28 : 1;                 /* Clock enable */
        vuint32 REQ29 : 1;                 /* Clock enable */
        vuint32 REQ30 : 1;                 /* Clock enable */
        vuint32 REQ31 : 1;                 /* Clock enable */
    } B;
} MC_ME_PRTN0_COFB0_CLKEN_tag;

typedef union MC_ME_PRTN0_CORE0_PCONF_union_tag
{ /* Partition 0 Core 0 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 0 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE0_PCONF_tag;

typedef union MC_ME_PRTN0_CORE0_PUPD_union_tag
{ /* Partition 0 Core 0 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 0 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE0_PUPD_tag;

typedef union MC_ME_PRTN0_CORE0_STAT_union_tag
{ /* Partition 0 Core 0 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 0 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN0_CORE0_STAT_tag;

typedef union MC_ME_PRTN0_CORE0_ADDR_union_tag
{ /* Partition 0 Core 0 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN0_CORE0_ADDR_tag;

typedef union MC_ME_PRTN0_CORE1_PCONF_union_tag
{ /* Partition 0 Core 1 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 1 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE1_PCONF_tag;

typedef union MC_ME_PRTN0_CORE1_PUPD_union_tag
{ /* Partition 0 Core 1 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 1 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE1_PUPD_tag;

typedef union MC_ME_PRTN0_CORE1_STAT_union_tag
{ /* Partition 0 Core 1 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 1 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN0_CORE1_STAT_tag;

typedef union MC_ME_PRTN0_CORE1_ADDR_union_tag
{ /* Partition 0 Core 1 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN0_CORE1_ADDR_tag;

typedef union MC_ME_PRTN0_CORE2_PCONF_union_tag
{ /* Partition 0 Core 2 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 2 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE2_PCONF_tag;

typedef union MC_ME_PRTN0_CORE2_PUPD_union_tag
{ /* Partition 0 Core 2 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 2 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE2_PUPD_tag;

typedef union MC_ME_PRTN0_CORE2_STAT_union_tag
{ /* Partition 0 Core 2 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 2 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN0_CORE2_STAT_tag;

typedef union MC_ME_PRTN0_CORE2_ADDR_union_tag
{ /* Partition 0 Core 2 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN0_CORE2_ADDR_tag;

typedef union MC_ME_PRTN0_CORE3_PCONF_union_tag
{ /* Partition 0 Core 3 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 3 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE3_PCONF_tag;

typedef union MC_ME_PRTN0_CORE3_PUPD_union_tag
{ /* Partition 0 Core 3 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 3 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN0_CORE3_PUPD_tag;

typedef union MC_ME_PRTN0_CORE3_STAT_union_tag
{ /* Partition 0 Core 3 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 3 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN0_CORE3_STAT_tag;

typedef union MC_ME_PRTN0_CORE3_ADDR_union_tag
{ /* Partition 0 Core 3 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN0_CORE3_ADDR_tag;

typedef union MC_ME_PRTN1_PCONF_union_tag
{ /* Partition 1 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 PCE : 1;                   /* Partition clock enable */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSE : 1;                  /* Output safe stating enable */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN1_PCONF_tag;

typedef union MC_ME_PRTN1_PUPD_union_tag
{ /* Partition 1 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 PCUD : 1;                  /* Partition clock update */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSUD : 1;                 /* Output safe stating update */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN1_PUPD_tag;

typedef union MC_ME_PRTN1_STAT_union_tag
{ /* Partition 1 Status Register */
    vuint32 R;
    struct
    {
        vuint32 PCS : 1;                   /* Partition clock status */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSS : 1;                  /* Output safe stating status */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN1_STAT_tag;

typedef union MC_ME_PRTN1_CORE0_PCONF_union_tag
{ /* Partition 1 Core 0 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 0 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE0_PCONF_tag;

typedef union MC_ME_PRTN1_CORE0_PUPD_union_tag
{ /* Partition 1 Core 0 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 0 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE0_PUPD_tag;

typedef union MC_ME_PRTN1_CORE0_STAT_union_tag
{ /* Partition 1 Core 0 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 0 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN1_CORE0_STAT_tag;

typedef union MC_ME_PRTN1_CORE0_ADDR_union_tag
{ /* Partition 1 Core 0 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN1_CORE0_ADDR_tag;

typedef union MC_ME_PRTN1_CORE1_PCONF_union_tag
{ /* Partition 1 Core 1 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 1 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE1_PCONF_tag;

typedef union MC_ME_PRTN1_CORE1_PUPD_union_tag
{ /* Partition 1 Core 1 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 1 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE1_PUPD_tag;

typedef union MC_ME_PRTN1_CORE1_STAT_union_tag
{ /* Partition 1 Core 1 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 1 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN1_CORE1_STAT_tag;

typedef union MC_ME_PRTN1_CORE1_ADDR_union_tag
{ /* Partition 1 Core 1 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN1_CORE1_ADDR_tag;

typedef union MC_ME_PRTN1_CORE2_PCONF_union_tag
{ /* Partition 1 Core 2 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 2 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE2_PCONF_tag;

typedef union MC_ME_PRTN1_CORE2_PUPD_union_tag
{ /* Partition 1 Core 2 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 2 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE2_PUPD_tag;

typedef union MC_ME_PRTN1_CORE2_STAT_union_tag
{ /* Partition 1 Core 2 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 2 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN1_CORE2_STAT_tag;

typedef union MC_ME_PRTN1_CORE2_ADDR_union_tag
{ /* Partition 1 Core 2 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN1_CORE2_ADDR_tag;

typedef union MC_ME_PRTN1_CORE3_PCONF_union_tag
{ /* Partition 1 Core 3 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 CCE : 1;                   /* Core 3 clock enable */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE3_PCONF_tag;

typedef union MC_ME_PRTN1_CORE3_PUPD_union_tag
{ /* Partition 1 Core 3 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 CCUPD : 1;                 /* Core 3 clock update */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} MC_ME_PRTN1_CORE3_PUPD_tag;

typedef union MC_ME_PRTN1_CORE3_STAT_union_tag
{ /* Partition 1 Core 3 Status Register */
    vuint32 R;
    struct
    {
        vuint32 CCS : 1;                   /* Core 3 clock process status */
        vuint32 _unused_1 : 30;            /* Reserved */
        vuint32 WFI : 1;                   /* Wait for interrupt status */
    } B;
} MC_ME_PRTN1_CORE3_STAT_tag;

typedef union MC_ME_PRTN1_CORE3_ADDR_union_tag
{ /* Partition 1 Core 3 Address Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 2;             /* Reserved */
        vuint32 ADDR : 30;                 /* Address */
    } B;
} MC_ME_PRTN1_CORE3_ADDR_tag;

typedef union MC_ME_PRTN2_PCONF_union_tag
{ /* Partition 2 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 PCE : 1;                   /* Partition clock enable */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSE : 1;                  /* Output safe stating enable */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN2_PCONF_tag;

typedef union MC_ME_PRTN2_PUPD_union_tag
{ /* Partition 2 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 PCUD : 1;                  /* Partition clock update */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSUD : 1;                 /* Output safe stating update */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN2_PUPD_tag;

typedef union MC_ME_PRTN2_STAT_union_tag
{ /* Partition 2 Status Register */
    vuint32 R;
    struct
    {
        vuint32 PCS : 1;                   /* Partition clock status */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSS : 1;                  /* Output safe stating status */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN2_STAT_tag;

typedef union MC_ME_PRTN2_COFB0_STAT_union_tag
{ /* Partition 2 COFB Set 0 Clock Status Register */
    vuint32 R;
    struct
    {
        vuint32 BLOCK0 : 1;                /* IP block status */
        vuint32 BLOCK1 : 1;                /* IP block status */
        vuint32 BLOCK2 : 1;                /* IP block status */
        vuint32 BLOCK3 : 1;                /* IP block status */
        vuint32 BLOCK4 : 1;                /* IP block status */
        vuint32 BLOCK5 : 1;                /* IP block status */
        vuint32 BLOCK6 : 1;                /* IP block status */
        vuint32 BLOCK7 : 1;                /* IP block status */
        vuint32 BLOCK8 : 1;                /* IP block status */
        vuint32 BLOCK9 : 1;                /* IP block status */
        vuint32 BLOCK10 : 1;               /* IP block status */
        vuint32 BLOCK11 : 1;               /* IP block status */
        vuint32 BLOCK12 : 1;               /* IP block status */
        vuint32 BLOCK13 : 1;               /* IP block status */
        vuint32 BLOCK14 : 1;               /* IP block status */
        vuint32 BLOCK15 : 1;               /* IP block status */
        vuint32 BLOCK16 : 1;               /* IP block status */
        vuint32 BLOCK17 : 1;               /* IP block status */
        vuint32 BLOCK18 : 1;               /* IP block status */
        vuint32 BLOCK19 : 1;               /* IP block status */
        vuint32 BLOCK20 : 1;               /* IP block status */
        vuint32 BLOCK21 : 1;               /* IP block status */
        vuint32 BLOCK22 : 1;               /* IP block status */
        vuint32 BLOCK23 : 1;               /* IP block status */
        vuint32 BLOCK24 : 1;               /* IP block status */
        vuint32 BLOCK25 : 1;               /* IP block status */
        vuint32 BLOCK26 : 1;               /* IP block status */
        vuint32 BLOCK27 : 1;               /* IP block status */
        vuint32 BLOCK28 : 1;               /* IP block status */
        vuint32 BLOCK29 : 1;               /* IP block status */
        vuint32 BLOCK30 : 1;               /* IP block status */
        vuint32 BLOCK31 : 1;               /* IP block status */
    } B;
} MC_ME_PRTN2_COFB0_STAT_tag;

typedef union MC_ME_PRTN2_COFB0_CLKEN_union_tag
{ /* Partition 2 COFB Set 0 Clock Enable Register */
    vuint32 R;
    struct
    {
        vuint32 REQ0 : 1;                  /* Clock enable */
        vuint32 REQ1 : 1;                  /* Clock enable */
        vuint32 REQ2 : 1;                  /* Clock enable */
        vuint32 REQ3 : 1;                  /* Clock enable */
        vuint32 REQ4 : 1;                  /* Clock enable */
        vuint32 REQ5 : 1;                  /* Clock enable */
        vuint32 REQ6 : 1;                  /* Clock enable */
        vuint32 REQ7 : 1;                  /* Clock enable */
        vuint32 REQ8 : 1;                  /* Clock enable */
        vuint32 REQ9 : 1;                  /* Clock enable */
        vuint32 REQ10 : 1;                 /* Clock enable */
        vuint32 REQ11 : 1;                 /* Clock enable */
        vuint32 REQ12 : 1;                 /* Clock enable */
        vuint32 REQ13 : 1;                 /* Clock enable */
        vuint32 REQ14 : 1;                 /* Clock enable */
        vuint32 REQ15 : 1;                 /* Clock enable */
        vuint32 REQ16 : 1;                 /* Clock enable */
        vuint32 REQ17 : 1;                 /* Clock enable */
        vuint32 REQ18 : 1;                 /* Clock enable */
        vuint32 REQ19 : 1;                 /* Clock enable */
        vuint32 REQ20 : 1;                 /* Clock enable */
        vuint32 REQ21 : 1;                 /* Clock enable */
        vuint32 REQ22 : 1;                 /* Clock enable */
        vuint32 REQ23 : 1;                 /* Clock enable */
        vuint32 REQ24 : 1;                 /* Clock enable */
        vuint32 REQ25 : 1;                 /* Clock enable */
        vuint32 REQ26 : 1;                 /* Clock enable */
        vuint32 REQ27 : 1;                 /* Clock enable */
        vuint32 REQ28 : 1;                 /* Clock enable */
        vuint32 REQ29 : 1;                 /* Clock enable */
        vuint32 REQ30 : 1;                 /* Clock enable */
        vuint32 REQ31 : 1;                 /* Clock enable */
    } B;
} MC_ME_PRTN2_COFB0_CLKEN_tag;

typedef union MC_ME_PRTN3_PCONF_union_tag
{ /* Partition 3 Process Configuration Register */
    vuint32 R;
    struct
    {
        vuint32 PCE : 1;                   /* Partition clock enable */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSE : 1;                  /* Output safe stating enable */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN3_PCONF_tag;

typedef union MC_ME_PRTN3_PUPD_union_tag
{ /* Partition 3 Process Update Register */
    vuint32 R;
    struct
    {
        vuint32 PCUD : 1;                  /* Partition clock update */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSUD : 1;                 /* Output safe stating update */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN3_PUPD_tag;

typedef union MC_ME_PRTN3_STAT_union_tag
{ /* Partition 3 Status Register */
    vuint32 R;
    struct
    {
        vuint32 PCS : 1;                   /* Partition clock status */
        vuint32 _unused_1 : 1;             /* Reserved */
        vuint32 OSSS : 1;                  /* Output safe stating status */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 _unused_4 : 1;             /* Reserved */
        vuint32 _unused_5 : 1;             /* Reserved */
        vuint32 _unused_6 : 1;             /* Reserved */
        vuint32 _unused_7 : 25;            /* Reserved */
    } B;
} MC_ME_PRTN3_STAT_tag;

typedef union MC_ME_PRTN3_COFB0_STAT_union_tag
{ /* Partition 3 COFB Set 0 Clock Status Register */
    vuint32 R;
    struct
    {
        vuint32 BLOCK0 : 1;                /* IP block status */
        vuint32 BLOCK1 : 1;                /* IP block status */
        vuint32 BLOCK2 : 1;                /* IP block status */
        vuint32 BLOCK3 : 1;                /* IP block status */
        vuint32 BLOCK4 : 1;                /* IP block status */
        vuint32 BLOCK5 : 1;                /* IP block status */
        vuint32 BLOCK6 : 1;                /* IP block status */
        vuint32 BLOCK7 : 1;                /* IP block status */
        vuint32 BLOCK8 : 1;                /* IP block status */
        vuint32 BLOCK9 : 1;                /* IP block status */
        vuint32 BLOCK10 : 1;               /* IP block status */
        vuint32 BLOCK11 : 1;               /* IP block status */
        vuint32 BLOCK12 : 1;               /* IP block status */
        vuint32 BLOCK13 : 1;               /* IP block status */
        vuint32 BLOCK14 : 1;               /* IP block status */
        vuint32 BLOCK15 : 1;               /* IP block status */
        vuint32 BLOCK16 : 1;               /* IP block status */
        vuint32 BLOCK17 : 1;               /* IP block status */
        vuint32 BLOCK18 : 1;               /* IP block status */
        vuint32 BLOCK19 : 1;               /* IP block status */
        vuint32 BLOCK20 : 1;               /* IP block status */
        vuint32 BLOCK21 : 1;               /* IP block status */
        vuint32 BLOCK22 : 1;               /* IP block status */
        vuint32 BLOCK23 : 1;               /* IP block status */
        vuint32 BLOCK24 : 1;               /* IP block status */
        vuint32 BLOCK25 : 1;               /* IP block status */
        vuint32 BLOCK26 : 1;               /* IP block status */
        vuint32 BLOCK27 : 1;               /* IP block status */
        vuint32 BLOCK28 : 1;               /* IP block status */
        vuint32 BLOCK29 : 1;               /* IP block status */
        vuint32 BLOCK30 : 1;               /* IP block status */
        vuint32 BLOCK31 : 1;               /* IP block status */
    } B;
} MC_ME_PRTN3_COFB0_STAT_tag;

typedef union MC_ME_PRTN3_COFB0_CLKEN_union_tag
{ /* Partition 3 COFB Set 0 Clock Enable Register */
    vuint32 R;
    struct
    {
        vuint32 REQ0 : 1;                  /* Clock enable */
        vuint32 REQ1 : 1;                  /* Clock enable */
        vuint32 REQ2 : 1;                  /* Clock enable */
        vuint32 REQ3 : 1;                  /* Clock enable */
        vuint32 REQ4 : 1;                  /* Clock enable */
        vuint32 REQ5 : 1;                  /* Clock enable */
        vuint32 REQ6 : 1;                  /* Clock enable */
        vuint32 REQ7 : 1;                  /* Clock enable */
        vuint32 REQ8 : 1;                  /* Clock enable */
        vuint32 REQ9 : 1;                  /* Clock enable */
        vuint32 REQ10 : 1;                 /* Clock enable */
        vuint32 REQ11 : 1;                 /* Clock enable */
        vuint32 REQ12 : 1;                 /* Clock enable */
        vuint32 REQ13 : 1;                 /* Clock enable */
        vuint32 REQ14 : 1;                 /* Clock enable */
        vuint32 REQ15 : 1;                 /* Clock enable */
        vuint32 REQ16 : 1;                 /* Clock enable */
        vuint32 REQ17 : 1;                 /* Clock enable */
        vuint32 REQ18 : 1;                 /* Clock enable */
        vuint32 REQ19 : 1;                 /* Clock enable */
        vuint32 REQ20 : 1;                 /* Clock enable */
        vuint32 REQ21 : 1;                 /* Clock enable */
        vuint32 REQ22 : 1;                 /* Clock enable */
        vuint32 REQ23 : 1;                 /* Clock enable */
        vuint32 REQ24 : 1;                 /* Clock enable */
        vuint32 REQ25 : 1;                 /* Clock enable */
        vuint32 REQ26 : 1;                 /* Clock enable */
        vuint32 REQ27 : 1;                 /* Clock enable */
        vuint32 REQ28 : 1;                 /* Clock enable */
        vuint32 REQ29 : 1;                 /* Clock enable */
        vuint32 REQ30 : 1;                 /* Clock enable */
        vuint32 REQ31 : 1;                 /* Clock enable */
    } B;
} MC_ME_PRTN3_COFB0_CLKEN_tag;

struct MC_ME_tag
{
    MC_ME_CTL_KEY_tag CTL_KEY;           /* Control Key Register */
    MC_ME_MODE_CONF_tag MODE_CONF;       /* Mode Configuration Register */
    MC_ME_MODE_UPD_tag MODE_UPD;         /* Mode Update Register */
    uint8 MC_ME_reserved0[244];
    MC_ME_PRTN0_PCONF_tag PRTN0_PCONF;   /* Partition 0 Process Configuration Register */
    MC_ME_PRTN0_PUPD_tag PRTN0_PUPD;     /* Partition 0 Process Update Register */
    MC_ME_PRTN0_STAT_tag PRTN0_STAT;     /* Partition 0 Status Register */
    uint8 MC_ME_reserved1[4];
    MC_ME_PRTN0_COFB0_STAT_tag PRTN0_COFB0_STAT; /* Partition 0 COFB Set 0 Clock Status Register */
    uint8 MC_ME_reserved2[28];
    MC_ME_PRTN0_COFB0_CLKEN_tag PRTN0_COFB0_CLKEN; /* Partition 0 COFB Set 0 Clock Enable Register */
    uint8 MC_ME_reserved3[12];
    MC_ME_PRTN0_CORE0_PCONF_tag PRTN0_CORE0_PCONF; /* Partition 0 Core 0 Process Configuration Register */
    MC_ME_PRTN0_CORE0_PUPD_tag PRTN0_CORE0_PUPD; /* Partition 0 Core 0 Process Update Register */
    MC_ME_PRTN0_CORE0_STAT_tag PRTN0_CORE0_STAT; /* Partition 0 Core 0 Status Register */
    MC_ME_PRTN0_CORE0_ADDR_tag PRTN0_CORE0_ADDR; /* Partition 0 Core 0 Address Register */
    uint8 MC_ME_reserved4[16];
    MC_ME_PRTN0_CORE1_PCONF_tag PRTN0_CORE1_PCONF; /* Partition 0 Core 1 Process Configuration Register */
    MC_ME_PRTN0_CORE1_PUPD_tag PRTN0_CORE1_PUPD; /* Partition 0 Core 1 Process Update Register */
    MC_ME_PRTN0_CORE1_STAT_tag PRTN0_CORE1_STAT; /* Partition 0 Core 1 Status Register */
    MC_ME_PRTN0_CORE1_ADDR_tag PRTN0_CORE1_ADDR; /* Partition 0 Core 1 Address Register */
    uint8 MC_ME_reserved5[16];
    MC_ME_PRTN0_CORE2_PCONF_tag PRTN0_CORE2_PCONF; /* Partition 0 Core 2 Process Configuration Register */
    MC_ME_PRTN0_CORE2_PUPD_tag PRTN0_CORE2_PUPD; /* Partition 0 Core 2 Process Update Register */
    MC_ME_PRTN0_CORE2_STAT_tag PRTN0_CORE2_STAT; /* Partition 0 Core 2 Status Register */
    MC_ME_PRTN0_CORE2_ADDR_tag PRTN0_CORE2_ADDR; /* Partition 0 Core 2 Address Register */
    uint8 MC_ME_reserved6[16];
    MC_ME_PRTN0_CORE3_PCONF_tag PRTN0_CORE3_PCONF; /* Partition 0 Core 3 Process Configuration Register */
    MC_ME_PRTN0_CORE3_PUPD_tag PRTN0_CORE3_PUPD; /* Partition 0 Core 3 Process Update Register */
    MC_ME_PRTN0_CORE3_STAT_tag PRTN0_CORE3_STAT; /* Partition 0 Core 3 Status Register */
    MC_ME_PRTN0_CORE3_ADDR_tag PRTN0_CORE3_ADDR; /* Partition 0 Core 3 Address Register */
    uint8 MC_ME_reserved7[336];
    MC_ME_PRTN1_PCONF_tag PRTN1_PCONF;   /* Partition 1 Process Configuration Register */
    MC_ME_PRTN1_PUPD_tag PRTN1_PUPD;     /* Partition 1 Process Update Register */
    MC_ME_PRTN1_STAT_tag PRTN1_STAT;     /* Partition 1 Status Register */
    uint8 MC_ME_reserved8[52];
    MC_ME_PRTN1_CORE0_PCONF_tag PRTN1_CORE0_PCONF; /* Partition 1 Core 0 Process Configuration Register */
    MC_ME_PRTN1_CORE0_PUPD_tag PRTN1_CORE0_PUPD; /* Partition 1 Core 0 Process Update Register */
    MC_ME_PRTN1_CORE0_STAT_tag PRTN1_CORE0_STAT; /* Partition 1 Core 0 Status Register */
    MC_ME_PRTN1_CORE0_ADDR_tag PRTN1_CORE0_ADDR; /* Partition 1 Core 0 Address Register */
    uint8 MC_ME_reserved9[16];
    MC_ME_PRTN1_CORE1_PCONF_tag PRTN1_CORE1_PCONF; /* Partition 1 Core 1 Process Configuration Register */
    MC_ME_PRTN1_CORE1_PUPD_tag PRTN1_CORE1_PUPD; /* Partition 1 Core 1 Process Update Register */
    MC_ME_PRTN1_CORE1_STAT_tag PRTN1_CORE1_STAT; /* Partition 1 Core 1 Status Register */
    MC_ME_PRTN1_CORE1_ADDR_tag PRTN1_CORE1_ADDR; /* Partition 1 Core 1 Address Register */
    uint8 MC_ME_reserved10[16];
    MC_ME_PRTN1_CORE2_PCONF_tag PRTN1_CORE2_PCONF; /* Partition 1 Core 2 Process Configuration Register */
    MC_ME_PRTN1_CORE2_PUPD_tag PRTN1_CORE2_PUPD; /* Partition 1 Core 2 Process Update Register */
    MC_ME_PRTN1_CORE2_STAT_tag PRTN1_CORE2_STAT; /* Partition 1 Core 2 Status Register */
    MC_ME_PRTN1_CORE2_ADDR_tag PRTN1_CORE2_ADDR; /* Partition 1 Core 2 Address Register */
    uint8 MC_ME_reserved11[16];
    MC_ME_PRTN1_CORE3_PCONF_tag PRTN1_CORE3_PCONF; /* Partition 1 Core 3 Process Configuration Register */
    MC_ME_PRTN1_CORE3_PUPD_tag PRTN1_CORE3_PUPD; /* Partition 1 Core 3 Process Update Register */
    MC_ME_PRTN1_CORE3_STAT_tag PRTN1_CORE3_STAT; /* Partition 1 Core 3 Status Register */
    MC_ME_PRTN1_CORE3_ADDR_tag PRTN1_CORE3_ADDR; /* Partition 1 Core 3 Address Register */
    uint8 MC_ME_reserved12[336];
    MC_ME_PRTN2_PCONF_tag PRTN2_PCONF;   /* Partition 2 Process Configuration Register */
    MC_ME_PRTN2_PUPD_tag PRTN2_PUPD;     /* Partition 2 Process Update Register */
    MC_ME_PRTN2_STAT_tag PRTN2_STAT;     /* Partition 2 Status Register */
    uint8 MC_ME_reserved13[4];
    MC_ME_PRTN2_COFB0_STAT_tag PRTN2_COFB0_STAT; /* Partition 2 COFB Set 0 Clock Status Register */
    uint8 MC_ME_reserved14[28];
    MC_ME_PRTN2_COFB0_CLKEN_tag PRTN2_COFB0_CLKEN; /* Partition 2 COFB Set 0 Clock Enable Register */
    uint8 MC_ME_reserved15[460];
    MC_ME_PRTN3_PCONF_tag PRTN3_PCONF;   /* Partition 3 Process Configuration Register */
    MC_ME_PRTN3_PUPD_tag PRTN3_PUPD;     /* Partition 3 Process Update Register */
    MC_ME_PRTN3_STAT_tag PRTN3_STAT;     /* Partition 3 Status Register */
    uint8 MC_ME_reserved16[4];
    MC_ME_PRTN3_COFB0_STAT_tag PRTN3_COFB0_STAT; /* Partition 3 COFB Set 0 Clock Status Register */
    uint8 MC_ME_reserved17[28];
    MC_ME_PRTN3_COFB0_CLKEN_tag PRTN3_COFB0_CLKEN; /* Partition 3 COFB Set 0 Clock Enable Register */
};


/* ============================================================================
   =============================== Module: FCCU ===============================
   ============================================================================
   * @usage: eMcem, sBoot
*/

typedef union FCCU_CTRL_union_tag {    /* Control */
  vuint32 R;
  struct {
    vuint32 OPR:5;                   /* Operation Run */
    vuint32 _unused_5:1;             /* Reserved */
    vuint32 OPS:2;                   /* Operation Status */
    vuint32 _unused_8:1;             /* Reserved */
    vuint32 DEBUG:1;                 /* Debug Mode Enable */
    vuint32 _unused_10:19;           /* Reserved */
    vuint32 _unused_29:2;            /* Reserved */
    vuint32 _unused_31:1;            /* Reserved */
  } B;
} FCCU_CTRL_tag;

typedef union FCCU_CTRLK_union_tag {   /* Control Key */
  vuint32 R;
  struct {
    vuint32 CTRLK:32;                /* Locked-Operation Control Key */
  } B;
} FCCU_CTRLK_tag;

typedef union FCCU_CFG_union_tag {     /* Configuration */
  vuint32 R;
  struct {
    vuint32 _unused_0:6;             /* Reserved */
    vuint32 FOM:3;                   /* Fault-Output (EOUT) Mode */
    vuint32 PS:1;                    /* Fault-Output (EOUT) Polarity Selection */
    vuint32 SM:1;                    /* Fault-Output (EOUT) Switching Mode */
    vuint32 CM:1;                    /* Fault-Output (EOUT) Configuration-Indication Mode */
    vuint32 _unused_12:1;            /* Reserved */
    vuint32 _unused_13:2;            /* Reserved */
    vuint32 _unused_15:1;            /* Reserved */
    vuint32 _unused_16:4;            /* Reserved */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 FCCU_SET_CLEAR:2;        /* Fault-Output (EOUT) Control */
    vuint32 FCCU_SET_AFTER_RESET:1;  /* Fault-Output (EOUT) Activate */
    vuint32 _unused_25:7;            /* Reserved */
  } B;
} FCCU_CFG_tag;

typedef union FCCU_NCF_CFG_union_tag { /* Non-critical Fault Configuration */
  vuint32 R;
  struct {
    vuint32 NCFC0:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC1:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC2:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC3:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC4:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC5:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC6:1;                 /* Non-critical Fault Configuration n */
    vuint32 NCFC7:1;                 /* Non-critical Fault Configuration n */
    vuint32 _unused_8:24;
  } B;
} FCCU_NCF_CFG_tag;

typedef union FCCU_NCFS_CFG_union_tag { /* Non-critical Fault-State Configuration */
  vuint32 R;
  struct {
    vuint32 NCFSC0:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC1:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC2:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC3:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC4:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC5:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC6:2;                /* Non-critical Fault-State Configuration n */
    vuint32 NCFSC7:2;                /* Non-critical Fault-State Configuration n */
    vuint32 _unused_16:16;
  } B;
} FCCU_NCFS_CFG_tag;

typedef union FCCU_NCF_S_union_tag {   /* Non-critical Fault Status */
  vuint32 R;
  struct {
    vuint32 NCFS0:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS1:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS2:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS3:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS4:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS5:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS6:1;                 /* Non-critical Fault Status n */
    vuint32 NCFS7:1;                 /* Non-critical Fault Status n */
    vuint32 _unused_8:24;
  } B;
} FCCU_NCF_S_tag;

typedef union FCCU_NCFK_union_tag {    /* Non-critical Fault Key */
  vuint32 R;
  struct {
    vuint32 NCFK:32;                 /* Non-critical Fault Key */
  } B;
} FCCU_NCFK_tag;

typedef union FCCU_NCF_E_union_tag {   /* Non-critical Fault Enable */
  vuint32 R;
  struct {
    vuint32 NCFE0:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE1:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE2:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE3:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE4:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE5:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE6:1;                 /* Non-critical Fault Enable n */
    vuint32 NCFE7:1;                 /* Non-critical Fault Enable n */
    vuint32 _unused_8:24;
  } B;
} FCCU_NCF_E_tag;

typedef union FCCU_NCF_TOE_union_tag { /* Non-critical-Fault Alarm-State Timeout Enable */
  vuint32 R;
  struct {
    vuint32 NCFTOE0:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE1:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE2:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE3:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE4:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE5:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE6:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 NCFTOE7:1;               /* Non-critical-Fault Alarm-State Timeout Enable n */
    vuint32 _unused_8:24;
  } B;
} FCCU_NCF_TOE_tag;

typedef union FCCU_NCF_TO_union_tag {  /* Non-critical-Fault Alarm-State Timeout Interval */
  vuint32 R;
  struct {
    vuint32 TO:32;                   /* Non-critical-Fault Alarm-State Timeout Interval */
  } B;
} FCCU_NCF_TO_tag;

typedef union FCCU_CFG_TO_union_tag {  /* Configuration-State Timeout Interval */
  vuint32 R;
  struct {
    vuint32 TO:3;                    /* Configuration-State Timeout Interval */
    vuint32 _unused_3:29;            /* Reserved */
  } B;
} FCCU_CFG_TO_tag;

typedef union FCCU_EINOUT_union_tag {  /* IO Control */
  vuint32 R;
  struct {
    vuint32 EOUT0:1;                 /* EOUT0 */
    vuint32 EOUT1:1;                 /* EOUT1 */
    vuint32 _unused_2:2;             /* Reserved */
    vuint32 EIN0:1;                  /* Error Input 0 */
    vuint32 EIN1:1;                  /* Error Input 1 */
    vuint32 _unused_6:26;            /* Reserved */
  } B;
} FCCU_EINOUT_tag;

typedef union FCCU_STAT_union_tag {    /* Status */
  vuint32 R;
  struct {
    vuint32 STATUS:3;                /* FCCU State */
    vuint32 ESTAT:1;                 /* FCCU Faulty Condition */
    vuint32 PHYSICERRORPIN:2;        /* EOUT Signal States */
    vuint32 _unused_6:26;            /* Reserved */
  } B;
} FCCU_STAT_tag;

typedef union FCCU_N2AF_STATUS_union_tag { /* Normal-to-Alarm Freeze Status */
  vuint32 R;
  struct {
    vuint32 NAFS:8;                  /* Normal-to-Alarm Freeze Status */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} FCCU_N2AF_STATUS_tag;

typedef union FCCU_A2FF_STATUS_union_tag { /* Alarm-to-Fault Freeze Status */
  vuint32 R;
  struct {
    vuint32 AFFS:8;                  /* Alarm-to-Fault Freeze Status */
    vuint32 AF_SRC:2;                /* Alarm-to-Fault Source */
    vuint32 _unused_10:22;
  } B;
} FCCU_A2FF_STATUS_tag;

typedef union FCCU_N2FF_STATUS_union_tag { /* Normal-to-Fault Freeze Status */
  vuint32 R;
  struct {
    vuint32 NFFS:8;                  /* Normal-to-Fault Freeze Status */
    vuint32 NF_SRC:2;                /* Normal-to-Fault Source */
    vuint32 _unused_10:22;           /* Reserved */
  } B;
} FCCU_N2FF_STATUS_tag;

typedef union FCCU_F2AF_STATUS_union_tag { /* Fault-to-Alarm Freeze Status */
  vuint32 R;
  struct {
    vuint32 FAFS:9;                  /* Fault-to-Alarm Freeze Status */
    vuint32 _unused_9:23;            /* Reserved */
  } B;
} FCCU_F2AF_STATUS_tag;

typedef union FCCU_NCFF_union_tag {    /* Non-critical Fault Fake */
  vuint32 R;
  struct {
    vuint32 FNCFC:7;                 /* FNCFC */
    vuint32 _unused_7:25;            /* Reserved */
  } B;
} FCCU_NCFF_tag;

typedef union FCCU_IRQ_STAT_union_tag { /* IRQ Status */
  vuint32 R;
  struct {
    vuint32 CFG_TO_STAT:1;           /* Configuration-State Timeout Status */
    vuint32 ALRM_STAT:1;             /* Alarm Interrupt Status */
    vuint32 NMI_STAT:1;              /* NMI Interrupt Status */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 _unused_4:1;             /* Reserved */
    vuint32 _unused_5:27;            /* Reserved */
  } B;
} FCCU_IRQ_STAT_tag;

typedef union FCCU_IRQ_EN_union_tag {  /* IRQ Enable */
  vuint32 R;
  struct {
    vuint32 CFG_TO_IEN:1;            /* Configuration-State Timeout Interrupt Enable */
    vuint32 _unused_1:2;             /* Reserved */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 _unused_4:28;            /* Reserved */
  } B;
} FCCU_IRQ_EN_tag;

typedef union FCCU_TRANS_LOCK_union_tag { /* Transient Configuration Lock */
  vuint32 R;
  struct {
    vuint32 TRANSKEY:9;              /* Transient Configuration Lock */
    vuint32 _unused_9:23;            /* Reserved */
  } B;
} FCCU_TRANS_LOCK_tag;

typedef union FCCU_PERMNT_LOCK_union_tag { /* Permanent Configuration Lock */
  vuint32 R;
  struct {
    vuint32 PERMNTKEY:9;             /* Permanent Configuration Lock */
    vuint32 _unused_9:23;            /* Reserved */
  } B;
} FCCU_PERMNT_LOCK_tag;

typedef union FCCU_DELTA_T_union_tag { /* Delta T */
  vuint32 R;
  struct {
    vuint32 DELTA_T:14;              /* Minimum Fault-Output (EOUT) Timer Interval */
    vuint32 _unused_14:2;            /* Reserved */
    vuint32 _unused_16:14;           /* Reserved */
    vuint32 _unused_30:2;            /* Reserved */
  } B;
} FCCU_DELTA_T_tag;

typedef union FCCU_IRQ_ALARM_EN_union_tag { /* Non-critical Alarm-State Interrupt-Request Enable */
  vuint32 R;
  struct {
    vuint32 IRQEN0:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN1:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN2:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN3:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN4:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN5:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN6:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 IRQEN7:1;                /* Non-critical Alarm-State Interrupt-Request Enable n */
    vuint32 _unused_8:24;
  } B;
} FCCU_IRQ_ALARM_EN_tag;

typedef union FCCU_NMI_EN_union_tag {  /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable */
  vuint32 R;
  struct {
    vuint32 NMIEN0:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN1:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN2:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN3:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN4:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN5:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN6:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 NMIEN7:1;                /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable n */
    vuint32 _unused_8:24;
  } B;
} FCCU_NMI_EN_tag;

typedef union FCCU_EOUT_SIG_EN_union_tag { /* Non-critical Fault-State EOUT Signaling Enable */
  vuint32 R;
  struct {
    vuint32 EOUTEN0:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN1:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN2:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN3:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN4:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN5:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN6:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 EOUTEN7:1;               /* Non-critical Fault-State EOUT Signaling Enable n */
    vuint32 _unused_8:24;
  } B;
} FCCU_EOUT_SIG_EN_tag;

typedef union FCCU_TMR_ALARM_union_tag { /* Alarm-State Timer */
  vuint32 R;
  struct {
    vuint32 COUNT:32;                /* Alarm-State Timer Count */
  } B;
} FCCU_TMR_ALARM_tag;

typedef union FCCU_TMR_CFG_union_tag { /* Configuration-State Timer */
  vuint32 R;
  struct {
    vuint32 COUNT:32;                /* Configuration-State Timer Count */
  } B;
} FCCU_TMR_CFG_tag;

typedef union FCCU_TMR_ETMR_union_tag { /* Fault-Output Timer */
  vuint32 R;
  struct {
    vuint32 COUNT:32;                /* Fault-Output Timer Count */
  } B;
} FCCU_TMR_ETMR_tag;

struct FCCU_tag {
  FCCU_CTRL_tag CTRL;                  /* Control */
  FCCU_CTRLK_tag CTRLK;                /* Control Key */
  FCCU_CFG_tag CFG;                    /* Configuration */
  uint8 FCCU_reserved0[16];
  FCCU_NCF_CFG_tag NCF_CFG[1];         /* Non-critical Fault Configuration */
  uint8 FCCU_reserved1[44];
  FCCU_NCFS_CFG_tag NCFS_CFG[1];       /* Non-critical Fault-State Configuration */
  uint8 FCCU_reserved2[48];
  FCCU_NCF_S_tag NCF_S[1];             /* Non-critical Fault Status */
  uint8 FCCU_reserved3[12];
  FCCU_NCFK_tag NCFK;                  /* Non-critical Fault Key */
  FCCU_NCF_E_tag NCF_E[1];             /* Non-critical Fault Enable */
  uint8 FCCU_reserved4[12];
  FCCU_NCF_TOE_tag NCF_TOE[1];         /* Non-critical-Fault Alarm-State Timeout Enable */
  uint8 FCCU_reserved5[12];
  FCCU_NCF_TO_tag NCF_TO;              /* Non-critical-Fault Alarm-State Timeout Interval */
  FCCU_CFG_TO_tag CFG_TO;              /* Configuration-State Timeout Interval */
  FCCU_EINOUT_tag EINOUT;              /* IO Control */
  FCCU_STAT_tag STAT;                  /* Status */
  FCCU_N2AF_STATUS_tag N2AF_STATUS;    /* Normal-to-Alarm Freeze Status */
  FCCU_A2FF_STATUS_tag A2FF_STATUS;    /* Alarm-to-Fault Freeze Status */
  FCCU_N2FF_STATUS_tag N2FF_STATUS;    /* Normal-to-Fault Freeze Status */
  FCCU_F2AF_STATUS_tag F2AF_STATUS;    /* Fault-to-Alarm Freeze Status */
  uint8 FCCU_reserved6[8];
  FCCU_NCFF_tag NCFF;                  /* Non-critical Fault Fake */
  FCCU_IRQ_STAT_tag IRQ_STAT;          /* IRQ Status */
  FCCU_IRQ_EN_tag IRQ_EN;              /* IRQ Enable */
  uint8 FCCU_reserved7[8];
  FCCU_TRANS_LOCK_tag TRANS_LOCK;      /* Transient Configuration Lock */
  FCCU_PERMNT_LOCK_tag PERMNT_LOCK;    /* Permanent Configuration Lock */
  FCCU_DELTA_T_tag DELTA_T;            /* Delta T */
  FCCU_IRQ_ALARM_EN_tag IRQ_ALARM_EN[1]; /* Non-critical Alarm-State Interrupt-Request Enable */
  uint8 FCCU_reserved8[12];
  FCCU_NMI_EN_tag NMI_EN[1];           /* Non-critical Fault-State Non-maskable-Interrupt-Request Enable */
  uint8 FCCU_reserved9[12];
  FCCU_EOUT_SIG_EN_tag EOUT_SIG_EN[1]; /* Non-critical Fault-State EOUT Signaling Enable */
  uint8 FCCU_reserved10[12];
  FCCU_TMR_ALARM_tag TMR_ALARM;        /* Alarm-State Timer */
  uint8 FCCU_reserved11[4];
  FCCU_TMR_CFG_tag TMR_CFG;            /* Configuration-State Timer */
  FCCU_TMR_ETMR_tag TMR_ETMR;          /* Fault-Output Timer */
};


/* ============================================================================
   =============================== Module: EIM ================================
   ============================================================================
   * @usage: eMcem
*/

struct EIM_tag {
    union {                                      /* Error Injection Module Configuration Register */
        vuint32 R;
        struct {
            vuint32 GEIEN:1;                   /* Global Error Injection Enable */
            vuint32 :31;
        } B;
    } EIMCR;

    union {                                      /* Error Injection Channel Enable register */
        vuint32 R;
        struct {
            vuint32 EICH31EN:1;                /* Error Injection Channel 31 Enable */
            vuint32 EICH30EN:1;                /* Error Injection Channel 30 Enable */
            vuint32 EICH29EN:1;                /* Error Injection Channel 29 Enable */
            vuint32 EICH28EN:1;                /* Error Injection Channel 28 Enable */
            vuint32 EICH27EN:1;                /* Error Injection Channel 27 Enable */
            vuint32 EICH26EN:1;                /* Error Injection Channel 26 Enable */
            vuint32 EICH25EN:1;                /* Error Injection Channel 25 Enable */
            vuint32 EICH24EN:1;                /* Error Injection Channel 24 Enable */
            vuint32 EICH23EN:1;                /* Error Injection Channel 23 Enable */
            vuint32 EICH22EN:1;                /* Error Injection Channel 22 Enable */
            vuint32 EICH21EN:1;                /* Error Injection Channel 21 Enable */
            vuint32 EICH20EN:1;                /* Error Injection Channel 20 Enable */
            vuint32 EICH19EN:1;                /* Error Injection Channel 19 Enable */
            vuint32 EICH18EN:1;                /* Error Injection Channel 18 Enable */
            vuint32 EICH17EN:1;                /* Error Injection Channel 17 Enable */
            vuint32 EICH16EN:1;                /* Error Injection Channel 16 Enable */
            vuint32 EICH15EN:1;                /* Error Injection Channel 15 Enable */
            vuint32 EICH14EN:1;                /* Error Injection Channel 14 Enable */
            vuint32 EICH13EN:1;                /* Error Injection Channel 13 Enable */
            vuint32 EICH12EN:1;                /* Error Injection Channel 12 Enable */
            vuint32 EICH11EN:1;                /* Error Injection Channel 11 Enable */
            vuint32 EICH10EN:1;                /* Error Injection Channel 10 Enable */
            vuint32 EICH9EN:1;                 /* Error Injection Channel 9 Enable */
            vuint32 EICH8EN:1;                 /* Error Injection Channel 8 Enable */
            vuint32 EICH7EN:1;                 /* Error Injection Channel 7 Enable */
            vuint32 EICH6EN:1;                 /* Error Injection Channel 6 Enable */
            vuint32 EICH5EN:1;                 /* Error Injection Channel 5 Enable */
            vuint32 EICH4EN:1;                 /* Error Injection Channel 4 Enable */
            vuint32 EICH3EN:1;                 /* Error Injection Channel 3 Enable */
            vuint32 EICH2EN:1;                 /* Error Injection Channel 2 Enable */
            vuint32 EICH1EN:1;                 /* Error Injection Channel 1 Enable */
            vuint32 EICH0EN:1;                 /* Error Injection Channel 0 Enable */
        } B;
    } EICHEN;

    vuint8 EIM_reserved0[248];
    struct {
        vuint32 WORD[EIM_EICHD_WORDS_PER_CHANNEL];    /* Error Injection Words */
        vuint8  EICHD_reserved0[28];
    } EICHD[EIM_CHANNELS_COUNT];
};


/* ============================================================================
   =============================== Module: DCM_GPR ============================
   ============================================================================
   * @usage: eMcem
*/

typedef union DCM_GPR_DCMROD1_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 PCU_ISO_STATUS:1; /* Input isolation status bit */
    vuint32 _unused_1:1;      /* Reserved */
    vuint32 _unused_2:1;      /* Reserved */
    vuint32 _unused_3:29;     /* Reserved */
  } B;
} DCM_GPR_DCMROD1_tag;

typedef union DCM_GPR_DCMROD3_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_LOCKUP:1;          /* CM7_0 Core Lockup Status. */
    vuint32 CM7_1_LOCKUP:1;          /* CM7_1 Core Lockup Status. */
    vuint32 HSE_LOCKUP:1;            /* HSE Core Lockup Status. */
    vuint32 CM7_RCCU1_ALARM:1;       /* Cortex-M7 Core Lockstep Error Status. */
    vuint32 CM7_RCCU2_ALARM:1;       /* Cortex-M7 Core Redundant Lockstep Error Status. */
    vuint32 TCM_GSKT_ALARM:1;        /* TCM IAHB Gasket Monitor Alarm Status. */
    vuint32 DMA_SYS_GSKT_ALARM:1;    /* eDMA System Gasket Alarm Status. */
    vuint32 DMA_PERIPH_GSKT_ALARM:1; /* eDMA Peripheral Gasket Alarm Status. */
    vuint32 SYS_AXBS_ALARM:1;        /* System AXBS Safety Alarm Status. */
    vuint32 DMA_AXBS_ALARM:1;        /* eDMA AXBS_Lite Safety Alarm Status. */
    vuint32 SDHC_GSKT_ALARM:1;       /* Reserved */
    vuint32 HSE_GSKT_ALARM:1;        /* HSE IAHB Gasket Alarm Status. */
    vuint32 QSPI_GSKT_ALARM:1;       /* QuadSPI IAHB Gasket Alarm Status. */
    vuint32 AIPS1_GSKT_ALARM:1;      /* AIPS1 IAHB Gasket Alarm Status. */
    vuint32 AIPS2_GSKT_ALARM:1;      /* AIPS2 IAHB Gasket Alarm Status. */
    vuint32 ADDR_EDC_ERR:1;          /* Address EDC Error Status. */
    vuint32 DATA_EDC_ERR:1;          /* Data EDC Error Status. */
    vuint32 TCM_AXBS_ALARM:1;        /* TCM AHB Splitter Safety Alarm Status. */
    vuint32 EMAC_GSKT_ALARM:1;       /* EMAC IAHB Gasket Alarm Status. */
    vuint32 PERIPH_AXBS_ALARM:1;     /* Peripheral AXBS_Lite Safety Alarm Status. */
    vuint32 PF3_CODE_ECC_ERR:1;      /* Flash Memory 3 Code ECC Uncorrectable Error Status. */
    vuint32 PF3_DATA_ECC_ERR:1;      /* Program Flash Memory 3 Data ECC Uncorrectable Error Status. */
    vuint32 LC_ERR:1;                /* Error Status In Life Cycle Scanning */
    vuint32 PRAM2_ECC_ERR:1;         /* Multi-Bit ECC Error Status From PRAM2 */
    vuint32 PRAM1_ECC_ERR:1;         /* Multi-Bit ECC Error Status From PRAM1 */
    vuint32 PRAM0_ECC_ERR:1;         /* Multi-Bit ECC Error Status From PRAM0 */
    vuint32 CM7_0_DCDATA_ECC_ERR:1;  /* Cortex-M7_0 D-cache Data Memory ECC Error Status. */
    vuint32 CM7_1_DCDATA_ECC_ERR:1;  /* Cortex-M7_1 D-cache Data Memory ECC Error Status. */
    vuint32 CM7_0_DCTAG_ECC_ERR:1;   /* Cortex-M7_0 D-cache Tag ECC Error Status. */
    vuint32 CM7_1_DCTAG_ECC_ERR:1;   /* Cortex-M7_1 D-cache Tag ECC Error Status. */
    vuint32 CM7_0_ICDATA_ECC_ERR:1;  /* Cortex-M7_0 I-cache Data ECC Error Status. */
    vuint32 CM7_1_ICDATA_ECC_ERR:1;  /* Cortex-M7_1 I-cache Multi-Bit ECC Error Status. */
  } B;
} DCM_GPR_DCMROD3_tag;

typedef union DCM_GPR_DCMROD4_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_ICTAG_ECC_ERR:1;   /* Cortex-M7_0 I-cache Tag ECC Error Status. */
    vuint32 CM7_1_ICTAG_ECC_ERR:1;   /* Cortex-M7_1 I-cache Tag ECC Error Status. */
    vuint32 CM7_0_ITCM_ECC_ERR:1;    /* Cortex-M7_0 ITCM ECC Error Status. */
    vuint32 CM7_0_DTCM0_ECC_ERR:1;   /* Cortex-M7_0 DTCM 0 ECC Error Status. */
    vuint32 CM7_0_DTCM1_ECC_ERR:1;   /* Cortex-M7_0 DTCM 1 ECC Error Status. */
    vuint32 CM7_1_ITCM_ECC_ERR:1;    /* Cortex-M7_1 ITCM ECC Error Status. */
    vuint32 CM7_1_DTCM0_ECC_ERR:1;   /* Cortex-M7_1 DTCM 0 ECC Error Status. */
    vuint32 CM7_1_DTCM1_ECC_ERR:1;   /* Cortex-M7_1 DTCM 1 ECC Error Status. */
    vuint32 DMA_TCD_RAM_ECC_ERR:1;   /* eDMA TCD RAM ECC Error Status. */
    vuint32 PRAM0_FCCU_ALARM:1;      /* PRAM0 FCCU Alarm Status. */
    vuint32 PRAM1_FCCU_ALARM:1;      /* PRAM1 FCCU Alarm Status. */
    vuint32 HSE_RAM_ECC_ERR:1;       /* HSE_B RAM Uncorrectable ECC Status. */
    vuint32 PF0_CODE_ECC_ERR:1;      /* Program Flash 0 Code ECC Uncorrectable Error */
    vuint32 PF0_DATA_ECC_ERR:1;      /* Program Flash 0 Data ECC Uncorrectable Error */
    vuint32 PF1_CODE_ECC_ERR:1;      /* Program Flash 1 Code ECC Uncorrectable Error */
    vuint32 PF1_DATA_ECC_ERR:1;      /* Program Flash 1 Data ECC Uncorrectable Error */
    vuint32 PF2_CODE_ECC_ERR:1;      /* Program Flash 2 Code ECC Uncorrectable Error */
    vuint32 PF2_DATA_ECC_ERR:1;      /* Program Flash 2 Data ECC Uncorrectable Error */
    vuint32 FLASH_EDC_ERR:1;         /* Flash Memory EDC Error Status. */
    vuint32 FLASH_ADDR_ENC_ERR:1;    /* Flash Memory Address Encode Error Status. */
    vuint32 FLASH_REF_ERR:1;         /* Flash Memory Reference Error Status. */
    vuint32 FLASH_RST_ERR:1;         /* Flash Reset Error Status */
    vuint32 FLASH_SCAN_ERR:1;        /* Flash Memory Scan Error Status. */
    vuint32 PRAM2_FCCU_ALARM:1;      /* PRAM2 FCCU Alarm Status. */
    vuint32 _unused_24:1;            /* Reserved */
    vuint32 FLASH_ECC_ERR:1;         /* ECC Error Status From Flash Controller. */
    vuint32 VDD1P1_GNG_ERR:1;        /* Go/No-go Indicator For VDD1PD1. */
    vuint32 VDD2P5_GNG_ERR:1;        /* Go/No-go Indicator For VDD_HV_FLA. */
    vuint32 SDHC_RDATA_EDC_ERR:1;    /* Reserved */
    vuint32 TEST_ACTIVATION_0_ERR:1; /* Accidental Partial Test Activation 0 Error Status. */
    vuint32 TEST_ACTIVATION_1_ERR:1; /* Accidental Partial Test Activation 1 Error Status. */
    vuint32 CM7_2_LOCKUP:1;          /* CM7_2 Core Lockup Status. */
  } B;
} DCM_GPR_DCMROD4_tag;

typedef union DCM_GPR_DCMROD5_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;                /* Reserved */
    vuint32 INTM_0_ERR:1;               /* INTM_3 Error Status. */
    vuint32 INTM_1_ERR:1;               /* INTM_3 Error Status. */
    vuint32 INTM_2_ERR:1;               /* INTM_3 Error Status. */
    vuint32 INTM_3_ERR:1;               /* INTM_3 Error Status. */
    vuint32 SW_NCF_0:1;                 /* Software NCF0 Status. */
    vuint32 SW_NCF_1:1;                 /* Software NCF1 Status. */
    vuint32 SW_NCF_2:1;                 /* Software NCF2 Status. */
    vuint32 SW_NCF_3:1;                 /* Software NCF3 Status. */
    vuint32 STCU_NCF:1;                 /* STCU2 NCF Result Error Status. */
    vuint32 MBIST_ACTIVATION_ERR:1;     /* MBIST Activation Error Status */
    vuint32 STCU_BIST_USER_CF:1;        /* STCU2 BIST User Critical Fault (CF) Status. */
    vuint32 MCT_BUS_ERR:1;              /* MCT Bus Error Status. */
    vuint32 DEBUG_ACTIVATION_ERR:1;     /* Debug Activation Error Status. */
    vuint32 TCM_RDATA_EDC_ERR:1;        /* Reserved */
    vuint32 EMAC_RDATA_EDC_ERR:1;       /* EMAC Read Data EDC Error Status. */
    vuint32 _unused_16:1;               /* Reserved */
    vuint32 DMA_RDATA_EDC_ERR:1;        /* eDMA Read Data EDC Error Status. */
    vuint32 CM7_1_AHBP_RDATA_EDC_ERR:1; /* Cortex-M7_1 AHBP Read Data EDC Error Status. */
    vuint32 CM7_1_AHBM_RDATA_EDC_ERR:1; /* Cortex-M7_1 AHBM Read Data EDC Error Status. */
    vuint32 CM7_0_AHBP_RDATA_EDC_ERR:1; /* Cortex-M7_0 AHBP Read Data EDC Error Status. */
    vuint32 CM7_0_AHBM_RDATA_EDC_ERR:1; /* Cortex-M7_0 AHBM Read Data EDC Error Status. */
    vuint32 HSE_RDATA_EDC_ERR:1;        /* HSE_B Read Data EDC Error Status. */
    vuint32 CM7_2_AHBP_RDATA_EDC_ERR:1; /* Cortex-M7_2 AHBP Read Data EDC Error Status. */
    vuint32 CM7_2_AHBM_RDATA_EDC_ERR:1; /* Cortex-M7_2 AHBM Read Data EDC Error Status. */
    vuint32 CM7_2_DCDATA_ECC_ERR:1;     /* Cortex-M7_2 D-cache Data ECC Error Status. */
    vuint32 CM7_2_DCTAG_ECC_ERR:1;      /* Cortex-M7_2 D-cache Tag ECC Error Status. */
    vuint32 CM7_2_ICDATA_ECC_ERR:1;     /* Cortex-M7_2 I-cache Data ECC Error Status. */
    vuint32 CM7_2_ICTAG_ECC_ERR:1;      /* Cortex-M7_2 I-cache Tag ECC Error Status. */
    vuint32 CM7_2_ITCM_ECC_ERR:1;       /* Cortex-M7_2 ITCM ECC Error Status. */
    vuint32 CM7_2_DTCM0_ECC_ERR:1;      /* Cortex-M7_2 DTCM 0 ECC Error Status. */
    vuint32 CM7_2_DTCM1_ECC_ERR:1;      /* Cortex-M7_2 DTCM 1 ECC Error Status. */
  } B;
} DCM_GPR_DCMROD5_tag;

typedef union DCM_GPR_DCMROD6_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;           /* Reserved */
    vuint32 _unused_1:1;           /* Reserved */
    vuint32 _unused_2:1;           /* Reserved */
    vuint32 QSPI_FLASHA_ECC_ERR:1; /* Uncorrectable ECC error status from flashA interface of QuadSPI. */
    vuint32 _unused_4:1;           /* Reserved */
    vuint32 _unused_5:1;           /* Reserved */
    vuint32 _unused_6:1;           /* Reserved */
    vuint32 _unused_7:1;           /* Reserved */
    vuint32 _unused_8:1;           /* Reserved */
    vuint32 _unused_9:1;           /* Reserved */
    vuint32 _unused_10:1;          /* Reserved */
    vuint32 _unused_11:1;          /* Reserved */
    vuint32 _unused_12:1;          /* Reserved */
    vuint32 _unused_13:1;          /* Reserved */
    vuint32 _unused_14:1;          /* Reserved */
    vuint32 _unused_15:1;          /* Reserved */
    vuint32 _unused_16:1;          /* Reserved */
    vuint32 _unused_17:1;          /* Reserved */
    vuint32 _unused_18:1;          /* Reserved */
    vuint32 _unused_19:1;          /* Reserved */
    vuint32 _unused_20:1;          /* Reserved */
    vuint32 _unused_21:1;          /* Reserved */
    vuint32 _unused_22:1;          /* Reserved */
    vuint32 _unused_23:1;          /* Reserved */
    vuint32 _unused_24:1;          /* Reserved */
    vuint32 _unused_25:1;          /* Reserved */
    vuint32 AIPS0_GSKT_ALARM:1;    /* AIPS0 IAHB Gasket Alarm Status. */
    vuint32 _unused_27:1;          /* Reserved */
    vuint32 _unused_28:1;          /* Reserved */
    vuint32 _unused_29:1;          /* Reserved */
    vuint32 TCM_PRAM_AXBS_ALARM:1; /* Status of TCM_PRAM AXBS_Lite safety alarm. */
    vuint32 _unused_31:1;          /* Reserved */
  } B;
} DCM_GPR_DCMROD6_tag;

typedef union DCM_GPR_DCMROD7_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_AHBM_ALARM:1; /* Cortex-M7_0 AHBM Alarm Status */
    vuint32 CM7_1_AHBM_ALARM:1; /* Cortex-M7_1 AHBM Alarm Status */
    vuint32 CM7_2_AHBM_ALARM:1; /* Cortex-M7_2 AHBM Alarm Status */
    vuint32 CM7_0_AHBP_ALARM:1; /* Cortex-M7_0 AHBP Alarm Status */
    vuint32 CM7_1_AHBP_ALARM:1; /* Cortex-M7_1 AHBP Alarm Status */
    vuint32 CM7_2_AHBP_ALARM:1; /* Cortex-M7_2 AHBP Alarm Status */
    vuint32 _unused_6:1;        /* Reserved */
    vuint32 _unused_7:1;        /* Reserved */
    vuint32 _unused_8:1;        /* Reserved */
    vuint32 _unused_9:1;        /* Reserved */
    vuint32 _unused_10:1;       /* Reserved */
    vuint32 VDD1P1_GNG2_ERR:1;  /* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL. */
    vuint32 VDD2P5_GNG2_ERR:1;  /* Go/Nogo indicator status for VDD_HV_FLA (triple bond) going to FXOSC and PLL. */
    vuint32 _unused_13:1;       /* Reserved */
    vuint32 _unused_14:1;       /* Reserved */
    vuint32 _unused_15:1;       /* Reserved */
    vuint32 _unused_16:1;       /* Reserved */
    vuint32 _unused_17:1;       /* Reserved */
    vuint32 _unused_18:1;       /* Reserved */
    vuint32 _unused_19:1;       /* Reserved */
    vuint32 _unused_20:1;       /* Reserved */
    vuint32 _unused_21:1;       /* Reserved */
    vuint32 _unused_22:1;       /* Reserved */
    vuint32 _unused_23:1;       /* Reserved */
    vuint32 _unused_24:1;       /* Reserved */
    vuint32 _unused_25:1;       /* Reserved */
    vuint32 _unused_26:1;       /* Reserved */
    vuint32 _unused_27:1;       /* Reserved */
    vuint32 CM7_0_AHBS_ALARM:1; /* CM7_0 AHBS interface IAHB Gasket monitor alarm status. */
    vuint32 CM7_1_AHBS_ALARM:1; /* CM7_1 AHBS interface IAHB Gasket monitor alarm status. */
    vuint32 CM7_2_AHBS_ALARM:1; /* CM7_2 AHBS interface IAHB Gasket monitor alarm status. */
    vuint32 _unused_31:1;       /* Reserved */
  } B;
} DCM_GPR_DCMROD7_tag;

typedef union DCM_GPR_DCMROD8_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 PRAM0_GSKT_ALARM:1;          /* Reserved */
    vuint32 PRAM1_GSKT_ALARM:1;          /* Reserved */
    vuint32 PRAM2_TCM_ALARM:1;           /* Reserved */
    vuint32 PRAM2_GSKT_ALARM:1;          /* Reserved */
    vuint32 CM7_3_LOCKUP:1;              /* CM7_3 core lockup status. */
    vuint32 CM7_2_RCCU1_ALARM:1;         /* Cortex M7 cores (CM7_2 and CM7_2_checker core) lockstep error status. */
    vuint32 CM7_2_RCCU2_ALARM:1;         /* Cortex M7 cores (CM7_2 and CM7_2_checker core) redundant lockstep error status. */
    vuint32 PERIPH_AXBS_S3_GSKT_ALARM:1; /* Peripheral AXBS bridge S3 IAHB gasket alarm status. */
    vuint32 _unused_8:1;                 /* Reserved */
    vuint32 EMAC2_GSKT_ALARM:1;          /* EMAC2 IAHB gasket alarm status. */
    vuint32 EMAC2_RDATA_EDC_ERR:1;       /* Status of Integrity(EDC) error on EMAC2 read data for safety. */
    vuint32 CM7_3_AHBP_RDATA_EDC_ERR:1;  /* Status of Integrity error on CM7_3 peripheral read data for safety. */
    vuint32 CM7_3_AHBM_RDATA_EDC_ERR:1;  /* Status of Integrity error on CM7_3 main read data for safety. */
    vuint32 HSE_AES_ACCEL_AXBS_ALARM:1;  /* HSE_AES_ACCEL AXBS_Lite safety alarm status. */
    vuint32 CM7_3_AHBS_ALARM:1;          /* CM7_3 AHBS interface IAHB Gasket monitor alarm status. */
    vuint32 _unused_15:1;                /* Reserved */
    vuint32 ACE_RESULT_RDATA_EDC_ERR:1;  /* Status of Integrity error on ACE ACCEL RESULT DMA master port read data for safety. */
    vuint32 ACE_FEED_RDATA_EDC_ERR:1;    /* Status of Integrity error on ACE ACCEL FEED DMA master port read data for safety. */
    vuint32 AES_ACCEL_AXBS_ALARM:1;      /* AES_ACCEL AXBS_Lite safety alarm status. */
    vuint32 AES_ACCEL_GSKT_ALARM:1;      /* AES ACCEL IAHB Gasket monitor alarm status. */
    vuint32 _unused_20:1;                /* Reserved */
    vuint32 CM7_3_AHBM_ALARM:1;          /* Status of CM7_3 AHBM interface IAHB Gasket monitor alarm. */
    vuint32 CM7_3_AHBP_ALARM:1;          /* Status of CM7_3 AHBP interface IAHB Gasket monitor alarm. */
    vuint32 CM7_3_DCDATA_ECC_ERR:1;      /* Status of Multi bit ECC error from CM7_3 DCache data memory. */
    vuint32 CM7_3_DCTAG_ECC_ERR:1;       /* Status of Multi bit ECC error from CM7_3 DCache tag memory. */
    vuint32 CM7_3_ICDATA_ECC_ERR:1;      /* Status of Multi bit ECC error from CM7_3 ICache data memory. */
    vuint32 CM7_3_ICTAG_ECC_ERR:1;       /* Status of Multi bit ECC error from CM7_3 ICache tag memory. */
    vuint32 CM7_3_ITCM_ECC_ERR:1;        /* Status of Uncorrectable ECC error from CM7_3 Instruction TCM memory. */
    vuint32 CM7_3_DTCM0_ECC_ERR:1;       /* Status of Uncorrectable ECC error from CM7_3 Data TCM memory block 0. */
    vuint32 CM7_3_DTCM1_ECC_ERR:1;       /* Status of Uncorrectable ECC error from CM7_3 Data TCM memory block 1. */
    vuint32 _unused_30:1;                /* Reserved */
    vuint32 _unused_31:1;                /* Reserved */
  } B;
} DCM_GPR_DCMROD8_tag;

typedef union DCM_GPR_DCMROD9_union_tag { /* Read Only GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 AES_FEED_DMA_TCD_ECC_ERR:1;        /* AES ACCEL FEED DMA_TCD memory uncorrectable ECC error Status. */
    vuint32 AES_FEED_DMA_TCD_ADDR_ECC_ERR:1;   /* AES ACCEL FEED DMA TCD Address ECC Error Status. */
    vuint32 AES_RESULT_DMA_TCD_ECC_ERR:1;      /* AES ACCEL RESULT DMA_TCD memory uncorrectable ECC error Status. */
    vuint32 AES_RESULT_DMA_TCD_ADDR_ECC_ERR:1; /* AES ACCEL RESULT DMA_TCD memory Error Status. */
    vuint32 AES_KP_CRC_SAFETY_ERR:1;           /* AES Key Property CRC Safety Error Status. */
    vuint32 AES_FEED_DID_SAFETY_ERR:1;         /* AES FEED DMA DID Error Status. */
    vuint32 AES_RESULT_DID_SAFETY_ERR:1;       /* AES RESULT DMA DID error status. */
    vuint32 _unused_7:25;                      /* Reserved */
  } B;
} DCM_GPR_DCMROD9_tag;

typedef union DCM_GPR_DCMROF1_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 EMAC_MDC_CHID_0:1;         /* MAC DMA Channel ID0 Status */
    vuint32 EMAC_MDC_CHID_1:1;         /* MAC DMA Channel ID1 Status */
    vuint32 EMAC_MDC_CHID_2:1;         /* MAC DMA Channel ID1 Status */
    vuint32 EMAC1_MDC_CHID_0:1;        /* MAC 1 eDMA Channel ID0 Status */
    vuint32 EMAC1_MDC_CHID_1:1;        /* MAC 1 eDMA Channel ID1 Status */
    vuint32 EMAC1_MDC_CHID_2:1;        /* MAC 1 eDMA Channel ID1 Status */
    vuint32 _unused_6:2;               /* Reserved */
    vuint32 AES_SAFETY_ERR_PRIV:1;     /* Indicates whether the privilege attribute was set or not when the AES safety error was reported. */
    vuint32 AES_SAFETY_ERR_NS:1;       /* Indicates whether the non-secure attribute was set or not when the AES safety error was reported. */
    vuint32 AES_SAFETY_ERR_DID:4;      /* Indicates the DID[3:0] value when the AES safety error was reported. */
    vuint32 _unused_14:2;              /* Reserved */
    vuint32 AES_FEED_DID_ERR_PRIV:1;   /* Indicates whether the privilege attribute was set or not when the AES feed DID error was reported. */
    vuint32 AES_FEED_DID_ERR_NS:1;     /* Indicates whether the non-secure attribute was set or not when the AES feed DID error was reported. */
    vuint32 AES_FEED_DID_ERR_DID:4;    /* Indicates DID[3:0] value when the AES feed DID error was reported. */
    vuint32 _unused_22:2;              /* Reserved */
    vuint32 AES_RESULT_DID_ERR_PRIV:1; /* Indicates whether the privilege attribute was set or not when the AES result DID error was reported. */
    vuint32 AES_RESULT_DID_ERR_NS:1;   /* Indicates whether the non-secure attribute was set or not when the AES result DID error was reported. */
    vuint32 AES_RESULT_DID_ERR_DID:1;  /* Indicates DID[3:0] value when the AES result DID error was reported. */
  } B;
} DCM_GPR_DCMROF1_tag;

typedef union DCM_GPR_DCMROF2_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID0:32;            /* Configuration bits of DCF client SDID 0. */
  } B;
} DCM_GPR_DCMROF2_tag;

typedef union DCM_GPR_DCMROF3_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID1:32;            /* Configuration bits of DCF client SDID 1. */
  } B;
} DCM_GPR_DCMROF3_tag;

typedef union DCM_GPR_DCMROF4_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID2:32;            /* Configuration bits of DCF client SDID 2. */
  } B;
} DCM_GPR_DCMROF4_tag;

typedef union DCM_GPR_DCMROF5_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID3:32;            /* Configuration bits of DCF client SDID 3. */
  } B;
} DCM_GPR_DCMROF5_tag;

typedef union DCM_GPR_DCMROF6_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID4:32;            /* Configuration bits of DCF client SDID 4. */
  } B;
} DCM_GPR_DCMROF6_tag;

typedef union DCM_GPR_DCMROF7_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID5:32;            /* Configuration bits of DCF client SDID 5. */
  } B;
} DCM_GPR_DCMROF7_tag;

typedef union DCM_GPR_DCMROF8_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID6:32;            /* Configuration bits of DCF client SDID 6. */
  } B;
} DCM_GPR_DCMROF8_tag;

typedef union DCM_GPR_DCMROF9_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID7:32;            /* Configuration bits of DCF client SDID 7. */
  } B;
} DCM_GPR_DCMROF9_tag;

typedef union DCM_GPR_DCMROF10_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID8:32;            /* Configuration bits of DCF client SDID 8. */
  } B;
} DCM_GPR_DCMROF10_tag;

typedef union DCM_GPR_DCMROF11_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID9:32;            /* Configuration bits of DCF client SDID 9. */
  } B;
} DCM_GPR_DCMROF11_tag;

typedef union DCM_GPR_DCMROF12_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID10:32;           /* Configuration bits of DCF client SDID 10. */
  } B;
} DCM_GPR_DCMROF12_tag;

typedef union DCM_GPR_DCMROF13_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID11:32;           /* Configuration bits of DCF client SDID 11. */
  } B;
} DCM_GPR_DCMROF13_tag;

typedef union DCM_GPR_DCMROF14_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID12:32;           /* Configuration bits of DCF client SDID 12. */
  } B;
} DCM_GPR_DCMROF14_tag;

typedef union DCM_GPR_DCMROF15_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID13:32;           /* Configuration bits of DCF client SDID 13. */
  } B;
} DCM_GPR_DCMROF15_tag;

typedef union DCM_GPR_DCMROF16_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID14:32;           /* Configuration bits of DCF client SDID 14. */
  } B;
} DCM_GPR_DCMROF16_tag;

typedef union DCM_GPR_DCMROF17_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_SDID15:32;           /* Configuration bits of DCF client SDID 15. */
  } B;
} DCM_GPR_DCMROF17_tag;

typedef union DCM_GPR_DCMROF19_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:29;            /* Reserved */
    vuint32 LOCKSTEP_ENB:1;          /* Lockstep Enable. */
    vuint32 DCM_DONE:1;              /* Flash Memory Scanning Status. */
    vuint32 FCCU_EOUT_DEDICATED:1;   /* FCCU EOUT Status. */
  } B;
} DCM_GPR_DCMROF19_tag;

typedef union DCM_GPR_DCMROF20_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 POR_WDG_EN:1;        /* POR Watchdog (POR_WDG) Status. */
    vuint32 _unused_1:1;         /* Reserved */
    vuint32 _unused_2:1;         /* Reserved */
    vuint32 DMA_AXBS_IAHB_BYP:1; /* Status of DMA AXBS IAHB gasket as configured in DCF record, UTEST_MISC[DMA_AXBS_IAHB_BYP]. */
    vuint32 _unused_4:1;         /* Reserved */
    vuint32 QSPI_IAHB_BYP:1;     /* QuadSPI IAHB Bypass Status. */
    vuint32 AIPS_IAHB_BYP:1;     /* Status of AIPS1/2 IAHB gasket as configured in DCF record, UTEST_MISC[AIPS_IAHB_BYP]. */
    vuint32 _unused_7:11;        /* Reserved */
    vuint32 DCF_DEST_RST_ESC:14; /* DCF Destructive Reset Escalation. */
  } B;
} DCM_GPR_DCMROF20_tag;

typedef union DCM_GPR_DCMROF21_union_tag { /* Read Only GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 DCF_DEST_RST_ESC:18;   /* DCF Destructive Reset Escalation. */
    vuint32 _unused_18:1;          /* Reserved */
    vuint32 HSE_CLK_MODE_OPTION:2; /* HSE Clock Mode Option. */
    vuint32 _unused_21:11;         /* Reserved */
  } B;
} DCM_GPR_DCMROF21_tag;

typedef union DCM_GPR_DCMRWP1_union_tag { /* Read Write GPR On Power On Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;         /* Reserved */
    vuint32 _unused_1:2;         /* Reserved */
    vuint32 CLKOUT_STANDBY:1;    /* Clockout standby expose over functional and destructive reset. */
    vuint32 _unused_4:2;         /* Reserved */
    vuint32 _unused_6:1;         /* Reserved */
    vuint32 _unused_7:1;         /* Reserved */
    vuint32 STANBDY_PWDOG_DIS:1; /* Disables the standby entry and exit monitoring window of the POR WDOG. */
    vuint32 POR_WDOG_TRIM:2;     /* Trims for POR WDG timeout value. */
    vuint32 DEST_RESET_COUNT:4;  /* Destructive Reset Counts. */
    vuint32 _unused_15:1;        /* Reserved */
    vuint32 SYS_REC_COUNTER:1;   /* */
    vuint32 _unused_21:1;        /* Reserved */
    vuint32 SBAF_REC_DIS_FRST:1; /* Disable Recovery Mode On Functional Reset. */
    vuint32 SBAF_REC_DIS_DRST:1; /* Disable Recovery Mode On Destructive Reset. */
    vuint32 _unused_24:8;        /* Reserved */
  } B;
} DCM_GPR_DCMRWP1_tag;

typedef union DCM_GPR_DCMRWP3_union_tag { /* Read Write GPR On Power On Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:9;             /* Reserved */
    vuint32 DEST_RST9_AS_IPI:1;      /* Configures a destructive reset to interrupt. */
    vuint32 _unused_10:22;           /* Reserved */
  } B;
} DCM_GPR_DCMRWP3_tag;

typedef union DCM_GPR_DCMRWD2_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;             /* Reserved */
    vuint32 _unused_1:1;             /* Reserved */
    vuint32 _unused_2:1;             /* Reserved */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 _unused_4:1;             /* Reserved */
    vuint32 _unused_5:1;             /* Reserved */
    vuint32 _unused_6:1;             /* Reserved */
    vuint32 EOUT_STAT_DUR_STEST:1;   /* Controls the EOUT state during self-test. */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} DCM_GPR_DCMRWD2_tag;

typedef union DCM_GPR_DCMRWD3_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_LOCKUP_EN:1;          /* CM7_0 Core Lockup Enable. */
    vuint32 CM7_1_LOCKUP_EN:1;          /* CM7_1 Core Lockup Enable. */
    vuint32 HSE_LOCKUP_EN:1;            /* HSE Core Lockup Enable. */
    vuint32 CM7_RCCU1_ALARM_EN:1;       /* Cortex-M7 RCCU1 Alarm Enable. */
    vuint32 CM7_RCCU2_ALARM_EN:1;       /* Cortex-M7 RCCU2 Alarm Enable. */
    vuint32 TCM_GSKT_ALARM_EN:1;        /* TCM Gasket Alarm Enable. */
    vuint32 DMA_SYS_GSKT_ALARM_EN:1;    /* eDMA-system AXBS IAHB Gasket Alarm Enable. */
    vuint32 DMA_PERIPH_GSKT_ALARM_EN:1; /* eDMA-peripheral AXBS IAHB Gasket Alarm Enable. */
    vuint32 SYS_AXBS_ALARM_EN:1;        /* System AXBS Alarm Enable. */
    vuint32 DMA_AXBS_ALARM_EN:1;        /* DMA AXBS Alarm Enable. */
    vuint32 SDHC_GSKT_ALARM_EN:1;       /* Reserved */
    vuint32 HSE_GSKT_ALARM_EN:1;        /* HSE_B Gasket Alarm Enable. */
    vuint32 QSPI_GSKT_ALARM_EN:1;       /* QuadSPI Gasket Alarm Enable. */
    vuint32 AIPS1_GSKT_ALARM_EN:1;      /* AIPS2 IAHB gasket alarm Enable. */
    vuint32 AIPS2_GSKT_ALARM_EN:1;      /* AIPS2 IAHB gasket alarm Enable. */
    vuint32 ADDR_EDC_ERR_EN:1;          /* Address EDC Error Enable. */
    vuint32 DATA_EDC_ERR_EN:1;          /* Data EDC Error Enable. */
    vuint32 TCM_AXBS_ALARM_EN:1;        /* TCM AXBS Alarm Enable. */
    vuint32 EMAC_GSKT_ALARM_EN:1;       /* EMAC Gasket Alarm Enable. */
    vuint32 PERIPH_AXBS_ALARM_EN:1;     /* Peripheral AXBS Alarm Enable. */
    vuint32 PF3_CODE_ECC_ERR_EN:1;      /* Program Flash Memory 3 Code ECC Error Enable. */
    vuint32 PF3_DATA_ECC_ERR_EN:1;      /* Program Flash Memory 3 Data ECC Error Enable. */
    vuint32 LC_ERR_EN:1;                /* Life Cycle Scanning Error Enable .*/
    vuint32 PRAM2_ECC_ERR_EN:1;         /* PRAM2 ECC Error Enable. */
    vuint32 PRAM1_ECC_ERR_EN:1;         /* PRAM1 ECC Error Enable. */
    vuint32 PRAM0_ECC_ERR_EN:1;         /* PRAM0 ECC Error Enable. */
    vuint32 CM7_0_DCDATA_ECC_ERR_EN:1;  /* Cortex-M7_0 D-cache Data ECC Error Enable. */
    vuint32 CM7_1_DCDATA_ECC_ERR_EN:1;  /* Cortex-M7_1 D-cache Data ECC Error Enable. */
    vuint32 CM7_0_DCTAG_ECC_ERR_EN:1;   /* Cortex-M7_0 D-cache Tag ECC Error Enable. */
    vuint32 CM7_1_DCTAG_ECC_ERR_EN:1;   /* Cortex-M7_1 D-cache Tag ECC Error Enable. */
    vuint32 CM7_0_ICDATA_ECC_ERR_EN:1;  /* Cortex-M7_0 I-cache ECC Error Enable. */
    vuint32 CM7_1_ICDATA_ECC_ERR_EN:1;  /* Cortex-M7_1 I-cache ECC Error Enable. */
  } B;
} DCM_GPR_DCMRWD3_tag;

typedef union DCM_GPR_DCMRWD4_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_ICTAG_ECC_ERR_EN:1;   /* Cortex-M7_0 I-cache Tag ECC Error Enable. */
    vuint32 CM7_1_ICTAG_ECC_ERR_EN:1;   /* Cortex-M7_1 I-cache Tag ECC Error Enable. */
    vuint32 CM7_0_ITCM_ECC_ERR_EN:1;    /* Cortex-M7 ITCM ECC Error Enable. */
    vuint32 CM7_0_DTCM0_ECC_ERR_EN:1;   /* Cortex-M7_0 DTCM 0 ECC Error Enable. */
    vuint32 CM7_0_DTCM1_ECC_ERR_EN:1;   /* Cortex-M7_0 DTCM 1 ECC Error Enable. */
    vuint32 CM7_1_ITCM_ECC_ERR_EN:1;    /* Cortex-M7_1 ITCM ECC Error Enable. */
    vuint32 CM7_1_DTCM0_ECC_ERR_EN:1;   /* Cortex-M7_1 DTCM 0 ECC Error Enable. */
    vuint32 CM7_1_DTCM1_ECC_ERR_EN:1;   /* Cortex-M7_1 DTCM 1 ECC Error Enable. */
    vuint32 DMA_TCD_RAM_ECC_ERR_EN:1;   /* eDMA TCD RAM ECC Error Enable. */
    vuint32 PRAM0_FCCU_ALARM_EN:1;      /* PRAM0 FCCU Alarm Enable. */
    vuint32 PRAM1_FCCU_ALARM_EN:1;      /* PRAM1 FCCU Alarm Enable. */
    vuint32 HSE_RAM_ECC_ERR_EN:1;       /* HSE_B RAM Uncorrectable ECC Error Enable. */
    vuint32 PF0_CODE_ECC_ERR_EN:1;      /* PF0 Code ECC Error Enable. */
    vuint32 PF0_DATA_ECC_ERR_EN:1;      /* PF0 Data ECC Error Enable. */
    vuint32 PF1_CODE_ECC_ERR_EN:1;      /* PF1 Code ECC Error Enable. */
    vuint32 PF1_DATA_ECC_ERR_EN:1;      /* PF1 Data ECC Error Enable. */
    vuint32 PF2_CODE_ECC_ERR_EN:1;      /* PF2 Code ECC Error Enable. */
    vuint32 PF2_DATA_ECC_ERR_EN:1;      /* PF2 Data ECC Error Enable. */
    vuint32 FLASH_EDC_ERR_EN:1;         /* Flash Memory EDC Error Enable. */
    vuint32 FLASH_ADDR_ENC_ERR_EN:1;    /* Flash Memory Address Encode Error Enable. */
    vuint32 FLASH_REF_ERR_EN:1;         /* Flash Memory Reference Error Encode. */
    vuint32 FLASH_RST_ERR_EN:1;         /* Flash Memory Reset Error Enable. */
    vuint32 FLASH_SCAN_ERR_EN:1;        /* Flash Memory Scanning Error Enable. */
    vuint32 PRAM2_FCCU_ALARM_EN:1;      /* PRAM2 FCCU Alarm Enable. */
    vuint32 _unused_24:1;               /* Reserved */
    vuint32 FLASH_ECC_ERR_EN:1;         /* Flash Controller ECC Error Enable. */
    vuint32 VDD1P1_GNG_ERR_EN:1;        /* VDD1PD1 Go/No-go Error Enable. */
    vuint32 VDD2P5_GNG_ERR_EN:1;        /* VDD2P5 Go/No-go Error Enable. */
    vuint32 SDHC_RDATA_EDC_ERR_EN:1;    /* Reserved */
    vuint32 TEST_ACTIVATION_0_ERR_EN:1; /* Test Activation 0 Error Enable. */
    vuint32 TEST_ACTIVATION_1_ERR_EN:1; /* Test Activation 1 Error Enable. */
    vuint32 CM7_2_LOCKUP_EN:1;          /* Cortex-M7_2 core lockup. */
  } B;
} DCM_GPR_DCMRWD4_tag;

typedef union DCM_GPR_DCMRWD5_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;                   /* Reserved */
    vuint32 INTM_0_ERR_EN:1;               /* INTM 0 Error Enable */
    vuint32 INTM_1_ERR_EN:1;               /* INTM 1 Error Enable */
    vuint32 INTM_2_ERR_EN:1;               /* INTM 2 Error Enable */
    vuint32 INTM_3_ERR_EN:1;               /* INTM 3 Error Enable */
    vuint32 SW_NCF_0_EN:1;                 /* Software NCF 0 Enable */
    vuint32 SW_NCF_1_EN:1;                 /* Software NCF 1 Enable */
    vuint32 SW_NCF_2_EN:1;                 /* Software NCF 2 Enable */
    vuint32 SW_NCF_3_EN:1;                 /* Software NCF 3 Enable */
    vuint32 STCU_NCF_EN:1;                 /* STCU2 NCF Enable */
    vuint32 MBIST_ACTIVATION_ERR_EN:1;     /* MBIST Activation Error Enable */
    vuint32 STCU_BIST_USER_CF_EN:1;        /* STCU2 BIST User CF Enable */
    vuint32 MCT_BUS_ERR_EN:1;              /* MCT Bus Error Enable */
    vuint32 DEBUG_ACTIVATION_ERR_EN:1;     /* Debug Activation Error Enable. */
    vuint32 TCM_RDATA_EDC_ERR_EN:1;        /* Reserved */
    vuint32 EMAC_RDATA_EDC_ERR_EN:1;       /* EMAC Read Data EDC Error Enable. */
    vuint32 _unused_16:1;                  /* Reserved */
    vuint32 DMA_RDATA_EDC_ERR_EN:1;        /* eDMA Read Data EDC Error Enable. */
    vuint32 CM7_1_AHBP_RDATA_EDC_ERR_EN:1; /* Cortex-M7_1 AHBP Read Data EDC Error Enable. */
    vuint32 CM7_1_AHBM_RDATA_EDC_ERR_EN:1; /* Cortex-M7_1 AHBM Read Data EDC Error Enable. */
    vuint32 CM7_0_AHBP_RDATA_EDC_ERR_EN:1; /* Cortex-M7_0 AHBP Read Data EDC Error Enable. */
    vuint32 CM7_0_AHBM_RDATA_EDC_ERR_EN:1; /* Cortex-M7_0 AHBM Read Data EDC Error Enable. */
    vuint32 HSE_RDATA_EDC_ERR_EN:1;        /* HSE_B Read Data EDC Error Enable. */
    vuint32 CM7_2_AHBP_RDATA_EDC_ERR_EN:1; /* Cortex-M7_2 AHBP Read Data EDC Error Enable. */
    vuint32 CM7_2_AHBM_RDATA_EDC_ERR_EN:1; /* Cortex-M7_2 AHBM Read Data EDC Error Enable. */
    vuint32 CM7_2_DCDATA_ECC_ERR_EN:1;     /* Cortex-M7_2 D-cache Data ECC Error Enable. */
    vuint32 CM7_2_DCTAG_ECC_ERR_EN:1;      /* Cortex-M7_2 D-cache Tag ECC Error Enable. */
    vuint32 CM7_2_ICDATA_ECC_ERR_EN:1;     /* Cortex-M7_2 I-cache Data ECC Error Enable. */
    vuint32 CM7_2_ICTAG_ECC_ERR_EN:1;      /* Cortex-M7_2 I-cache Tag ECC Error Enable. */
    vuint32 CM7_2_ITCM_ECC_ERR_EN:1;       /* Cortex-M7_2 ITCM ECC Error Enable. */
    vuint32 CM7_2_DTCM0_ECC_ERR_EN:1;      /* Cortex-M7_2 DTCM 0 ECC Error Enable. */
    vuint32 CM7_2_DTCM1_ECC_ERR_EN:1;      /* Cortex-M7_2 DTCM 1 ECC Error Enable. */
  } B;
} DCM_GPR_DCMRWD5_tag;

typedef union DCM_GPR_DCMRWD6_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 EDMA_DBG_DIS_CM7_0:1;     /* EDMA Debug Disable Cortex-M7_0 */
    vuint32 FCCU_DBG_DIS_CM7_0:1;     /* FCCU Debug Disable Cortex-M7_0 */
    vuint32 LCU0_DBG_DIS_CM7_0:1;     /* LCU0 Debug Disable Cortex-M7_0 */
    vuint32 LCU1_DBG_DIS_CM7_0:1;     /* LCU1 Debug Disable Cortex-M7_0 */
    vuint32 EMIOS0_DBG_DIS_CM7_0:1;   /* EMIOS0 Debug Disable Cortex-M7_0 */
    vuint32 EMIOS1_DBG_DIS_CM7_0:1;   /* EMIOS1 Debug Disable Cortex-M7_0 */
    vuint32 EMIOS2_DBG_DIS_CM7_0:1;   /* EMIOS2 Debug Disable Cortex-M7_0 */
    vuint32 RTC_DBG_DIS_CM7_0:1;      /* RTC Debug Disable Cortex-M7_0 */
    vuint32 SWT0_DBG_DIS_CM7_0:1;     /* SWT0 Debug Disable Cortex-M7_0 */
    vuint32 SWT1_DBG_DIS_CM7_0:1;     /* SWT1 Debug Disable Cortex-M7_0 */
    vuint32 STM0_DBG_DIS_CM7_0:1;     /* STM0 Debug Disable Cortex-M7_0 */
    vuint32 STM1_DBG_DIS_CM7_0:1;     /* STM1 Debug Disable Cortex-M7_0 */
    vuint32 PIT0_DBG_DIS_CM7_0:1;     /* PIT0 Debug Disable Cortex-M7_0 */
    vuint32 PIT1_DBG_DIS_CM7_0:1;     /* PIT1 Debug Disable Cortex-M7_0 */
    vuint32 PIT2_DBG_DIS_CM7_0:1;     /* PIT2 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI0_DBG_DIS_CM7_0:1;   /* LPSPI0 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI1_DBG_DIS_CM7_0:1;   /* LPSPI1 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI2_DBG_DIS_CM7_0:1;   /* LPSPI2 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI3_DBG_DIS_CM7_0:1;   /* LPSPI3 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI4_DBG_DIS_CM7_0:1;   /* LPSPI4 Debug Disable Cortex-M7_0 */
    vuint32 LPSPI5_DBG_DIS_CM7_0:1;   /* LPSPI5 Debug Disable Cortex-M7_0 */
    vuint32 LPI2C0_DBG_DIS_CM7_0:1;   /* LPI2C0 Debug Disable Cortex-M7_0 */
    vuint32 LPI2C1_DBG_DIS_CM7_0:1;   /* LPI2C1 Debug Disable Cortex-M7_0 */
    vuint32 FLEXIO_DBG_DIS_CM7_0:1;   /* FLEXIO Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN0_DBG_DIS_CM7_0:1; /* FLEXCAN0 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN1_DBG_DIS_CM7_0:1; /* FLEXCAN1 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN2_DBG_DIS_CM7_0:1; /* FLEXCAN2 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN3_DBG_DIS_CM7_0:1; /* FLEXCAN3 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN4_DBG_DIS_CM7_0:1; /* FLEXCAN4 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN5_DBG_DIS_CM7_0:1; /* FLEXCAN5 Debug Disable Cortex-M7_0 */
    vuint32 SAI0_DBG_DIS_CM7_0:1;     /* SAI0 Debug Disable Cortex-M7_0 */
    vuint32 SAI1_DBG_DIS_CM7_0:1;     /* SAI1 Debug Disable Cortex-M7_0 */
  } B;
} DCM_GPR_DCMRWD6_tag;

typedef union DCM_GPR_DCMRWD7_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;              /* Reserved */
    vuint32 FLEXCAN6_DBG_DIS_CM7_0:1; /* FLEXCAN6 Debug Disable Cortex-M7_0 */
    vuint32 FLEXCAN7_DBG_DIS_CM7_0:1; /* FLEXCAN7 Debug Disable Cortex-M7_0 */
    vuint32 STM2_DBG_DIS_CM7_0:1;     /* STM2 Debug Disable Cortex-M7_0 */
    vuint32 SWT2_DBG_DIS_CM7_0:1;     /* SWT2 Debug Disable Cortex-M7_0 */
    vuint32 _unused_5:1;              /* Reserved */
    vuint32 _unused_6:1;              /* Reserved */
    vuint32 _unused_7:1;              /* Reserved */
    vuint32 _unused_8:1;              /* Reserved */
    vuint32 _unused_9:1;              /* Reserved */
    vuint32 _unused_10:1;             /* Reserved */
    vuint32 _unused_11:1;             /* Reserved */
    vuint32 _unused_12:1;             /* Reserved */
    vuint32 _unused_13:1;             /* Reserved */
    vuint32 _unused_14:1;             /* Reserved */
    vuint32 _unused_15:2;             /* Reserved */
    vuint32 _unused_17:1;             /* Reserved */
    vuint32 _unused_18:1;             /* Reserved */
    vuint32 _unused_19:1;             /* Reserved */
    vuint32 _unused_20:1;             /* Reserved */
    vuint32 SWT3_DBG_DIS_CM7_0:1;     /* SWT3 Debug Disable Cortex-M7_0 */
    vuint32 STM3_DBG_DIS_CM7_0:1;     /* STM3 Debug Disable Cortex-M7_0 */
    vuint32 PIT3_DBG_DIS_CM7_0:1;     /* PIT3 Debug Disable Cortex-M7_0 */
    vuint32 _unused_24:1;             /* Reserved */
    vuint32 FLEXCAN9_DBG_DIS_CM7_0:1; /* FLEXCAN9 Debug Disable Cortex-M7_0 */
    vuint32 _unused_26:6;             /* Reserved */
  } B;
} DCM_GPR_DCMRWD7_tag;

typedef union DCM_GPR_DCMRWD8_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 EDMA_DBG_DIS_CM7_1:1;     /* EDMA Debug Disable Cortex-M7_1 */
    vuint32 FCCU_DBG_DIS_CM7_1:1;     /* FCCU Debug Disable Cortex-M7_1 */
    vuint32 LCU0_DBG_DIS_CM7_1:1;     /* LCU0 Debug Disable Cortex-M7_1 */
    vuint32 LCU1_DBG_DIS_CM7_1:1;     /* LCU1 Debug Disable Cortex-M7_1 */
    vuint32 EMIOS0_DBG_DIS_CM7_1:1;   /* EMIOS0 Debug Disable Cortex-M7_1 */
    vuint32 EMIOS1_DBG_DIS_CM7_1:1;   /* EMIOS1 Debug Disable Cortex-M7_1 */
    vuint32 EMIOS2_DBG_DIS_CM7_1:1;   /* EMIOS2 Debug Disable Cortex-M7_1 */
    vuint32 RTC_DBG_DIS_CM7_1:1;      /* RTC Debug Disable Cortex-M7_1 */
    vuint32 SWT0_DBG_DIS_CM7_1:1;     /* SWT0 Debug Disable Cortex-M7_1 */
    vuint32 SWT1_DBG_DIS_CM7_1:1;     /* SWT1 Debug Disable Cortex-M7_1 */
    vuint32 STM0_DBG_DIS_CM7_1:1;     /* STM0 Debug Disable Cortex-M7_1 */
    vuint32 STM1_DBG_DIS_CM7_1:1;     /* STM1 Debug Disable Cortex-M7_1 */
    vuint32 PIT0_DBG_DIS_CM7_1:1;     /* PIT0 Debug Disable Cortex-M7_1 */
    vuint32 PIT1_DBG_DIS_CM7_1:1;     /* PIT1 Debug Disable Cortex-M7_1 */
    vuint32 PIT2_DBG_DIS_CM7_1:1;     /* PIT2 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI0_DBG_DIS_CM7_1:1;   /* LPSPI0 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI1_DBG_DIS_CM7_1:1;   /* LPSPI1 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI2_DBG_DIS_CM7_1:1;   /* LPSPI2 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI3_DBG_DIS_CM7_1:1;   /* LPSPI3 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI4_DBG_DIS_CM7_1:1;   /* LPSPI4 Debug Disable Cortex-M7_1 */
    vuint32 LPSPI5_DBG_DIS_CM7_1:1;   /* LPSPI5 Debug Disable Cortex-M7_1 */
    vuint32 LPI2C0_DBG_DIS_CM7_1:1;   /* LPI2C0 Debug Disable Cortex-M7_1 */
    vuint32 LPI2C1_DBG_DIS_CM7_1:1;   /* LPI2C1 Debug Disable Cortex-M7_1 */
    vuint32 FLEXIO_DBG_DIS_CM7_1:1;   /* FLEXIO Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN0_DBG_DIS_CM7_1:1; /* FLEXCAN0 Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN1_DBG_DIS_CM7_1:1; /* FLEXCAN1 Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN2_DBG_DIS_CM7_1:1; /* FLEXCAN2 Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN3_DBG_DIS_CM7_1:1; /* FLEXCAN3 Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN4_DBG_DIS_CM7_1:1; /* FLEXCAN4 Debug Disable Cortex-M7_1 */
    vuint32 FLEXCAN5_DBG_DIS_CM7_1:1; /* FLEXCAN5 Debug Disable Cortex-M7_1 */
    vuint32 SAI0_DBG_DIS_CM7_1:1;     /* SAI0 Debug Disable Cortex-M7_1 */
    vuint32 SAI1_DBG_DIS_CM7_1:1;     /* SAI1 Debug Disable Cortex-M7_1 */
  } B;
} DCM_GPR_DCMRWD8_tag;

typedef union DCM_GPR_DCMRWD9_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;              /* Reserved */
    vuint32 _unused_1:1;              /* Reserved */
    vuint32 _unused_2:1;              /* Reserved */
    vuint32 _unused_3:1;              /* Reserved */
    vuint32 _unused_4:1;              /* Reserved */
    vuint32 _unused_5:1;              /* Reserved */
    vuint32 _unused_6:5;              /* Reserved */
    vuint32 _unused_11:1;             /* Reserved */
    vuint32 _unused_12:1;             /* Reserved */
    vuint32 _unused_13:1;             /* Reserved */
    vuint32 _unused_14:1;             /* Reserved */
    vuint32 _unused_15:2;             /* Reserved */
    vuint32 _unused_17:4;             /* Reserved */
    vuint32 SWT3_DBG_DIS_CM7_1:1;     /* SWT3 Debug Disable Cortex-M7_1 */
    vuint32 STM3_DBG_DIS_CM7_1:1;     /* STM3 Debug Disable Cortex-M7_1 */
    vuint32 PIT3_DBG_DIS_CM7_1:1;     /* PIT3 Debug Disable Cortex-M7_1 */
    vuint32 _unused_24:1;             /* Reserved */
    vuint32 FLEXCAN9_DBG_DIS_CM7_1:1; /* FLEXCAN9 Debug Disable Cortex-M7_1 */
    vuint32 _unused_26:6;             /* Reserved */
  } B;
} DCM_GPR_DCMRWD9_tag;

typedef union DCM_GPR_DCMRWD10_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} DCM_GPR_DCMRWD10_tag;

typedef union DCM_GPR_DCMRWD11_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} DCM_GPR_DCMRWD11_tag;

typedef union DCM_GPR_DCMRWD12_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 EDMA_DBG_DIS_CM7_2:1;     /* EDMA Debug Disable For Cortex M7_2 */
    vuint32 FCCU_DBG_DIS_CM7_2:1;     /* FCCU Debug Disable For Cortex M7_2 */
    vuint32 LCU0_DBG_DIS_CM7_2:1;     /* LCU0 Debug Disable For Cortex M7_2 */
    vuint32 LCU1_DBG_DIS_CM7_2:1;     /* LCU1 Debug Disable For Cortex M7_2 */
    vuint32 eMIOS0_DBG_DIS_CM7_2:1;   /* eMIOS0 Debug Disable For Cortex M7_2 */
    vuint32 eMIOS1_DBG_DIS_CM7_2:1;   /* eMIOS1 Debug Disable For Cortex M7_2 */
    vuint32 eMIOS2_DBG_DIS_CM7_2:1;   /* eMIOS2 Debug Disable For Cortex M7_2 */
    vuint32 RTC_DBG_DIS_CM7_2:1;      /* RTC Debug Disable For Cortex M7_2 */
    vuint32 SWT0_DBG_DIS_CM7_2:1;     /* SWT0 Debug Disable For Cortex M7_2 */
    vuint32 _unused_9:1;              /* Reserved */
    vuint32 STM0_DBG_DIS_CM7_2:1;     /* STM0 Debug Disable For Cortex M7_2 */
    vuint32 STM1_DBG_DIS_CM7_2:1;     /* STM1 Debug Disable For Cortex M7_2 */
    vuint32 PIT0_DBG_DIS_CM7_2:1;     /* PIT0 Debug Disable For Cortex M7_2 */
    vuint32 PIT1_DBG_DIS_CM7_2:1;     /* PIT1 Debug Disable For Cortex M7_2 */
    vuint32 PIT2_DBG_DIS_CM7_2:1;     /* PIT2 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI0_DBG_DIS_CM7_2:1;   /* LPSPI0 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI1_DBG_DIS_CM7_2:1;   /* LPSPI1 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI2_DBG_DIS_CM7_2:1;   /* LPSPI2 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI3_DBG_DIS_CM7_2:1;   /* LPSPI3 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI4_DBG_DIS_CM7_2:1;   /* LPSPI4 Debug Disable For Cortex M7_2 */
    vuint32 LPSPI5_DBG_DIS_CM7_2:1;   /* LPSPI5 Debug Disable For Cortex M7_2 */
    vuint32 LPI2C0_DBG_DIS_CM7_2:1;   /* LPI2C0 Debug Disable For Cortex M7_2 */
    vuint32 LPI2C1_DBG_DIS_CM7_2:1;   /* LPI2C1 Debug Disable For Cortex M7_2 */
    vuint32 FLEXIO_DBG_DIS_CM7_2:1;   /* FLEXIO Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN0_DBG_DIS_CM7_2:1; /* FLEXCAN0 Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN1_DBG_DIS_CM7_2:1; /* FLEXCAN1 Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN2_DBG_DIS_CM7_2:1; /* FLEXCAN2 Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN3_DBG_DIS_CM7_2:1; /* FLEXCAN3 Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN4_DBG_DIS_CM7_2:1; /* FLEXCAN4 Debug Disable For Cortex M7_2 */
    vuint32 FLEXCAN5_DBG_DIS_CM7_2:1; /* FLEXCAN5 Debug Disable For Cortex M7_2 */
    vuint32 SAI0_DBG_DIS_CM7_2:1;     /* SAI0 Debug Disable For Cortex M7_2 */
    vuint32 SAI1_DBG_DIS_CM7_2:1;     /* SAI1 Debug Disable For Cortex M7_2 */
  } B;
} DCM_GPR_DCMRWD12_tag;

typedef union DCM_GPR_DCMRWD13_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;              /* Reserved */
    vuint32 FLEXCAN6_DBG_DIS_CM7_2:1; /* FlexCAN6 Debug Disable For Cortex-M7_2.  */
    vuint32 FLEXCAN7_DBG_DIS_CM7_2:1; /* FLEXCAN7 debug disable bit for CM7_2. */
    vuint32 STM2_DBG_DIS_CM7_2:1;     /* STM2 Debug Disable For Cortex-M7_2. */
    vuint32 SWT2_DBG_DIS_CM7_2:1;     /* SWT2 Debug Disable For Cortex-M7_2. */
    vuint32 _unused_5:1;              /* Reserved */
    vuint32 _unused_6:1;              /* Reserved */
    vuint32 _unused_7:1;              /* Reserved */
    vuint32 _unused_8:1;              /* Reserved */
    vuint32 _unused_9:1;              /* Reserved */
    vuint32 _unused_10:1;             /* Reserved */
    vuint32 _unused_11:1;             /* Reserved */
    vuint32 _unused_12:1;             /* Reserved */
    vuint32 _unused_13:1;             /* Reserved */
    vuint32 _unused_14:1;             /* Reserved */
    vuint32 _unused_15:2;             /* Reserved */
    vuint32 _unused_17:1;             /* Reserved */
    vuint32 _unused_18:1;             /* Reserved */
    vuint32 _unused_19:1;             /* Reserved */
    vuint32 _unused_20:1;             /* Reserved */
    vuint32 SWT3_DBG_DIS_CM7_2:1;     /* SWT3 Debug Disable Cortex-M7_2 */
    vuint32 STM3_DBG_DIS_CM7_2:1;     /* STM3 Debug Disable Cortex-M7_2 */
    vuint32 PIT3_DBG_DIS_CM7_2:1;     /* PIT3 Debug Disable Cortex-M7_2 */
    vuint32 _unused_24:1;             /* Reserved */
    vuint32 FLEXCAN9_DBG_DIS_CM7_2:1; /* FLEXCAN9 Debug Disable Cortex-M7_2 */
    vuint32 _unused_26:6;             /* Reserved */
  } B;
} DCM_GPR_DCMRWD13_tag;

typedef union DCM_GPR_DCMRWD14_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;              /* Reserved */
    vuint32 _unused_1:1;              /* Reserved */
    vuint32 _unused_2:1;              /* Reserved */
    vuint32 QSPI_FLASHA_ECC_ERR_EN:1; /* QSPI FLASHA ECC Error Enable. */
    vuint32 _unused_4:1;              /* Reserved */
    vuint32 _unused_5:1;              /* Reserved */
    vuint32 _unused_6:1;              /* Reserved */
    vuint32 _unused_7:1;              /* Reserved */
    vuint32 _unused_8:1;              /* Reserved */
    vuint32 _unused_9:1;              /* Reserved */
    vuint32 _unused_10:1;             /* Reserved */
    vuint32 _unused_11:1;             /* Reserved */
    vuint32 _unused_12:1;             /* Reserved */
    vuint32 _unused_13:1;             /* Reserved */
    vuint32 _unused_14:1;             /* Reserved */
    vuint32 _unused_15:1;             /* Reserved */
    vuint32 _unused_16:1;             /* Reserved */
    vuint32 _unused_17:1;             /* Reserved */
    vuint32 _unused_18:1;             /* Reserved */
    vuint32 _unused_19:1;             /* Reserved */
    vuint32 _unused_20:1;             /* Reserved */
    vuint32 _unused_21:1;             /* Reserved */
    vuint32 _unused_22:1;             /* Reserved */
    vuint32 _unused_23:1;             /* Reserved */
    vuint32 _unused_24:1;             /* Reserved */
    vuint32 _unused_25:1;             /* Reserved */
    vuint32 AIPS0_GSKT_ALARM_EN:1;    /* AIPS0 Gasket Alarm Enable. */
    vuint32 _unused_27:1;             /* Reserved */
    vuint32 _unused_28:1;             /* Reserved */
    vuint32 _unused_29:1;             /* Reserved */
    vuint32 TCM_PRAM_AXBS_ALARM_EN:1; /* TCM_PRAM AXBS Alarm Enable. */
    vuint32 _unused_31:1;             /* Reserved */
  } B;
} DCM_GPR_DCMRWD14_tag;

typedef union DCM_GPR_DCMRWD15_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_AHBM_ALARM_EN:1; /* Cortex-M7_0 AHBM Alarm Enable. */
    vuint32 CM7_1_AHBM_ALARM_EN:1; /* Cortex-M7_1 AHBM Alarm Enable. */
    vuint32 CM7_2_AHBM_ALARM_EN:1; /* Cortex-M7_2 AHBM Alarm Enable. */
    vuint32 CM7_0_AHBP_ALARM_EN:1; /* Cortex-M7_0 AHBP Alarm Enable. */
    vuint32 CM7_1_AHBP_ALARM_EN:1; /* Cortex-M7_1 AHBP Alarm Enable. */
    vuint32 CM7_2_AHBP_ALARM_EN:1; /* Cortex-M7_2 AHBP Alarm Enable. */
    vuint32 _unused_6:1;           /* Reserved */
    vuint32 _unused_7:1;           /* Reserved */
    vuint32 _unused_8:1;           /* Reserved */
    vuint32 _unused_9:1;           /* Reserved */
    vuint32 _unused_10:1;          /* Reserved */
    vuint32 VDD1P1_GNG2_ERR_EN:1;  /* VDD1P1 Go Nogo Error Enable. */
    vuint32 VDD2P5_GNG2_ERR_EN:1;  /* VDD2P5 Go Nogo Error Enable. */
    vuint32 _unused_13:1;          /* Reserved */
    vuint32 _unused_14:1;          /* Reserved */
    vuint32 _unused_15:1;          /* Reserved */
    vuint32 _unused_16:1;          /* Reserved */
    vuint32 _unused_17:1;          /* Reserved */
    vuint32 _unused_18:1;          /* Reserved */
    vuint32 _unused_19:1;          /* Reserved */
    vuint32 _unused_20:1;          /* Reserved */
    vuint32 _unused_21:1;          /* Reserved */
    vuint32 _unused_22:1;          /* Reserved */
    vuint32 _unused_23:1;          /* Reserved */
    vuint32 _unused_24:1;          /* Reserved */
    vuint32 _unused_25:1;          /* Reserved */
    vuint32 _unused_26:1;          /* Reserved */
    vuint32 _unused_27:1;          /* Reserved */
    vuint32 CM7_0_AHBS_ALARM_EN:1; /* Cortex-M7_0 AHBS Alarm Enable. */
    vuint32 CM7_1_AHBS_ALARM_EN:1; /* Cortex-M7_1 AHBS Alarm Enable. */
    vuint32 CM7_2_AHBS_ALARM_EN:1; /* Cortex-M7_2 AHBS Alarm Enable. */
    vuint32 _unused_31:1;          /* Reserved */
  } B;
} DCM_GPR_DCMRWD15_tag;

typedef union DCM_GPR_DCMRWD16_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 PRAM0_GSKT_ALARM_EN:1;          /* Reserved */
    vuint32 PRAM1_GSKT_ALARM_EN:1;          /* Reserved */
    vuint32 PRAM2_TCM_ALARM_EN:1;           /* Reserved */
    vuint32 PRAM2_GSKT_ALARM_EN:1;          /* Reserved */
    vuint32 CM7_3_LOCKUP_EN:1;              /* CM7_3 core lockup. */
    vuint32 CM7_2_RCCU1_ALARM_EN:1;         /* Cortex M7 cores (CM7_2 and CM7_2_checker core) lockstep error Enable. */
    vuint32 CM7_2_RCCU2_ALARM_EN:1;         /* Cortex M7 cores (CM7_2 and CM7_2_checker core) redundant lockstep error Enable. */
    vuint32 PERIPH_AXBS_S3_GSKT_ALARM_EN:1; /* Peripheral AXBS bridge S3 IAHB gasket alarm Enable. */
    vuint32 _unused_8:1;                    /* Reserved */
    vuint32 EMAC2_GSKT_ALARM_EN:1;          /* EMAC2 IAHB gasket alarm Enable. */
    vuint32 EMAC2_RDATA_EDC_ERR_EN:1;       /* Integrity(EDC) error Enable on EMAC2 read data for safety. */
    vuint32 CM7_3_AHBP_RDATA_EDC_ERR_EN:1;  /* Integrity error Enable on CM7_3 peripheral read data for safety. */
    vuint32 CM7_3_AHBM_RDATA_EDC_ERR_EN:1;  /* Integrity error Enable on CM7_3 main read data for safety. */
    vuint32 HSE_AES_ACCEL_AXBS_ALARM_EN:1;  /* HSE_AES_ACCEL AXBS_Lite safety alarm Enable. */
    vuint32 CM7_3_AHBS_ALARM_EN:1;          /* CM7_3 AHBS interface IAHB Gasket monitor alarm Enable. */
    vuint32 _unused_15:1;                   /* Reserved */
    vuint32 ACE_RESULT_RDATA_EDC_ERR_EN:1;  /* Integrity error Enable on ACE ACCEL RESULT DMA master port read data for safety. */
    vuint32 ACE_FEED_RDATA_EDC_ERR_EN:1;    /* Integrity error Enable on ACE ACCEL FEED DMA master port read data for safety. */
    vuint32 AES_ACCEL_AXBS_ALARM_EN:1;      /* AES_ACCEL AXBS_Lite safety alarm Enable. */
    vuint32 AES_ACCEL_GSKT_ALARM_EN:1;      /* AES ACCEL IAHB Gasket monitor alarm Enable. */
    vuint32 _unused_20:1;                   /* Reserved */
    vuint32 CM7_3_AHBM_ALARM_EN:1;          /* CM7_3 AHBM interface IAHB Gasket monitor alarm Enable. */
    vuint32 CM7_3_AHBP_ALARM_EN:1;          /* CM7_3 AHBP interface IAHB Gasket monitor alarm Enable. */
    vuint32 CM7_3_DCDATA_ECC_ERR_EN:1;      /* Multi bit ECC error Enable from CM7_3 DCache data memory. */
    vuint32 CM7_3_DCTAG_ECC_ERR_EN:1;       /* Multi bit ECC error Enable from CM7_3 DCache tag memory. */
    vuint32 CM7_3_ICDATA_ECC_ERR_EN:1;      /* Multi bit ECC error Enable from CM7_3 ICache data memory. */
    vuint32 CM7_3_ICTAG_ECC_ERR_EN:1;       /* Multi bit ECC error Enable from CM7_3 ICache tag memory. */
    vuint32 CM7_3_ITCM_ECC_ERR_EN:1;        /* Uncorrectable ECC error Enable from CM7_3 Instruction TCM memory. */
    vuint32 CM7_3_DTCM0_ECC_ERR_EN:1;       /* Uncorrectable ECC error Enable from CM7_3 Data TCM memory block 0. */
    vuint32 CM7_3_DTCM1_ECC_ERR_EN:1;       /* Uncorrectable ECC error Enable from CM7_3 Data TCM memory block 1. */
    vuint32 _unused_30:1;                   /* Reserved */
    vuint32 _unused_31:1;                   /* Reserved */
  } B;
} DCM_GPR_DCMRWD16_tag;

typedef union DCM_GPR_DCMRWD17_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 AES_FEED_DMA_TCD_ECC_ERR_EN:1;        /* AES ACCEL FEED DMA_TCD memory uncorrectable ECC error Status*/
    vuint32 AES_FEED_DMA_TCD_ADDR_ECC_ERR_EN:1;   /* AES ACCEL FEED DMA TCD Address ECC Error Status */
    vuint32 AES_RESULT_DMA_TCD_ECC_ERR_EN:1;      /* AES ACCEL RESULT DMA_TCD memory uncorrectable ECC error Status */
    vuint32 AES_RESULT_DMA_TCD_ADDR_ECC_ERR_EN:1; /* AES ACCEL RESULT DMA_TCD memory Error Status. */
    vuint32 AES_KP_CRC_SAFETY_ERR_EN:1;           /* AES Key Property CRC Safety Error Status. */
    vuint32 AES_FEED_DID_SAFETY_ERR_EN:1;         /* AES FEED DMA DID Error Status. */
    vuint32 AES_RESULT_DID_SAFETY_ERR_EN:1;       /* AES RESULT DMA DID error status. */
    vuint32 _unused_7:25;                         /* Reserved */
  } B;
} DCM_GPR_DCMRWD17_tag;

typedef union DCM_GPR_DCMRWD19_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 EDMA_DBG_DIS_CM7_3:1;     /* EDMA Debug Disable For Cortex-M7_3 */
    vuint32 FCCU_DBG_DIS_CM7_3:1;     /* FCCU Debug Disable For Cortex-M7_3 */
    vuint32 LCU0_DBG_DIS_CM7_3:1;     /* LCU0 Debug Disable For Cortex-M7_3 */
    vuint32 LCU1_DBG_DIS_CM7_3:1;     /* LCU1 Debug Disable For Cortex-M7_3 */
    vuint32 eMIOS0_DBG_DIS_CM7_3:1;   /* eMIOS0 Debug Disable For Cortex-M7_3 */
    vuint32 eMIOS1_DBG_DIS_CM7_3:1;   /* eMIOS1 Debug Disable For Cortex-M7_3 */
    vuint32 eMIOS2_DBG_DIS_CM7_3:1;   /* eMIOS2 Debug Disable For Cortex-M7_3 */
    vuint32 RTC_DBG_DIS_CM7_3:1;      /* RTC Debug Disable For Cortex-M7_3 */
    vuint32 SWT0_DBG_DIS_CM7_3:1;     /* SWT0 Debug Disable For Cortex-M7_3 */
    vuint32 SWT1_DBG_DIS_CM7_3:1;     /* SWT1 Debug Disable For Cortex-M7_3 */
    vuint32 STM0_DBG_DIS_CM7_3:1;     /* STM0 Debug Disable For Cortex-M7_3 */
    vuint32 STM1_DBG_DIS_CM7_3:1;     /* STM1 Debug Disable For Cortex-M7_3 */
    vuint32 PIT0_DBG_DIS_CM7_3:1;     /* PIT0 Debug Disable For Cortex-M7_3 */
    vuint32 PIT1_DBG_DIS_CM7_3:1;     /* PIT1 Debug Disable For Cortex-M7_3 */
    vuint32 PIT2_DBG_DIS_CM7_3:1;     /* PIT2 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI0_DBG_DIS_CM7_3:1;   /* LPSPI0 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI1_DBG_DIS_CM7_3:1;   /* LPSPI1 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI2_DBG_DIS_CM7_3:1;   /* LPSPI2 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI3_DBG_DIS_CM7_3:1;   /* LPSPI3 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI4_DBG_DIS_CM7_3:1;   /* LPSPI4 Debug Disable For Cortex-M7_3 */
    vuint32 LPSPI5_DBG_DIS_CM7_3:1;   /* LPSPI5 Debug Disable For Cortex-M7_3 */
    vuint32 LPI2C0_DBG_DIS_CM7_3:1;   /* LPI2C0 Debug Disable For Cortex-M7_3 */
    vuint32 LPI2C1_DBG_DIS_CM7_3:1;   /* LPI2C1 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXIO_DBG_DIS_CM7_3:1;   /* FLEXIO Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN0_DBG_DIS_CM7_3:1; /* FLEXCAN0 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN1_DBG_DIS_CM7_3:1; /* FLEXCAN1 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN2_DBG_DIS_CM7_3:1; /* FLEXCAN2 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN3_DBG_DIS_CM7_3:1; /* FLEXCAN3 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN4_DBG_DIS_CM7_3:1; /* FLEXCAN4 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN5_DBG_DIS_CM7_3:1; /* FLEXCAN5 Debug Disable For Cortex-M7_3 */
    vuint32 SAI0_DBG_DIS_CM7_3:1;     /* SAI0 Debug Disable For Cortex-M7_3 */
    vuint32 SAI1_DBG_DIS_CM7_3:1;     /* SAI1 Debug Disable For Cortex-M7_3 */
  } B;
} DCM_GPR_DCMRWD19_tag;

typedef union DCM_GPR_DCMRWD20_union_tag { /* Read Write GPR On Destructive Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;              /* Reserved */
    vuint32 FLEXCAN6_DBG_DIS_CM7_3:1; /* FlexCAN6 Debug Disable For Cortex-M7_3 */
    vuint32 FLEXCAN7_DBG_DIS_CM7_3:1; /* FlexCAN7 Debug Disable For Cortex-M7_3 */
    vuint32 STM2_DBG_DIS_CM7_3:1;     /* STM2 Debug Disable For Cortex-M7_3 */
    vuint32 SWT2_DBG_DIS_CM7_3:1;     /* SWT2 Debug Disable For Cortex-M7_3 */
    vuint32 _unused_5:16;             /* Reserved */
    vuint32 SWT3_DBG_DIS_CM7_3:1;     /* SWT3 Debug Disable Cortex-M7_3 */
    vuint32 STM3_DBG_DIS_CM7_3:1;     /* STM3 Debug Disable Cortex-M7_3 */
    vuint32 PIT3_DBG_DIS_CM7_3:1;     /* PIT3 Debug Disable Cortex-M7_3 */
    vuint32 _unused_24:1;             /* Reserved */
    vuint32 FLEXCAN9_DBG_DIS_CM7_3:1; /* FlexCAN9 Debug Disable For Cortex-M7_3 */
    vuint32 _unused_26:6;             /* Reserved */
  } B;
} DCM_GPR_DCMRWD20_tag;

typedef union DCM_GPR_DCMRWF1_union_tag { /* Read Write GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 CAN_TIMESTAMP_SEL:1;    /* Select between EMAC and STM for CAN timestamping */
    vuint32 CAN_TIMESTAMP_EN:1;     /* Enables CAN timestamping feature for all flexcans. */
    vuint32 FCCU_SW_NCF0:1;         /* Control to initiate Software NCF to FCCU. */
    vuint32 FCCU_SW_NCF1:1;         /* Control to initiate Software NCF to FCCU. */
    vuint32 FCCU_SW_NCF2:1;         /* Control to initiate Software NCF to FCCU. */
    vuint32 FCCU_SW_NCF3:1;         /* Control to initiate Software NCF to FCCU. */
    vuint32 _unused_6:1;            /* Reserved */
    vuint32 RMII_MII_SEL:1;         /* Selects between MII and RMII mode of ethernet. */
    vuint32 _unused_8:5;            /* Reserved */
    vuint32 _unused_13:2;           /* Reserved */
    vuint32 _unused_15:1;           /* Reserved */
    vuint32 STANDBY_IO_CONFIG:1;    /* Controls the IO state in the standby mode. */
    vuint32 _unused_17:1;           /* Reserved */
    vuint32 _unused_18:2;           /* Reserved */
    vuint32 SUPPLY_MON_EN:1;        /* Enable the supply voltage monitoring by ADC. */
    vuint32 SUPPLY_MON_SEL:3;       /* Selects the source of voltage which is used by ADC for supply voltage monitoring. */
    vuint32 VSS_LV_ANMUX_EN:1;      /* Enable for VSS_LV divider for voltage measurement using supply voltage monitoring by ADC. */
    vuint32 VDD_HV_A_VLT_DVDR_EN:1; /* Enable for VDD_HV_A divider for voltage measurement using supply voltage monitoring by ADC. */
    vuint32 VDD_HV_B_VLT_DVDR_EN:1; /* Enable for VDD_HV_B divider for voltage measurement using supply voltage monitoring by ADC. */
    vuint32 VDD_1_5_VLT_DVDR_EN:1;  /* Enable for VDD1P5 divider for voltage measurement using supply voltage monitoring by ADC. */
    vuint32 _unused_28:3;           /* Reserved */
    vuint32 _unused_31:1;           /* Reserved */
  } B;
} DCM_GPR_DCMRWF1_tag;

typedef union DCM_GPR_DCMRWF2_union_tag { /* Read Write GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;               /* Reserved */
    vuint32 _unused_1:1;               /* Reserved */
    vuint32 _unused_2:1;               /* Reserved */
    vuint32 DCM_SCAN_BYP_STDBY_EXT:1;  /* Control to bypass the DCM scanning on standby exit. */
    vuint32 FIRC_TRIM_BYP_STDBY_EXT:1; /* Control to bypass the FIRC trimming on standby exit. */
    vuint32 PMC_TRIM_RGM_DCF_BYP_STDBY_EXT:1; /* Control to bypass the PMC trimming and RGM DCF loading on standby exit. */
    vuint32 SIRC_TRIM_BYP_STDBY_EXT:1; /* Controls the bypassing of SIRC trimming on standby exit. */
    vuint32 _unused_7:1;               /* Reserved */
    vuint32 PMOS_CTRL_GPIO_DATA:1;     /* Control to enable the Backdoor. */
    vuint32 _unused_9:2;               /* Reserved */
    vuint32 SAI_MCLK2_SEL:1;           /* Controls the SAI_MCLK2 clk source. */
    vuint32 SUPPLY2_MON_EN:1;          /* Enables supply voltage that ADC monitors to makes use of another ANAMUX. */
    vuint32 SUPPLY2_MON_SEL:3;         /* Selects the source of voltage that ADC uses for supply monitoring. */
    vuint32 HSE_GSKT_BYPASS:1;         /* Enables the HSE_B IAHB gasket behavior out of Standby mode. */
    vuint32 VIRT_WRAP_IPSYNC_BYPASS:1; /* Bypasses the VIRT_WRAPPER IPSYNC. */
    vuint32 _unused_18:1;              /* Reserved */
    vuint32 _unused_19:1;              /* Reserved */
    vuint32 _unused_20:1;              /* Reserved */
    vuint32 PGOOD_POLARITY:1;          /* Selects the PGOOD polarity. */
    vuint32 _unused_22:2;              /* Reserved */
    vuint32 PLL1_LOL_RST_EN:1;         /* Controls the functional reset or interrupt behavior of the PLL1 LOL event. */
    vuint32 WKPU0_SRC_SELECT:1;        /* Controls the source of WKPU[0]. */
    vuint32 WKPU14_SRC_SELECT:1;       /* Controls the source of WKPU[14]. */
    vuint32 WKPU15_SRC_SELECT:1;       /* Controls the source of WKPU[15]. */
    vuint32 WKPU18_SRC_SELECT:1;       /* Controls and specifies the source of WKPU[18]. */
    vuint32 WKPU27_SRC_SELECT:1;       /* Controls and specifies the source of WKPU[27]. */
    vuint32 WKPU45_SRC_SELECT:1;       /* Controls and specifies the source of WKPU[45]. */
    vuint32 WKPU8_SRC_SELECT:1;        /* Controls and specifies the source of WKPU[8]. */
  } B;
} DCM_GPR_DCMRWF2_tag;

typedef union DCM_GPR_DCMRWF3_union_tag { /* Read Write GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:13;            /* Reserved */
    vuint32 MAC_RX_CLK_MUX_BYPASS:1; /* Bypasses the MAC_RX_CLK mux MC_CGM_MUX7 and the RX_CLK arrives without MC_CGM_MUX7 to the MAC in case of external clock source. */
    vuint32 MAC_TX_CLK_MUX_BYPASS:1; /* Bypasses the MAC_TX_CLK mux MC_CGM_MUX8 and the TX_CLK arrives without MC_CGM_MUX8 to the MAC in case of external clock source. */
    vuint32 _unused_16:6;            /* Reserved */
    vuint32 _unused_22:2;            /* Reserved */
    vuint32 _unused_24:3;            /* Reserved */
    vuint32 _unused_27:1;            /* Reserved */
    vuint32 _unused_28:4;            /* Reserved */
  } B;
} DCM_GPR_DCMRWF3_tag;

typedef union DCM_GPR_DCMRWF4_union_tag { /* Read Write GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;                /* Reserved */
    vuint32 MUX_MODE_EN_ADC0_S8:1;      /* Selects the GPIO45 to drive adc0 standard channel 8th. */
    vuint32 MUX_MODE_EN_ADC0_S9:1;      /* Selects the GPIO46 to drive adc0 standard channel 9th. */
    vuint32 MUX_MODE_EN_ADC1_S14:1;     /* Selects the GPIO32 to drive adc1 standard channel 14th. */
    vuint32 MUX_MODE_EN_ADC1_S15:1;     /* Selects the GPIO33 to drive adc1 standard channel 15th. */
    vuint32 MUX_MODE_EN_ADC1_S22:1;     /* Selects the GPIO114 to drive adc1 standard channel 22nd. */
    vuint32 MUX_MODE_EN_ADC1_S23:1;     /* Selects the GPIO115 to drive adc1 standard channel 23rd. */
    vuint32 _unused_7:2;                /* Reserved */
    vuint32 MUX_MODE_EN_ADC2_S8:1;      /* Selects the GPIO45 to drive adc2 standard channel 8th. */
    vuint32 MUX_MODE_EN_ADC2_S9:1;      /* Selects the GPIO46 to drive adc2 standard channel 9th. */
    vuint32 _unused_11:2;               /* Reserved */
    vuint32 GLITCH_FIL_TRG_IN0_BYP:1;   /* Selects whether to BYPASS or filter out the pulse. */
    vuint32 GLITCH_FIL_TRG_IN1_BYP:1;   /* Selects whether to BYPASS or filter out the pulse. */
    vuint32 GLITCH_FIL_TRG_IN2_BYP:1;   /* Selects whether to BYPASS or filter out the pulse. */
    vuint32 GLITCH_FIL_TRG_IN3_BYP:1;   /* Selects whether to BYPASS or filter out the pulse. */
    vuint32 CM7_0_CPUWAIT:1;            /* Enables the configuration to place the Cortex-M7_0 core into CPU wait mode. */
    vuint32 CM7_1_CPUWAIT:1;            /* Enables the configuration to place the Cortex-M7_1 core into CPU wait mode. */
    vuint32 CM7_2_CPUWAIT:1;            /* Enables the configuration to place the Cortex-M7_2 core into CPU wait mode. */
    vuint32 CM7_3_CPUWAIT:1;            /* Enables the configuration to place the Cortex-M7_3 core into CPU wait mode. */
    vuint32 _unused_21:2;               /* Reserved */
    vuint32 EMAC_SB_END_CTRL:1;         /* EMAC Sideband Data Endianness Control */
    vuint32 EMAC2_CONF_SEL:2;           /* Selects between MII and RMII mode of ethernet. */
    vuint32 MAC_RMII_CLK_MUX_BYPASS:1;  /* Bypasses MAC_RMII_CLK mux MC_CGM_MUX8 and RMII_CLK arrives without MC_CGM_MUX8 to the EMAC in case of external clock source. */
    vuint32 MAC2_RMII_CLK_MUX_BYPASS:1; /* Bypasses MAC2_RMII_CLK mux MC_CGM_MUX16 and RMII_CLK arrives without MC_CGM_MUX16 to the EMAC2 in case of external clock source. */
    vuint32 _unused_28:1;               /* Reserved */
    vuint32 MAC2_RX_CLK_MUX_BYPASS:2;   /* Bypasses the MAC2_RX_CLK mux MC_CGM_MUX15 and the RX_CLK arrives without MC_CGM_MUX15 to the MAC2 in case of external clock source. */
    vuint32 MAC2_TX_CLK_MUX_BYPASS:1;   /* Bypasses the MAC2_TX_CLK mux MC_CGM_MUX8 and the TX_CLK arrives without MC_CGM_MUX8 to the MAC2 in case of external clock source. */
  } B;
} DCM_GPR_DCMRWF4_tag;

typedef union DCM_GPR_DCMRWF5_union_tag { /* Read Write GPR On Functional Reset Register */
  vuint32 R;
  struct {
    vuint32 BOOT_MODE:1;             /* Selects the type of Boot mode after exiting Standby mode. */
    vuint32 BOOT_ADDRESS:31;         /* Specifies the Cortex-M7_0 base address of the vector table to
                                        be used after exiting Standby mode (only to be considered in Fast Standby mode). */
  } B;
} DCM_GPR_DCMRWF5_tag;

typedef union DCM_GPR_DCMROPP1_union_tag { /* Read Only GPR On PMCPOR Reset */
  vuint32 R;
  struct {
    vuint32 POR_WDG_STAT0:1;  /* This bit captures the status of functional reset sequence process FUNC0 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT1:1;  /* This bit captures the status of functional reset sequence process FUNC1 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT2:1;  /* This bit captures the status of functional reset sequence process FUNC2 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT3:1;  /* This bit captures the status of functional reset sequence process FUNC3 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT4:1;  /* This bit captures the status of functional reset sequence process FUNC4 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT5:1;  /* This bit captures the status of functional reset sequence process FUNC5 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT6:1;  /* This bit captures the status of functional reset sequence process FUNC6 when POR_WDG overflows. */
    vuint32 _unused_7:1;      /* Reserved */
    vuint32 _unused_8:1;      /* Reserved */
    vuint32 _unused_9:1;      /* Reserved */
    vuint32 POR_WDG_STAT10:1; /* This bit captures the status of functional reset sequence process FUNC7 when POR_WDG overflows. */
    vuint32 POR_WDG_STAT11:1; /* This bit captures the status of functional reset sequence process FUNC7 when POR_WDG overflows. */
    vuint32 _unused_12:1;     /* Reserved */
    vuint32 _unused_13:1;     /* Reserved */
    vuint32 POR_WDG_STAT14:1; /* This bit captures the status of functional reset sequence process FUNC9 when POR_WDG overflows. */
    vuint32 _unused_15:1;     /* Reserved */
    vuint32 _unused_16:1;     /* Reserved */
    vuint32 POR_WDG_STAT17:1; /* This bit captures the status of functional reset sequence process FUNC10 when POR_WDG overflows. */
    vuint32 _unused_18:1;     /* Reserved */
    vuint32 _unused_19:1;     /* Reserved */
    vuint32 POR_WDG_STAT20:1; /* This bit captures the status of functional reset sequence process DEST0 when POR_WDG overflows. */
    vuint32 _unused_21:1;     /* Reserved */
    vuint32 _unused_22:1;     /* Reserved */
    vuint32 _unused_23:1;     /* Reserved */
    vuint32 _unused_24:1;     /* Reserved */
    vuint32 _unused_25:1;     /* Reserved */
    vuint32 _unused_26:1;     /* Reserved */
    vuint32 _unused_27:1;     /* Reserved */
    vuint32 _unused_28:1;     /* Reserved */
    vuint32 POR_WDG_STAT29:1; /* This bit captures the status of standby entry request initiated by MC_ME when POR_WDG overflows. */
    vuint32 POR_WDG_STAT30:1; /* This bit captures the status of standby exit acknowledgement by MC_PCU when POR_WDG overflows. */
    vuint32 POR_WDG_STAT31:1; /* This bit captures MC_RGM reset event (if occured) while the device is in STANDBY mode. */
  } B;
} DCM_GPR_DCMROPP1_tag;

typedef union DCM_GPR_DCMROPP2_union_tag { /* Read Only GPR On PMCPOR Reset */
  vuint32 R;
  struct {
    vuint32 POR_WDG_STAT32:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT33:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT34:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT35:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT36:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT37:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT38:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT39:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT40:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT41:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT42:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT43:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT44:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT45:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT46:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT47:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT48:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT49:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT50:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT51:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT52:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT53:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT54:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT55:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT56:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT57:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT58:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT59:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT60:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT61:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT62:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT63:1; /* This bit captures MC_RGM functional/external event status register when POR_WDG overflows. */
  } B;
} DCM_GPR_DCMROPP2_tag;

typedef union DCM_GPR_DCMROPP3_union_tag { /* Read Only GPR On PMCPOR Reset */
  vuint32 R;
  struct {
    vuint32 POR_WDG_STAT64:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT65:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT66:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT67:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT68:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT69:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT70:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT71:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT72:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT73:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT74:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT75:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT76:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT77:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT78:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT79:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT80:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT81:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT82:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT83:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT84:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT85:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT86:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT87:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT88:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT89:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT90:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT91:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT92:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT93:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT94:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
    vuint32 POR_WDG_STAT95:1; /* This bit captures MC_RGM destructive event status register when POR_WDG overflows. */
  } B;
} DCM_GPR_DCMROPP3_tag;

typedef union DCM_GPR_DCMROPP4_union_tag { /* Read Only GPR On PMCPOR Reset */
  vuint32 R;
  struct {
    vuint32 POR_WDG_STAT96:1;        /* This bit captures POR_WDG reset event if POR_WDG initiates a POR sequence. */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} DCM_GPR_DCMROPP4_tag;

struct DCM_GPR_tag {
  uint8 DCM_GPR_reserved0[512];
  DCM_GPR_DCMROD1_tag DCMROD1;         /* Read Only GPR On Destructive Reset Register */
  uint8 DCM_GPR_reserved1[4];
  DCM_GPR_DCMROD3_tag DCMROD3;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD4_tag DCMROD4;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD5_tag DCMROD5;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD6_tag DCMROD6;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD7_tag DCMROD7;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD8_tag DCMROD8;         /* Read Only GPR On Destructive Reset Register */
  DCM_GPR_DCMROD9_tag DCMROD9;         /* Read Only GPR On Destructive Reset Register */
  uint8 DCM_GPR_reserved2[220];
  DCM_GPR_DCMROF1_tag DCMROF1;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF2_tag DCMROF2;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF3_tag DCMROF3;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF4_tag DCMROF4;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF5_tag DCMROF5;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF6_tag DCMROF6;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF7_tag DCMROF7;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF8_tag DCMROF8;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF9_tag DCMROF9;         /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF10_tag DCMROF10;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF11_tag DCMROF11;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF12_tag DCMROF12;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF13_tag DCMROF13;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF14_tag DCMROF14;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF15_tag DCMROF15;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF16_tag DCMROF16;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF17_tag DCMROF17;       /* Read Only GPR On Functional Reset Register */
  uint8 DCM_GPR_reserved3[4];
  DCM_GPR_DCMROF19_tag DCMROF19;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF20_tag DCMROF20;       /* Read Only GPR On Functional Reset Register */
  DCM_GPR_DCMROF21_tag DCMROF21;       /* Read Only GPR On Functional Reset Register */
  uint8 DCM_GPR_reserved4[172];
  DCM_GPR_DCMRWP1_tag DCMRWP1;         /* Read Write GPR On Power On Reset Register */
  uint8 DCM_GPR_reserved5[4];
  DCM_GPR_DCMRWP3_tag DCMRWP3;         /* Read Write GPR On Power On Reset Register */
  uint8 DCM_GPR_reserved6[248];
  DCM_GPR_DCMRWD2_tag DCMRWD2;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD3_tag DCMRWD3;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD4_tag DCMRWD4;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD5_tag DCMRWD5;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD6_tag DCMRWD6;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD7_tag DCMRWD7;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD8_tag DCMRWD8;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD9_tag DCMRWD9;         /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD10_tag DCMRWD10;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD11_tag DCMRWD11;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD12_tag DCMRWD12;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD13_tag DCMRWD13;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD14_tag DCMRWD14;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD15_tag DCMRWD15;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD16_tag DCMRWD16;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD17_tag DCMRWD17;       /* Read Write GPR On Destructive Reset Register */
  uint8 DCM_GPR_reserved7[4];
  DCM_GPR_DCMRWD19_tag DCMRWD19;       /* Read Write GPR On Destructive Reset Register */
  DCM_GPR_DCMRWD20_tag DCMRWD20;       /* Read Write GPR On Destructive Reset Register */
  uint8 DCM_GPR_reserved8[176];
  DCM_GPR_DCMRWF1_tag DCMRWF1;         /* Read Write GPR On Functional Reset Register */
  DCM_GPR_DCMRWF2_tag DCMRWF2;         /* Read Write GPR On Functional Reset Register */
  DCM_GPR_DCMRWF3_tag DCMRWF3;         /* Read Write GPR On Functional Reset Register */
  DCM_GPR_DCMRWF4_tag DCMRWF4;         /* Read Write GPR On Functional Reset Register */
  DCM_GPR_DCMRWF5_tag DCMRWF5;         /* Read Write GPR On Functional Reset Register */
  uint8 DCM_GPR_reserved9[236];
  DCM_GPR_DCMROPP1_tag DCMROPP1;       /* Read Only GPR On PMCPOR Reset */
  DCM_GPR_DCMROPP2_tag DCMROPP2;       /* Read Only GPR On PMCPOR Reset */
  DCM_GPR_DCMROPP3_tag DCMROPP3;       /* Read Only GPR On PMCPOR Reset */
  DCM_GPR_DCMROPP4_tag DCMROPP4;       /* Read Only GPR On PMCPOR Reset */
};


/* ============================================================================
   =============================== Module: XBIC ===============================
   ============================================================================
   * @usage: eMcem
*/

typedef union XBIC_MCR_union_tag {     /* XBIC Module Control */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 ME7:1;
    vuint32 ME6:1;
    vuint32 ME5:1;
    vuint32 ME4:1;
    vuint32 ME3:1;
    vuint32 ME2:1;
    vuint32 ME1:1;
    vuint32 ME0:1;
    vuint32 SE7:1;
    vuint32 SE6:1;
    vuint32 SE5:1;
    vuint32 SE4:1;
    vuint32 SE3:1;
    vuint32 SE2:1;
    vuint32 SE1:1;
    vuint32 SE0:1;
  } B;
} XBIC_MCR_tag;

typedef union XBIC_EIR_union_tag {     /* XBIC Error Injection */
  vuint32 R;
  struct {
    vuint32 SYN:8;                   /* Syndrome */
    vuint32 MST:4;                   /* Target Master ID */
    vuint32 SLV:3;                   /* Target Slave Port */
    vuint32 _unused_15:16;           /* Reserved */
    vuint32 EIE:1;
  } B;
} XBIC_EIR_tag;

typedef union XBIC_ESR_union_tag {     /* XBIC Error Status */
  vuint32 R;
  struct {
    vuint32 SYN:8;                   /* Syndrome */
    vuint32 MST:4;                   /* Master ID */
    vuint32 SLV:3;                   /* Slave Port */
    vuint32 DPME7:1;
    vuint32 DPME6:1;
    vuint32 DPME5:1;
    vuint32 DPME4:1;
    vuint32 DPME3:1;
    vuint32 DPME2:1;
    vuint32 DPME1:1;
    vuint32 DPME0:1;
    vuint32 DPSE7:1;
    vuint32 DPSE6:1;
    vuint32 DPSE5:1;
    vuint32 DPSE4:1;
    vuint32 DPSE3:1;
    vuint32 DPSE2:1;
    vuint32 DPSE1:1;
    vuint32 DPSE0:1;
    vuint32 VLD:1;
  } B;
} XBIC_ESR_tag;

typedef union XBIC_EAR_union_tag {     /* XBIC Error Address */
  vuint32 R;
  struct {
    vuint32 ADDR:32;                 /* Error Address */
  } B;
} XBIC_EAR_tag;

struct XBIC_tag {
  XBIC_MCR_tag MCR;                    /* XBIC Module Control */
  XBIC_EIR_tag EIR;                    /* XBIC Error Injection */
  XBIC_ESR_tag ESR;                    /* XBIC Error Status */
  XBIC_EAR_tag EAR;                    /* XBIC Error Address */
};


/* ============================================================================
   =============================== Module: ERM ================================
   ============================================================================ */

typedef union ERM_CR0_union_tag {      /* ERM Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;             /* Reserved */
    vuint32 ENCIE7:1;                /* ENCIE7 */
    vuint32 ESCIE7:1;                /* ESCIE7 */
    vuint32 _unused_4:2;             /* Reserved */
    vuint32 ENCIE6:1;                /* ENCIE6 */
    vuint32 ESCIE6:1;                /* ESCIE6 */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 ENCIE5:1;                /* ENCIE5 */
    vuint32 ESCIE5:1;                /* ESCIE5 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 ENCIE4:1;                /* ENCIE4 */
    vuint32 ESCIE4:1;                /* ESCIE4 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 ENCIE3:1;                /* ENCIE3 */
    vuint32 ESCIE3:1;                /* ESCIE3 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 ENCIE2:1;                /* ENCIE2 */
    vuint32 ESCIE2:1;                /* ESCIE2 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 ENCIE1:1;                /* ENCIE1 */
    vuint32 ESCIE1:1;                /* ESCIE1 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 ENCIE0:1;                /* ENCIE0 */
    vuint32 ESCIE0:1;                /* ESCIE0 */
  } B;
} ERM_CR0_tag;

typedef union ERM_CR1_union_tag {      /* ERM Configuration Register 1 */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;             /* Reserved */
    vuint32 ENCIE15:1;               /* ENCIE15 */
    vuint32 ESCIE15:1;               /* ESCIE15 */
    vuint32 _unused_4:2;             /* Reserved */
    vuint32 ENCIE14:1;               /* ENCIE14 */
    vuint32 ESCIE14:1;               /* ESCIE14 */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 ENCIE13:1;               /* ENCIE13 */
    vuint32 ESCIE13:1;               /* ESCIE13 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 ENCIE12:1;               /* ENCIE12 */
    vuint32 ESCIE12:1;               /* ESCIE12 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 ENCIE11:1;               /* ENCIE11 */
    vuint32 ESCIE11:1;               /* ESCIE11 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 ENCIE10:1;               /* ENCIE10 */
    vuint32 ESCIE10:1;               /* ESCIE10 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 ENCIE9:1;                /* ENCIE9 */
    vuint32 ESCIE9:1;                /* ESCIE9 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 ENCIE8:1;                /* ENCIE8 */
    vuint32 ESCIE8:1;                /* ESCIE8 */
  } B;
} ERM_CR1_tag;

typedef union ERM_CR2_union_tag {      /* ERM Configuration Register 2 */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;             /* Reserved */
    vuint32 _unused_2:2;             /* Reserved */
    vuint32 _unused_4:2;             /* Reserved */
    vuint32 _unused_6:2;             /* Reserved */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 ENCIE21:1;               /* ENCIE21 */
    vuint32 ESCIE21:1;               /* ESCIE21 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 ENCIE20:1;               /* ENCIE20 */
    vuint32 ESCIE20:1;               /* ESCIE20 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 ENCIE19:1;               /* ENCIE19 */
    vuint32 ESCIE19:1;               /* ESCIE19 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 ENCIE18:1;               /* ENCIE18 */
    vuint32 ESCIE18:1;               /* ESCIE18 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 ENCIE17:1;               /* ENCIE17 */
    vuint32 ESCIE17:1;               /* ESCIE17 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 ENCIE16:1;               /* ENCIE16 */
    vuint32 ESCIE16:1;               /* ESCIE16 */
  } B;
} ERM_CR2_tag;

typedef union ERM_SR0_union_tag {      /* ERM Status Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;             /* Reserved */
    vuint32 NCE7:1;                  /* NCE7 */
    vuint32 SBC7:1;                  /* SBC7 */
    vuint32 _unused_4:2;             /* Reserved */
    vuint32 NCE6:1;                  /* NCE6 */
    vuint32 SBC6:1;                  /* SBC6 */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 NCE5:1;                  /* NCE5 */
    vuint32 SBC5:1;                  /* SBC5 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 NCE4:1;                  /* NCE4 */
    vuint32 SBC4:1;                  /* SBC4 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 NCE3:1;                  /* NCE3 */
    vuint32 SBC3:1;                  /* SBC3 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 NCE2:1;                  /* NCE2 */
    vuint32 SBC2:1;                  /* SBC2 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 NCE1:1;                  /* NCE1 */
    vuint32 SBC1:1;                  /* SBC1 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 NCE0:1;                  /* NCE0 */
    vuint32 SBC0:1;                  /* SBC0 */
  } B;
} ERM_SR0_tag;

typedef union ERM_SR1_union_tag {      /* ERM Status Register 1 */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;             /* Reserved */
    vuint32 NCE15:1;                 /* NCE15 */
    vuint32 SBC15:1;                 /* SBC15 */
    vuint32 _unused_4:2;             /* Reserved */
    vuint32 NCE14:1;                 /* NCE14 */
    vuint32 SBC14:1;                 /* SBC14 */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 NCE13:1;                 /* NCE13 */
    vuint32 SBC13:1;                 /* SBC13 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 NCE12:1;                 /* NCE12 */
    vuint32 SBC12:1;                 /* SBC12 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 NCE11:1;                 /* NCE11 */
    vuint32 SBC11:1;                 /* SBC11 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 NCE10:1;                 /* NCE10 */
    vuint32 SBC10:1;                 /* SBC10 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 NCE9:1;                  /* NCE9 */
    vuint32 SBC9:1;                  /* SBC9 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 NCE8:1;                  /* NCE8 */
    vuint32 SBC8:1;                  /* SBC8 */
  } B;
} ERM_SR1_tag;

typedef union ERM_SR2_union_tag {      /* ERM Status Register 2 */
  vuint32 R;
  struct {
    vuint32 _unused_0:4;             /* Reserved */
    vuint32 _unused_4:4;             /* Reserved */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 NCE21:1;                 /* NCE21 */
    vuint32 SBC21:1;                 /* SBC21 */
    vuint32 _unused_12:2;            /* Reserved */
    vuint32 NCE20:1;                 /* NCE20 */
    vuint32 SBC20:1;                 /* SBC20 */
    vuint32 _unused_16:2;            /* Reserved */
    vuint32 NCE19:1;                 /* NCE19 */
    vuint32 SBC19:1;                 /* SBC19 */
    vuint32 _unused_20:2;            /* Reserved */
    vuint32 NCE18:1;                 /* NCE18 */
    vuint32 SBC18:1;                 /* SBC18 */
    vuint32 _unused_24:2;            /* Reserved */
    vuint32 NCE17:1;                 /* NCE17 */
    vuint32 SBC17:1;                 /* SBC17 */
    vuint32 _unused_28:2;            /* Reserved */
    vuint32 NCE16:1;                 /* NCE16 */
    vuint32 SBC16:1;                 /* SBC16 */
  } B;
} ERM_SR2_tag;

typedef union ERM_EAR0_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR0_tag;

typedef union ERM_SYN0_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN0_tag;

typedef union ERM_CORR_ERR_CNT0_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT0_tag;

typedef union ERM_EAR1_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR1_tag;

typedef union ERM_SYN1_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN1_tag;

typedef union ERM_CORR_ERR_CNT1_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT1_tag;

typedef union ERM_EAR2_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR2_tag;

typedef union ERM_SYN2_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN2_tag;

typedef union ERM_CORR_ERR_CNT2_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT2_tag;

typedef union ERM_EAR3_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR3_tag;

typedef union ERM_SYN3_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN3_tag;

typedef union ERM_CORR_ERR_CNT3_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT3_tag;

typedef union ERM_EAR4_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR4_tag;

typedef union ERM_SYN4_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN4_tag;

typedef union ERM_CORR_ERR_CNT4_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT4_tag;

typedef union ERM_EAR5_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR5_tag;

typedef union ERM_SYN5_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN5_tag;

typedef union ERM_CORR_ERR_CNT5_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT5_tag;

typedef union ERM_EAR6_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR6_tag;

typedef union ERM_SYN6_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN6_tag;

typedef union ERM_CORR_ERR_CNT6_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT6_tag;

typedef union ERM_EAR7_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR7_tag;

typedef union ERM_SYN7_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN7_tag;

typedef union ERM_CORR_ERR_CNT7_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT7_tag;

typedef union ERM_EAR8_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR8_tag;

typedef union ERM_SYN8_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN8_tag;

typedef union ERM_CORR_ERR_CNT8_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT8_tag;

typedef union ERM_EAR9_union_tag {     /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR9_tag;

typedef union ERM_SYN9_union_tag {     /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN9_tag;

typedef union ERM_CORR_ERR_CNT9_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT9_tag;

typedef union ERM_EAR10_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR10_tag;

typedef union ERM_SYN10_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN10_tag;

typedef union ERM_CORR_ERR_CNT10_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT10_tag;

typedef union ERM_EAR11_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR11_tag;

typedef union ERM_SYN11_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN11_tag;

typedef union ERM_CORR_ERR_CNT11_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT11_tag;

typedef union ERM_EAR12_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR12_tag;

typedef union ERM_SYN12_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN12_tag;

typedef union ERM_CORR_ERR_CNT12_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT12_tag;

typedef union ERM_EAR13_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR13_tag;

typedef union ERM_SYN13_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN13_tag;

typedef union ERM_CORR_ERR_CNT13_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT13_tag;

typedef union ERM_EAR14_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR14_tag;

typedef union ERM_SYN14_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN14_tag;

typedef union ERM_CORR_ERR_CNT14_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT14_tag;

typedef union ERM_EAR15_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR15_tag;

typedef union ERM_SYN15_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN15_tag;

typedef union ERM_CORR_ERR_CNT15_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT15_tag;

typedef union ERM_EAR16_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR16_tag;

typedef union ERM_SYN16_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN16_tag;

typedef union ERM_CORR_ERR_CNT16_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT16_tag;

typedef union ERM_EAR17_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR17_tag;

typedef union ERM_SYN17_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN17_tag;

typedef union ERM_CORR_ERR_CNT17_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT17_tag;

typedef union ERM_EAR18_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR18_tag;

typedef union ERM_SYN18_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN18_tag;

typedef union ERM_CORR_ERR_CNT18_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT18_tag;

typedef union ERM_EAR19_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR19_tag;

typedef union ERM_SYN19_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN19_tag;

typedef union ERM_CORR_ERR_CNT19_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT19_tag;

typedef union ERM_EAR20_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR20_tag;

typedef union ERM_SYN20_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN20_tag;

typedef union ERM_CORR_ERR_CNT20_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT20_tag;

typedef union ERM_EAR21_union_tag {    /* ERM Memory n Error Address Register */
  vuint32 R;
  struct {
    vuint32 EAR:32;                  /* EAR */
  } B;
} ERM_EAR21_tag;

typedef union ERM_SYN21_union_tag {    /* ERM Memory n Syndrome Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:24;            /* Reserved */
    vuint32 SYNDROME:8;              /* SYNDROME */
  } B;
} ERM_SYN21_tag;

typedef union ERM_CORR_ERR_CNT21_union_tag { /* ERM Memory n Correctable Error Count Register */
  vuint32 R;
  struct {
    vuint32 COUNT:8;                 /* Memory n Correctable Error Count */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} ERM_CORR_ERR_CNT21_tag;

struct ERM_tag {
  ERM_CR0_tag CR0;                        /* ERM Configuration Register 0 */
  ERM_CR1_tag CR1;                        /* ERM Configuration Register 1 */
  ERM_CR2_tag CR2;                        /* ERM Configuration Register 2 */
  uint8 ERM_reserved0[4];
  ERM_SR0_tag SR0;                        /* ERM Status Register 0 */
  ERM_SR1_tag SR1;                        /* ERM Status Register 1 */
  ERM_SR2_tag SR2;                        /* ERM Status Register 2 */
  uint8 ERM_reserved1[228];
  ERM_EAR0_tag EAR0;                      /* ERM Memory n Error Address Register */
  ERM_SYN0_tag SYN0;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT0_tag CORR_ERR_CNT0;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved2[4];
  ERM_EAR1_tag EAR1;                      /* ERM Memory n Error Address Register */
  ERM_SYN1_tag SYN1;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT1_tag CORR_ERR_CNT1;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved3[4];
  ERM_EAR2_tag EAR2;                      /* ERM Memory n Error Address Register */
  ERM_SYN2_tag SYN2;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT2_tag CORR_ERR_CNT2;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved4[4];
  ERM_EAR3_tag EAR3;                      /* ERM Memory n Error Address Register */
  ERM_SYN3_tag SYN3;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT3_tag CORR_ERR_CNT3;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved5[4];
  ERM_EAR4_tag EAR4;                      /* ERM Memory n Error Address Register */
  ERM_SYN4_tag SYN4;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT4_tag CORR_ERR_CNT4;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved6[4];
  ERM_EAR5_tag EAR5;                      /* ERM Memory n Error Address Register */
  ERM_SYN5_tag SYN5;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT5_tag CORR_ERR_CNT5;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved7[4];
  ERM_EAR6_tag EAR6;                      /* ERM Memory n Error Address Register */
  ERM_SYN6_tag SYN6;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT6_tag CORR_ERR_CNT6;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved8[4];
  ERM_EAR7_tag EAR7;                      /* ERM Memory n Error Address Register */
  ERM_SYN7_tag SYN7;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT7_tag CORR_ERR_CNT7;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved9[4];
  ERM_EAR8_tag EAR8;                      /* ERM Memory n Error Address Register */
  ERM_SYN8_tag SYN8;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT8_tag CORR_ERR_CNT8;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved10[4];
  ERM_EAR9_tag EAR9;                      /* ERM Memory n Error Address Register */
  ERM_SYN9_tag SYN9;                      /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT9_tag CORR_ERR_CNT9;    /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved11[4];
  ERM_EAR10_tag EAR10;                    /* ERM Memory n Error Address Register */
  ERM_SYN10_tag SYN10;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT10_tag CORR_ERR_CNT10;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved12[4];
  ERM_EAR11_tag EAR11;                    /* ERM Memory n Error Address Register */
  ERM_SYN11_tag SYN11;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT11_tag CORR_ERR_CNT11;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved13[4];
  ERM_EAR12_tag EAR12;                    /* ERM Memory n Error Address Register */
  ERM_SYN12_tag SYN12;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT12_tag CORR_ERR_CNT12;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved14[4];
  ERM_EAR13_tag EAR13;                    /* ERM Memory n Error Address Register */
  ERM_SYN13_tag SYN13;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT13_tag CORR_ERR_CNT13;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved15[4];
  ERM_EAR14_tag EAR14;                    /* ERM Memory n Error Address Register */
  ERM_SYN14_tag SYN14;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT14_tag CORR_ERR_CNT14;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved16[4];
  ERM_EAR15_tag EAR15;                    /* ERM Memory n Error Address Register */
  ERM_SYN15_tag SYN15;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT15_tag CORR_ERR_CNT15;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved17[4];
  ERM_EAR16_tag EAR16;                    /* ERM Memory n Error Address Register */
  ERM_SYN16_tag SYN16;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT16_tag CORR_ERR_CNT16;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved18[4];
  ERM_EAR17_tag EAR17;                    /* ERM Memory n Error Address Register */
  ERM_SYN17_tag SYN17;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT17_tag CORR_ERR_CNT17;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved19[4];
  ERM_EAR18_tag EAR18;                    /* ERM Memory n Error Address Register */
  ERM_SYN18_tag SYN18;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT18_tag CORR_ERR_CNT18;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved20[4];
  ERM_EAR19_tag EAR19;                    /* ERM Memory n Error Address Register */
  ERM_SYN19_tag SYN19;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT19_tag CORR_ERR_CNT19;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved21[4];
  ERM_EAR20_tag EAR20;                    /* ERM Memory n Error Address Register */
  ERM_SYN20_tag SYN20;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT20_tag CORR_ERR_CNT20;  /* ERM Memory n Correctable Error Count Register */
  uint8 ERM_reserved22[4];
  ERM_EAR21_tag EAR21;                    /* ERM Memory n Error Address Register */
  ERM_SYN21_tag SYN21;                    /* ERM Memory n Syndrome Register */
  ERM_CORR_ERR_CNT21_tag CORR_ERR_CNT21;  /* ERM Memory n Correctable Error Count Register */
};


/* ============================================================================
   =============================== Module: MSCM ===============================
   ============================================================================ */

typedef union MSCM_CPXTYPE_union_tag { /* Processor x Type Register */
  vuint32 R;
  struct {
    vuint32 PERSONALITY:32;          /* Personality of CPx */
  } B;
} MSCM_CPXTYPE_tag;

typedef union MSCM_CPXNUM_union_tag {  /* Processor x Number Register */
  vuint32 R;
  struct {
    vuint32 CPN:2;                   /* Processor number */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_CPXNUM_tag;

typedef union MSCM_CPXREV_union_tag {  /* Processor x Revision Register */
  vuint32 R;
  struct {
    vuint32 RYPZ:8;                  /* Processor revision */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} MSCM_CPXREV_tag;

typedef union MSCM_CPXCFG0_union_tag { /* Processor x Configuration 0 Register */
  vuint32 R;
  struct {
    vuint32 DCWY:8;                  /* Level 1 data cache ways */
    vuint32 DCSZ:8;                  /* Level 1 data cache size */
    vuint32 ICWY:8;                  /* Level 1 instruction cache ways */
    vuint32 ICSZ:8;                  /* Level 1 instruction cache size */
  } B;
} MSCM_CPXCFG0_tag;

typedef union MSCM_CPXCFG1_union_tag { /* Processor x Configuration 1 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 L2WY:8;                  /* Level 2 cache ways */
    vuint32 L2SZ:8;                  /* Level 2 cache size */
  } B;
} MSCM_CPXCFG1_tag;

typedef union MSCM_CPXCFG2_union_tag { /* Processor x Configuration 2 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 ITCMSZ:8;                /* Instruction tightly-coupled memory size */
    vuint32 DTCMSZ:8;                /* Tightly-coupled data memory size */
  } B;
} MSCM_CPXCFG2_tag;

typedef union MSCM_CPXCFG3_union_tag { /* Processor x Configuration 3 Register */
  vuint32 R;
  struct {
    vuint32 FPU:1;                   /* Floating point unit */
    vuint32 SIMD:1;                  /* SIMD / NEON instruction support */
    vuint32 MMU:1;                   /* Memory management unit */
    vuint32 CMP:1;                   /* Core memory protection unit */
    vuint32 CPY:1;                   /* Cryptography */
    vuint32 _unused_5:27;            /* Reserved */
  } B;
} MSCM_CPXCFG3_tag;

typedef union MSCM_CP0TYPE_union_tag { /* Processor 0 Type Register */
  vuint32 R;
  struct {
    vuint32 PERSONALITY:32;          /* PERSONALITY */
  } B;
} MSCM_CP0TYPE_tag;

typedef union MSCM_CP0NUM_union_tag {  /* Processor 0 Number Register */
  vuint32 R;
  struct {
    vuint32 CPN:2;                   /* Processor number */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_CP0NUM_tag;

typedef union MSCM_CP0REV_union_tag {  /* Processor 0 Count Register */
  vuint32 R;
  struct {
    vuint32 RYPZ:8;                  /* Processor revision */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} MSCM_CP0REV_tag;

typedef union MSCM_CP0CFG0_union_tag { /* Processor 0 Configuration 0 Register */
  vuint32 R;
  struct {
    vuint32 DCWY:8;                  /* Level 1 data cache ways */
    vuint32 DCSZ:8;                  /* Level 1 data cache size */
    vuint32 ICWY:8;                  /* Level 1 instruction cache ways */
    vuint32 ICSZ:8;                  /* Level 1 instruction cache size */
  } B;
} MSCM_CP0CFG0_tag;

typedef union MSCM_CP0CFG1_union_tag { /* Processor 0 Configuration 1 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 L2WY:8;                  /* Level 2 cache ways */
    vuint32 L2SZ:8;                  /* Level 2 cache size */
  } B;
} MSCM_CP0CFG1_tag;

typedef union MSCM_CP0CFG2_union_tag { /* Processor 0 Configuration 2 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 ITCMSZ:8;                /* Instruction tightly-coupled memory size */
    vuint32 DTCMSZ:8;                /* Tightly-coupled data memory size */
  } B;
} MSCM_CP0CFG2_tag;

typedef union MSCM_CP0CFG3_union_tag { /* Processor 0 Configuration 3 Register */
  vuint32 R;
  struct {
    vuint32 FPU:1;                   /* Floating point unit */
    vuint32 SIMD:1;                  /* SIMD / NEON instruction support */
    vuint32 MMU:1;                   /* Memory management unit */
    vuint32 CMP:1;                   /* Core memory protection unit */
    vuint32 CPY:1;                   /* Cryptography */
    vuint32 _unused_5:27;            /* Reserved */
  } B;
} MSCM_CP0CFG3_tag;

typedef union MSCM_CP1TYPE_union_tag { /* Processor 1 Type Register */
  vuint32 R;
  struct {
    vuint32 PERSONALITY:32;          /* PERSONALITY */
  } B;
} MSCM_CP1TYPE_tag;

typedef union MSCM_CP1NUM_union_tag {  /* Processor 1 Number Register */
  vuint32 R;
  struct {
    vuint32 CPN:2;                   /* Processor number */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_CP1NUM_tag;

typedef union MSCM_CP1REV_union_tag {  /* Processor 1 Count Register */
  vuint32 R;
  struct {
    vuint32 RYPZ:8;                  /* Processor revision */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} MSCM_CP1REV_tag;

typedef union MSCM_CP1CFG0_union_tag { /* Processor 1 Configuration 0 Register */
  vuint32 R;
  struct {
    vuint32 DCWY:8;                  /* Level 1 data cache ways */
    vuint32 DCSZ:8;                  /* Level 1 data cache size */
    vuint32 ICWY:8;                  /* Level 1 instruction cache ways */
    vuint32 ICSZ:8;                  /* Level 1 instruction cache size */
  } B;
} MSCM_CP1CFG0_tag;

typedef union MSCM_CP1CFG1_union_tag { /* Processor 1 Configuration 1 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 L2WY:8;                  /* Level 2 cache ways */
    vuint32 L2SZ:8;                  /* Level 2 cache size */
  } B;
} MSCM_CP1CFG1_tag;

typedef union MSCM_CP1CFG2_union_tag { /* Processor 1 Configuration 2 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;            /* Reserved */
    vuint32 ITCMSZ:8;                /* Instruction tightly-coupled memory size */
    vuint32 DTCMSZ:8;                /* Tightly-coupled data memory size */
  } B;
} MSCM_CP1CFG2_tag;

typedef union MSCM_CP1CFG3_union_tag { /* Processor 1 Configuration 3 Register */
  vuint32 R;
  struct {
    vuint32 FPU:1;                   /* Floating point unit */
    vuint32 SIMD:1;                  /* SIMD / NEON instruction support */
    vuint32 MMU:1;                   /* Memory management unit */
    vuint32 CMP:1;                   /* Core memory protection unit */
    vuint32 CPY:1;                   /* Cryptography */
    vuint32 _unused_5:27;            /* Reserved */
  } B;
} MSCM_CP1CFG3_tag;

typedef union MSCM_IRCP0ISR0_union_tag { /* Interrupt Router CP0 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP0ISR0_tag;

typedef union MSCM_IRCP0IGR0_union_tag { /* Interrupt Router CP0 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP0IGR0_tag;

typedef union MSCM_IRCP0ISR1_union_tag { /* Interrupt Router CP0 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP0ISR1_tag;

typedef union MSCM_IRCP0IGR1_union_tag { /* Interrupt Router CP0 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP0IGR1_tag;

typedef union MSCM_IRCP0ISR2_union_tag { /* Interrupt Router CP0 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP0ISR2_tag;

typedef union MSCM_IRCP0IGR2_union_tag { /* Interrupt Router CP0 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP0IGR2_tag;

typedef union MSCM_IRCP0ISR3_union_tag { /* Interrupt Router CP0 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP0ISR3_tag;

typedef union MSCM_IRCP0IGR3_union_tag { /* Interrupt Router CP0 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP0IGR3_tag;

typedef union MSCM_IRCP1ISR0_union_tag { /* Interrupt Router CP1 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP1ISR0_tag;

typedef union MSCM_IRCP1IGR0_union_tag { /* Interrupt Router CP1 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP1IGR0_tag;

typedef union MSCM_IRCP1ISR1_union_tag { /* Interrupt Router CP1 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP1ISR1_tag;

typedef union MSCM_IRCP1IGR1_union_tag { /* Interrupt Router CP1 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP1IGR1_tag;

typedef union MSCM_IRCP1ISR2_union_tag { /* Interrupt Router CP1 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP1ISR2_tag;

typedef union MSCM_IRCP1IGR2_union_tag { /* Interrupt Router CP1 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP1IGR2_tag;

typedef union MSCM_IRCP1ISR3_union_tag { /* Interrupt Router CP1 Interrupt Status Register */
  vuint32 R;
  struct {
    vuint32 CP0_INT:1;               /* CP0-to-CPn interrupt */
    vuint32 CP1_INT:1;               /* CP1-to-CPn interrupt */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MSCM_IRCP1ISR3_tag;

typedef union MSCM_IRCP1IGR3_union_tag { /* Interrupt Router CP1 Interrupt Generation Register */
  vuint32 R;
  struct {
    vuint32 INT_EN:1;                /* Interrupt enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} MSCM_IRCP1IGR3_tag;

typedef union MSCM_IRCPCFG_union_tag { /* Interrupt Router Configuration Register */
  vuint32 R;
  struct {
    vuint32 CP0_TR:1;                /* CP0 as trusted core */
    vuint32 CP1_TR:1;                /* CP1 as trusted core */
    vuint32 _unused_2:29;            /* Reserved */
    vuint32 LOCK:1;                  /* Lock */
  } B;
} MSCM_IRCPCFG_tag;

typedef union MSCM_ENEDC_union_tag {   /* Enable Interconnect Error Detection Register */
  vuint32 R;
  struct {
    vuint32 CM7_0_AHBM:1;            /* Enable read data check CM7_0_AHBM */
    vuint32 CM7_0_AHBP:1;            /* Enable read data check CM7_0_AHBP */
    vuint32 EDMAf:1;                 /* Enable read data check eDMA */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 HSE:1;                   /* Enable read data check HSE */
    vuint32 ENET:1;                  /* Enable read data check ENET */
    vuint32 CM7_1_AHBM:1;            /* Enable read data check CM7_1_AHBM */
    vuint32 CM7_1_AHBP:1;            /* Enable read data check CM7_1_AHBP */
    vuint32 TCM:1;                   /* Enable read data check TCM */
    vuint32 P_FLASH_PORT0:1;         /* Enable address check P_FLASH_PORT0 */
    vuint32 P_FLASH_PORT1:1;         /* Enable address check P_FLASH_PORT1 */
    vuint32 P_FLASH_PORT2:1;         /* Enable address check P_FLASH_PORT2 */
    vuint32 EN_PRAM0:1;              /* Enable write data check PRAM0 */
    vuint32 PRAM0:1;                 /* Enable address check PRAM0 */
    vuint32 EN_PRAM1:1;              /* Enable write data check PRAM1 */
    vuint32 EN_ADD_PRAM1:1;          /* Enable address check PRAM1 */
    vuint32 EN_TCM:1;                /* Enable write data check TCM */
    vuint32 ADD_TCM:1;               /* Enable address check TCM */
    vuint32 _unused_18:1;            /* Reserved */
    vuint32 EN_ADD_QSPI:1;           /* Enable address check QSPI */
    vuint32 EN_AIPS0:1;              /* Enable write data check AIPS0 */
    vuint32 EN_ADD_AIPS0:1;          /* Enable address check AIPS0 */
    vuint32 EN_AIPS1:1;              /* Enable write data check AIPS1 */
    vuint32 EN_ADD_AIPS1:1;          /* Enable address check AIPS1 */
    vuint32 AIPS2:1;                 /* Enable write data check AIPS2 */
    vuint32 ADD_AIPS2:1;             /* Enable address check AIPS2 */
    vuint32 CM7_0_TCM:1;             /* Enable write data check CM7_0_TCM */
    vuint32 ADD_CM7_0_TCM:1;         /* Enable address check CM7_0_TCM */
    vuint32 CM7_1_TCM:1;             /* Enable write data check CM7_1_TCM */
    vuint32 ADD_CM7_1_TCM:1;         /* Enable address check CM7_1_TCM */
    vuint32 _unused_30:2;            /* Reserved */
  } B;
} MSCM_ENEDC_tag;

typedef union MSCM_IAHBCFGREG_union_tag { /* AHB Gasket Configuration Register */
  vuint32 R;
  struct {
    vuint32 ENET_DIS_WR_OPT:1;
    vuint32 _unused_1:3;             /* Reserved */
    vuint32 DMA_AXBS_S0_DIS_WR_OPT:1;
    vuint32 _unused_5:3;             /* Reserved */
    vuint32 DMA_AXBS_S1_DIS_WR_OPT:1;
    vuint32 _unused_9:3;             /* Reserved */
    vuint32 HSE_DIS_WR_OPT:1;
    vuint32 _unused_13:3;            /* Reserved */
    vuint32 TCM_DIS_WR_OPT:1;
    vuint32 _unused_17:3;            /* Reserved */
    vuint32 QSPI_DIS_WR_OPT:1;
    vuint32 _unused_21:3;            /* Reserved */
    vuint32 AIPS1_DIS_WR_OPT:1;
    vuint32 _unused_25:3;            /* Reserved */
    vuint32 AIPS2_DIS_WR_OPT:1;
    vuint32 _unused_29:3;            /* Reserved */
  } B;
} MSCM_IAHBCFGREG_tag;

typedef union MSCM_IRSPRC0_union_tag { /* Interrupt Router Shared Peripheral Control */
  vuint16 R;
  struct {
    vuint16 M7_0:1;                  /* Enable CM7_0 Interrupt Steering */
    vuint16 M7_1:1;                  /* Enable CM7_1 Interrupt Steering */
    vuint16 _unused_2:13;
    vuint16 LOCK:1;                  /* LOCK */
  } B;
} MSCM_IRSPRC0_tag;

typedef union MSCM_IRSPRC_union_tag {  /* Interrupt Router Shared Peripheral Routing Control Register */
  vuint16 R;
  struct {
    vuint16 M7_0:1;                  /* Enable CM7_0 interrupt steering */
    vuint16 M7_1:1;                  /* Enable CM7_1 interrupt steering */
    vuint16 _unused_2:13;            /* Reserved */
    vuint16 LOCK:1;                  /* Lock */
  } B;
} MSCM_IRSPRC_tag;

struct MSCM_tag {
  MSCM_CPXTYPE_tag CPXTYPE;            /* Processor x Type Register */
  MSCM_CPXNUM_tag CPXNUM;              /* Processor x Number Register */
  MSCM_CPXREV_tag CPXREV;              /* Processor x Revision Register */
  MSCM_CPXCFG0_tag CPXCFG0;            /* Processor x Configuration 0 Register */
  MSCM_CPXCFG1_tag CPXCFG1;            /* Processor x Configuration 1 Register */
  MSCM_CPXCFG2_tag CPXCFG2;            /* Processor x Configuration 2 Register */
  MSCM_CPXCFG3_tag CPXCFG3;            /* Processor x Configuration 3 Register */
  uint8 MSCM_reserved0[4];
  MSCM_CP0TYPE_tag CP0TYPE;            /* Processor 0 Type Register */
  MSCM_CP0NUM_tag CP0NUM;              /* Processor 0 Number Register */
  MSCM_CP0REV_tag CP0REV;              /* Processor 0 Count Register */
  MSCM_CP0CFG0_tag CP0CFG0;            /* Processor 0 Configuration 0 Register */
  MSCM_CP0CFG1_tag CP0CFG1;            /* Processor 0 Configuration 1 Register */
  MSCM_CP0CFG2_tag CP0CFG2;            /* Processor 0 Configuration 2 Register */
  MSCM_CP0CFG3_tag CP0CFG3;            /* Processor 0 Configuration 3 Register */
  uint8 MSCM_reserved1[4];
  MSCM_CP1TYPE_tag CP1TYPE;            /* Processor 1 Type Register */
  MSCM_CP1NUM_tag CP1NUM;              /* Processor 1 Number Register */
  MSCM_CP1REV_tag CP1REV;              /* Processor 1 Count Register */
  MSCM_CP1CFG0_tag CP1CFG0;            /* Processor 1 Configuration 0 Register */
  MSCM_CP1CFG1_tag CP1CFG1;            /* Processor 1 Configuration 1 Register */
  MSCM_CP1CFG2_tag CP1CFG2;            /* Processor 1 Configuration 2 Register */
  MSCM_CP1CFG3_tag CP1CFG3;            /* Processor 1 Configuration 3 Register */
  uint8 MSCM_reserved2[420];
  MSCM_IRCP0ISR0_tag IRCP0ISR0;        /* Interrupt Router CP0 Interrupt Status Register */
  MSCM_IRCP0IGR0_tag IRCP0IGR0;        /* Interrupt Router CP0 Interrupt Generation Register */
  MSCM_IRCP0ISR1_tag IRCP0ISR1;        /* Interrupt Router CP0 Interrupt Status Register */
  MSCM_IRCP0IGR1_tag IRCP0IGR1;        /* Interrupt Router CP0 Interrupt Generation Register */
  MSCM_IRCP0ISR2_tag IRCP0ISR2;        /* Interrupt Router CP0 Interrupt Status Register */
  MSCM_IRCP0IGR2_tag IRCP0IGR2;        /* Interrupt Router CP0 Interrupt Generation Register */
  MSCM_IRCP0ISR3_tag IRCP0ISR3;        /* Interrupt Router CP0 Interrupt Status Register */
  MSCM_IRCP0IGR3_tag IRCP0IGR3;        /* Interrupt Router CP0 Interrupt Generation Register */
  MSCM_IRCP1ISR0_tag IRCP1ISR0;        /* Interrupt Router CP1 Interrupt Status Register */
  MSCM_IRCP1IGR0_tag IRCP1IGR0;        /* Interrupt Router CP1 Interrupt Generation Register */
  MSCM_IRCP1ISR1_tag IRCP1ISR1;        /* Interrupt Router CP1 Interrupt Status Register */
  MSCM_IRCP1IGR1_tag IRCP1IGR1;        /* Interrupt Router CP1 Interrupt Generation Register */
  MSCM_IRCP1ISR2_tag IRCP1ISR2;        /* Interrupt Router CP1 Interrupt Status Register */
  MSCM_IRCP1IGR2_tag IRCP1IGR2;        /* Interrupt Router CP1 Interrupt Generation Register */
  MSCM_IRCP1ISR3_tag IRCP1ISR3;        /* Interrupt Router CP1 Interrupt Status Register */
  MSCM_IRCP1IGR3_tag IRCP1IGR3;        /* Interrupt Router CP1 Interrupt Generation Register */
  uint8 MSCM_reserved3[448];
  MSCM_IRCPCFG_tag IRCPCFG;            /* Interrupt Router Configuration Register */
  uint8 MSCM_reserved4[508];
  vuint32 ENEDC[1];                    /* Enable Interconnect Error Detection Register */
  uint8 MSCM_reserved5[252];
  MSCM_IAHBCFGREG_tag IAHBCFGREG;      /* AHB Gasket Configuration Register */
  uint8 MSCM_reserved6[380];
  MSCM_IRSPRC_tag IRSPRC[240];         /* Interrupt Router Shared Peripheral Routing Control Register */
};


/* ============================================================================
   =============================== Module: SCB ================================
   ============================================================================
   * @usage: sBoot
*/
typedef union SCB_CM7_IEBR_union_tag
{
    vuint32 R;
    struct
    {
        vuint32 VALID:1;
        vuint32 LOCKED:1;
        vuint32 LINE_DWORD_OFFSET:2;
        vuint32 INDEX:9;
        vuint32 _reserved_13:1;
        vuint32 WAY:1;
        vuint32 _reserved_15:1;
        vuint32 RAM_BANK:1;
        vuint32 ERR_TYPE:1;
        vuint32 _reserved_18:12;
        vuint32 USER_DEF:2;
    } B;
} SCB_CM7_IEBR_tag;

typedef union SCB_CM7_DEBR_union_tag
{
    vuint32 R;
    struct
    {
        vuint32 VALID:1;
        vuint32 LOCKED:1;
        vuint32 LINE_WORD_OFFSET:3;
        vuint32 INDEX:8;
        vuint32 _reserved_13:1;
        vuint32 WAY:2;
        vuint32 RAM_BANK:1;
        vuint32 ERR_TYPE:1;
        vuint32 _reserved_18:12;
        vuint32 USER_DEF:2;
    } B;
} SCB_CM7_DEBR_tag;

struct SCB_tag
{
    uint8   RESERVED_0[8];
    vuint32 ACTLR;                             /**< Auxiliary Control Register,, offset: 0x8 */
    uint8   RESERVED_1[3316];
    vuint32 CPUID;                             /**< CPUID Base Register, offset: 0xD00 */
    vuint32 ICSR;                              /**< Interrupt Control and State Register, offset: 0xD04 */
    vuint32 VTOR;                              /**< Vector Table Offset Register, offset: 0xD08 */
    vuint32 AIRCR;                             /**< Application Interrupt and Reset Control Register, offset: 0xD0C */
    vuint32 SCR;                               /**< System Control Register, offset: 0xD10 */
    vuint32 CCR;                               /**< Configuration and Control Register, offset: 0xD14 */
    vuint32 SHPR1;                             /**< System Handler Priority Register 1, offset: 0xD18 */
    vuint32 SHPR2;                             /**< System Handler Priority Register 2, offset: 0xD1C */
    vuint32 SHPR3;                             /**< System Handler Priority Register 3, offset: 0xD20 */
    vuint32 SHCSR;                             /**< System Handler Control and State Register, offset: 0xD24 */
    union
    {
        vuint32 R;
        struct
        {
            vuint32 MMFSR : 8;                 /**< MemManage Fault Status Register, offset: 0xD28 */
            vuint32 BFSR  : 8;                 /**< BusFault Status Register, offset 0xD29 */
            vuint32 UFSR  : 16;                /**< UsageFault Status Register, offset 0xD2A */
        } B;
    } CFSR;                                    /**< Configurable Fault Status Registers, offset: 0xD28 */
    vuint32 HFSR;                              /**< HardFault Status register, offset: 0xD2C */
    vuint32 DFSR;                              /**< Debug Fault Status Register, offset: 0xD30 */
    vuint32 MMFAR;                             /**< MemManage Address Register, offset: 0xD34 */
    vuint32 BFAR;                              /**< BusFault Address Register, offset: 0xD38 */
    vuint32 AFSR;                              /**< Auxiliary Fault Status Register, offset: 0xD3C */
    uint8   RESERVED_2[72];
    vuint32 CPACR;                             /**< Coprocessor Access Control Register, offset: 0xD88 */
    uint8   RESERVED_3[424];
    vuint32 FPCCR;                             /**< Floating-point Context Control Register, offset: 0xF34 */
    vuint32 FPCAR;                             /**< Floating-point Context Address Register, offset: 0xF38 */
    vuint32 FPDSCR;                            /**< Floating-point Default Status Control Register, offset: 0xF3C */
    uint8   RESERVED_4[80];
    vuint32 CM7_ITCMCR;                        /**< Instruction Tightly-Coupled Memory Control Register, offset: 0xF90 */
    vuint32 CM7_DTCMCR;                        /**< Data Tightly-Coupled Memory Control Register, offset: 0xF94 */
    uint8   RESERVED_5[4];
    vuint32 CM7_CACR;                          /**< L1 Cache Control Register, offset: 0xF9C */
    uint8   RESERVED_6[16];
    SCB_CM7_IEBR_tag CM7_IEBR0;                /**< Instruction Error bank Register 0, offset 0xFB0 */
    SCB_CM7_IEBR_tag CM7_IEBR1;                /**< Instruction Error bank Register 1, offset 0xFB4 */
    SCB_CM7_DEBR_tag CM7_DEBR0;                /**< Data Error bank Register 0, offset 0xFB8 */
    SCB_CM7_DEBR_tag CM7_DEBR1;                /**< Data Error bank Register 1, offset 0xFBC */
};

/* ============================================================================
   =============================== Module: eDMA_MP ==========================
   ============================================================================
   * @usage: sBoot
*/
typedef union eDMA_MP_CSR_union_tag
{ /* Management Page Control Register */
    vuint32 R;
    struct
    {
        vuint32 _unused_0 : 1;             /* Reserved */
        vuint32 EDBG : 1;                  /* Enable Debug */
        vuint32 ERCA : 1;                  /* Enable Round Robin Channel Arbitration */
        vuint32 _unused_3 : 1;             /* Reserved */
        vuint32 HAE : 1;                   /* Halt After Error */
        vuint32 HALT : 1;                  /* Halt DMA Operations */
        vuint32 GCLC : 1;                  /* Global Channel Linking Control */
        vuint32 GMRC : 1;                  /* Global Master ID Replication Control */
        vuint32 ECX : 1;                   /* Cancel Transfer with Error */
        vuint32 CX : 1;                    /* Cancel Transfer */
        vuint32 _unused_10 : 6;            /* Reserved */
        vuint32 _unused_16 : 8;            /* Reserved */
        vuint32 ACTIVE_ID : 5;             /* Active channel ID */
        vuint32 _unused_29 : 2;            /* Reserved */
        vuint32 ACTIVE : 1;                /* DMA Active Status */
    } B;
} eDMA_MP_CSR_tag;

typedef union eDMA_MP_ES_union_tag
{ /* Management Page Error Status Register */
    vuint32 R;
    struct
    {
        vuint32 DBE : 1;                   /* Destination Bus Error */
        vuint32 SBE : 1;                   /* Source Bus Error */
        vuint32 SGE : 1;                   /* Scatter/Gather Configuration Error */
        vuint32 NCE : 1;                   /* NBYTES/CITER Configuration Error */
        vuint32 DOE : 1;                   /* Destination Offset Error */
        vuint32 DAE : 1;                   /* Destination Address Error */
        vuint32 SOE : 1;                   /* Source Offset Error */
        vuint32 SAE : 1;                   /* Source Address Error */
        vuint32 ECX : 1;                   /* Transfer Canceled */
        vuint32 UCE : 1;                   /* Uncorrectable TCD error during channel execution. */
        vuint32 _unused_10 : 14;           /* Reserved */
        vuint32 ERRCHN : 5;                /* Error Channel Number or Canceled Channel Number */
        vuint32 _unused_29 : 2;            /* Reserved */
        vuint32 VLD : 1;                   /* Valid */
    } B;
} eDMA_MP_ES_tag;

typedef union eDMA_MP_INT_union_tag
{ /* Management Page Interrupt Request Status Register */
    vuint32 R;
    struct
    {
        vuint32 INT : 32;                  /* Interrupt Request Status */
    } B;
} eDMA_MP_INT_tag;

typedef union eDMA_MP_HRS_union_tag
{ /* Management Page Hardware Request Status Register */
    vuint32 R;
    struct
    {
        vuint32 HRS : 32;                  /* Hardware Request Status */
    } B;
} eDMA_MP_HRS_tag;

typedef union eDMA_MP_MP_GRPRI_CH_GRPRI_union_tag
{ /* Channel Arbitration Group Register */
    vuint32 R;
    struct
    {
        vuint32 GRPRI : 5;                 /* Arbitration Group for channel n. */
        vuint32 _unused_5 : 27;
    } B;
} eDMA_MP_MP_GRPRI_CH_GRPRI_tag;

struct eDMA_MP_tag
{
    eDMA_MP_CSR_tag CSR;               /* Management Page Control Register */
    eDMA_MP_ES_tag ES;                 /* Management Page Error Status Register */
    eDMA_MP_INT_tag INT;               /* Management Page Interrupt Request Status Register */
    eDMA_MP_HRS_tag HRS;               /* Management Page Hardware Request Status Register */
    vuint8 eDMA_MP_reserved0[240];
    eDMA_MP_MP_GRPRI_CH_GRPRI_tag MP_GRPRI_CH_GRPRI[32]; /* Channel Arbitration Group Register */
};

/* ============================================================================
   =============================== Module: eDMA_TCD =========================
   ============================================================================ */

typedef union eDMA_TCD_CH_CSR_union_tag
{ /* Channel Control and Status Register */
    vuint32 R;
    struct
    {
        vuint32 ERQ : 1;                   /* Enable DMA Request */
        vuint32 EARQ : 1;                  /* Enable Asynchronous DMA Request in stop mode for channel */
        vuint32 EEI : 1;                   /* Enable Error Interrupt */
        vuint32 EBW : 1;                   /* Enable Buffered Writes */
        vuint32 _unused_4 : 26;            /* Reserved */
        vuint32 DONE : 1;                  /* Channel Done */
        vuint32 ACTIVE : 1;                /* Channel Active */
    } B;
} eDMA_TCD_CH_CSR_tag;

typedef union eDMA_TCD_CH_ES_union_tag
{ /* Channel Error Status Register */
    vuint32 R;
    struct
    {
        vuint32 DBE : 1;                   /* Destination Bus Error */
        vuint32 SBE : 1;                   /* Source Bus Error */
        vuint32 SGE : 1;                   /* Scatter/Gather Configuration Error */
        vuint32 NCE : 1;                   /* NBYTES/CITER Configuration Error */
        vuint32 DOE : 1;                   /* Destination Offset Error */
        vuint32 DAE : 1;                   /* Destination Address Error */
        vuint32 SOE : 1;                   /* Source Offset Error */
        vuint32 SAE : 1;                   /* Source Address Error */
        vuint32 _unused_8 : 23;            /* Reserved */
        vuint32 ERR : 1;                   /* Error In Channel */
    } B;
} eDMA_TCD_CH_ES_tag;

typedef union eDMA_TCD_CH_INT_union_tag
{ /* Channel Interrupt Status Register */
    vuint32 R;
    struct
    {
        vuint32 INT : 1;                   /* Interrupt Request */
        vuint32 _unused_1 : 31;            /* Reserved */
    } B;
} eDMA_TCD_CH_INT_tag;

typedef union eDMA_TCD_CH_SBR_union_tag
{ /* Channel System Bus Register */
    vuint32 R;
    struct
    {
        vuint32 MID : 6;                   /* Master ID */
        vuint32 _unused_6 : 9;             /* Reserved */
        vuint32 PAL : 1;                   /* Privileged Access Level */
        vuint32 EMI : 1;                   /* Enable Master ID replication */
        vuint32 ATTR : 3;                  /* Attribute Output */
        vuint32 _unused_20 : 12;           /* Reserved */
    } B;
} eDMA_TCD_CH_SBR_tag;

typedef union eDMA_TCD_CH_PRI_union_tag
{ /* Channel Priority Register */
    vuint32 R;
    struct
    {
        vuint32 APL : 3;                   /* Arbitration Priority Level */
        vuint32 _unused_3 : 27;            /* Reserved */
        vuint32 DPA : 1;                   /* Disable Preempt Ability. */
        vuint32 ECP : 1;                   /* Enable Channel Preemption. */
    } B;
} eDMA_TCD_CH_PRI_tag;

typedef union eDMA_TCD_SADDR_union_tag
{ /* TCD Source Address Register */
    vuint32 R;
    struct
    {
        vuint32 SADDR : 32;                /* Source Address */
    } B;
} eDMA_TCD_SADDR_tag;

typedef union eDMA_TCD_SOFF_union_tag
{ /* TCD Signed Source Address Offset Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 SOFF : 16;                 /* Source address signed offset */
    } B;
} eDMA_TCD_SOFF_tag;

typedef union eDMA_TCD_ATTR_union_tag
{ /* TCD Transfer Attributes Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 DSIZE : 3;                 /* Destination data transfer size */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 DMOD : 5;                  /* Destination address modulo */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 SSIZE : 3;                 /* Source data transfer size */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 SMOD : 5;                  /* Source address modulo */
    } B;
} eDMA_TCD_ATTR_tag;

typedef union eDMA_TCD_NBYTES_NBYTES_MLOFFNO_union_tag
{ /* TCD Transfer Size without Minor Loop Offsets Register */
    vuint32 R;
    struct
    {
        vuint32 NBYTES : 30;               /* Number of Bytes to transfer per service request */
        vuint32 DMLOE : 1;                 /* Destination Minor Loop Offset Enable */
        vuint32 SMLOE : 1;                 /* Source Minor Loop Offset Enable */
    } B;
} eDMA_TCD_NBYTES_NBYTES_MLOFFNO_tag;

typedef union eDMA_TCD_NBYTES_NBYTES_MLOFFYES_union_tag
{ /* TCD Transfer Size with Minor Loop Offsets Register */
    vuint32 R;
    struct
    {
        vuint32 NBYTES : 10;               /* Number of Bytes to transfer per service request */
        vuint32 MLOFF : 20;                /* Minor Loop Offset */
        vuint32 DMLOE : 1;                 /* Destination Minor Loop Offset Enable */
        vuint32 SMLOE : 1;                 /* Source Minor Loop Offset Enable */
    } B;
} eDMA_TCD_NBYTES_NBYTES_MLOFFYES_tag;

typedef union eDMA_TCD_NBYTES_union_tag
{
    eDMA_TCD_NBYTES_NBYTES_MLOFFNO_tag NBYTES_MLOFFNO; /* TCD Transfer Size without Minor Loop Offsets Register */
    eDMA_TCD_NBYTES_NBYTES_MLOFFYES_tag NBYTES_MLOFFYES; /* TCD Transfer Size with Minor Loop Offsets Register */
} eDMA_TCD_NBYTES_tag;

typedef union eDMA_TCD_SLAST_SDA_union_tag
{ /* TCD Last Source Address Adjustment / Store DADDR Address Register */
    vuint32 R;
    struct
    {
        vuint32 SLAST_SDA : 32;            /* Last Source Address Adjustment / Store DADDR Address */
    } B;
} eDMA_TCD_SLAST_SDA_tag;

typedef union eDMA_TCD_DADDR_union_tag
{ /* TCD Destination Address Register */
    vuint32 R;
    struct
    {
        vuint32 DADDR : 32;                /* Destination Address */
    } B;
} eDMA_TCD_DADDR_tag;

typedef union eDMA_TCD_DOFF_union_tag
{ /* TCD Signed Destination Address Offset Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 DOFF : 16;                 /* Destination Address Signed Offset */
    } B;
} eDMA_TCD_DOFF_tag;

typedef union eDMA_TCD_CITER_CITER_ELINKNO_union_tag
{ /* TCD Current Major Loop Count (Minor Loop Channel Linking Disabled) Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 CITER : 15;                /* Current Major Iteration Count */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ELINK : 1;                 /* Enable channel-to-channel linking on minor-loop complete */
    } B;
} eDMA_TCD_CITER_CITER_ELINKNO_tag;

typedef union eDMA_TCD_CITER_CITER_ELINKYES_union_tag
{ /* TCD Current Major Loop Count (Minor Loop Channel Linking Enabled) Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 CITER : 9;                 /* Current Major Iteration Count */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 LINKCH : 5;                /* Minor Loop Link Channel Number */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 _unused_14 : 1;            /* Reserved */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ELINK : 1;                 /* Enable channel-to-channel linking on minor-loop complete */
    } B;
} eDMA_TCD_CITER_CITER_ELINKYES_tag;

typedef union eDMA_TCD_CITER_union_tag
{
    eDMA_TCD_CITER_CITER_ELINKNO_tag CITER_ELINKNO; /* TCD Current Major Loop Count (Minor Loop Channel Linking Disabled) Register */
    eDMA_TCD_CITER_CITER_ELINKYES_tag CITER_ELINKYES; /* TCD Current Major Loop Count (Minor Loop Channel Linking Enabled) Register */
} eDMA_TCD_CITER_tag;

typedef union eDMA_TCD_DLAST_SGA_union_tag
{ /* TCD Last Destination Address Adjustment / Scatter Gather Address Register */
    vuint32 R;
    struct
    {
        vuint32 DLAST_SGA : 32;            /* Last Destination Address Adjustment / Scatter Gather Address */
    } B;
} eDMA_TCD_DLAST_SGA_tag;

typedef union eDMA_TCD_CSR_union_tag
{ /* TCD Control and Status Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 START : 1;                 /* Channel Start */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 INTMAJOR : 1;              /* Enable an interrupt when major iteration count completes. */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 INTHALF : 1;               /* Enable an interrupt when major counter is half complete. */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 DREQ : 1;                  /* Disable request */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ESG : 1;                   /* Enable Scatter/Gather processing */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 MAJORELINK : 1;            /* Enable channel-to-channel linking on major loop complete */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 EEOP : 1;                  /* Enable end-of-packet processing */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ESDA : 1;                  /* Enable store destination address */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 MAJORLINKCH : 5;           /* Major loop link channel number */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 _unused_13 : 1;            /* Reserved */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 BWC : 2;                   /* Bandwidth Control */
    } B;
} eDMA_TCD_CSR_tag;

typedef union eDMA_TCD_BITER_BITER_ELINKNO_union_tag
{ /* TCD Beginning Major Loop Count (Minor Loop Channel Linking Disabled) Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 BITER : 15;                /* Starting Major Iteration Count */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ELINK : 1;                 /* Enables channel-to-channel linking on minor loop complete */
    } B;
} eDMA_TCD_BITER_BITER_ELINKNO_tag;

typedef union eDMA_TCD_BITER_BITER_ELINKYES_union_tag
{ /* TCD Beginning Major Loop Count (Minor Loop Channel Linking Enabled) Register */
    vuint16 R;
    struct
    {
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 BITER : 9;                 /* Starting major iteration count */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 LINKCH : 5;                /* Link Channel Number */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 _unused_14 : 1;            /* Reserved */
        /* @violates @ref safetybase_s32k3xx_h_REF0601 */
        vuint16 ELINK : 1;                 /* Enables channel-to-channel linking on minor loop complete */
    } B;
} eDMA_TCD_BITER_BITER_ELINKYES_tag;

typedef union eDMA_TCD_BITER_union_tag
{
    eDMA_TCD_BITER_BITER_ELINKNO_tag BITER_ELINKNO; /* TCD Beginning Major Loop Count (Minor Loop Channel Linking Disabled) Register */
    eDMA_TCD_BITER_BITER_ELINKYES_tag BITER_ELINKYES; /* TCD Beginning Major Loop Count (Minor Loop Channel Linking Enabled) Register */
} eDMA_TCD_BITER_tag;

typedef struct eDMA_TCD_struct_tag
{
    eDMA_TCD_CH_CSR_tag CH_CSR;    /* Channel Control and Status Register */
    eDMA_TCD_CH_ES_tag CH_ES;      /* Channel Error Status Register */
    eDMA_TCD_CH_INT_tag CH_INT;    /* Channel Interrupt Status Register */
    eDMA_TCD_CH_SBR_tag CH_SBR;    /* Channel System Bus Register */
    eDMA_TCD_CH_PRI_tag CH_PRI;    /* Channel Priority Register */
    vuint8 TCD_reserved0[12];
    eDMA_TCD_SADDR_tag SADDR;      /* TCD Source Address Register */
    eDMA_TCD_SOFF_tag SOFF;        /* TCD Signed Source Address Offset Register */
    eDMA_TCD_ATTR_tag ATTR;        /* TCD Transfer Attributes Register */
    eDMA_TCD_NBYTES_tag NBYTES;
    eDMA_TCD_SLAST_SDA_tag SLAST_SDA; /* TCD Last Source Address Adjustment / Store DADDR Address Register */
    eDMA_TCD_DADDR_tag DADDR;      /* TCD Destination Address Register */
    eDMA_TCD_DOFF_tag DOFF;        /* TCD Signed Destination Address Offset Register */
    eDMA_TCD_CITER_tag CITER;
    eDMA_TCD_DLAST_SGA_tag DLAST_SGA; /* TCD Last Destination Address Adjustment / Scatter Gather Address Register */
    eDMA_TCD_CSR_tag CSR;          /* TCD Control and Status Register */
    eDMA_TCD_BITER_tag BITER;
    vuint8 TCD_reserved1[16320];
} eDMA_TCD_tag;

struct eDMA_0_TCD_GRP1_tag
{
    eDMA_TCD_tag TCD[12];
};

struct eDMA_0_TCD_GRP2_tag
{
    eDMA_TCD_tag TCD[20];
};


/* ============================================================================
   =============================== Module: FLASH ==============================
   ============================================================================ */

typedef union FLASH_MCR_union_tag {    /* Module Configuration */
  vuint32 R;
  struct {
    vuint32 EHV:1;                   /* Enable High Voltage */
    vuint32 _unused_1:3;             /* Reserved */
    vuint32 ERS:1;                   /* Erase */
    vuint32 ESS:1;                   /* Erase Size Select */
    vuint32 _unused_6:2;             /* Reserved */
    vuint32 PGM:1;                   /* Program */
    vuint32 _unused_9:3;             /* Reserved */
    vuint32 WDIE:1;                  /* Watch Dog Interrupt Enable */
    vuint32 _unused_13:2;            /* Reserved */
    vuint32 PECIE:1;                 /* Program/Erase Complete Interrupt Enable */
    vuint32 PEID:8;                  /* Program and Erase Master/Domain ID */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} FLASH_MCR_tag;

typedef union FLASH_MCRS_union_tag {   /* Module Configuration Status */
  vuint32 R;
  struct {
    vuint32 RE:1;                    /* Reset Error */
    vuint32 _unused_1:7;             /* Reserved */
    vuint32 TSPELOCK:1;              /* UTest NVM Program and Erase Lock */
    vuint32 EPEG:1;                  /* ECC Enabled Program/Erase Good */
    vuint32 _unused_10:2;            /* Reserved */
    vuint32 WDI:1;                   /* Watch Dog Interrupt */
    vuint32 _unused_13:1;            /* Reserved */
    vuint32 PEG:1;                   /* Program/Erase Good */
    vuint32 DONE:1;                  /* State Machine Status */
    vuint32 PES:1;                   /* Program and Erase Sequence Error */
    vuint32 PEP:1;                   /* Program and Erase Protection Error */
    vuint32 _unused_18:2;            /* Reserved */
    vuint32 RWE:1;                   /* Read-While-Write Event Error */
    vuint32 _unused_21:3;            /* Reserved */
    vuint32 RRE:1;                   /* Read Reference Error */
    vuint32 RVE:1;                   /* Read Voltage Error */
    vuint32 _unused_26:2;            /* Reserved */
    vuint32 EEE:1;                   /* EDC after ECC Error */
    vuint32 AEE:1;                   /* Address Encode Error */
    vuint32 SBC:1;                   /* Single Bit Correction */
    vuint32 EER:1;                   /* ECC Event Error */
  } B;
} FLASH_MCRS_tag;

typedef union FLASH_MCRE_union_tag {   /* Extended Module Configuration */
  vuint32 R;
  struct {
    vuint32 _unused_0:6;             /* Reserved */
    vuint32 N256K:2;                 /* Number of 256 KB Blocks */
    vuint32 _unused_8:6;             /* Reserved */
    vuint32 N512K:2;                 /* Number of 512 KB Blocks */
    vuint32 _unused_16:5;            /* Reserved */
    vuint32 N1M:3;                   /* Number of 1 MB Blocks */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} FLASH_MCRE_tag;

typedef union FLASH_CTL_union_tag {    /* Module Control */
  vuint32 R;
  struct {
    vuint32 _unused_0:8;             /* Reserved */
    vuint32 RWSC:5;                  /* Wait State Control */
    vuint32 _unused_13:2;            /* Reserved */
    vuint32 RWSL:1;                  /* Read Wait State Lock */
    vuint32 _unused_16:16;           /* Reserved */
  } B;
} FLASH_CTL_tag;

typedef union FLASH_ADR_union_tag {    /* Address */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;             /* Reserved */
    vuint32 ADDR:18;                 /* Address */
    vuint32 A0:1;                    /* Address Region 0 */
    vuint32 A1:1;                    /* Address Region 1 */
    vuint32 A2:1;                    /* Address Region 2 */
    vuint32 A3:1;                    /* Address Region 3 */
    vuint32 A4:1;                    /* Address Region 4 */
    vuint32 A5:1;                    /* Address Region 5 */
    vuint32 _unused_25:6;            /* Reserved */
    vuint32 SAD:1;                   /* UTest NVM Address */
  } B;
} FLASH_ADR_tag;

typedef union FLASH_PEADR_union_tag {  /* Program and Erase Address */
  vuint32 R;
  struct {
    vuint32 _unused_0:5;             /* Reserved */
    vuint32 PEADDR:14;               /* Program and Erase Address */
    vuint32 PEA0:1;                  /* Program and Erase Address Region 0 */
    vuint32 PEA1:1;                  /* Program and Erase Address Region 1 */
    vuint32 PEA2:1;                  /* Program and Erase Address Region 2 */
    vuint32 PEA3:1;                  /* Program and Erase Address Region 3 */
    vuint32 PEA4:1;                  /* Program and Erase Address Region 4 */
    vuint32 PEA5:1;                  /* Program and Erase Address Region 5 */
    vuint32 _unused_25:6;            /* Reserved */
    vuint32 PEASAD:1;                /* UTest NVM Program and Erase Address */
  } B;
} FLASH_PEADR_tag;

typedef union FLASH_SPELOCK_union_tag { /* Sector Program and Erase Hardware Lock */
  vuint32 R;
  struct {
    vuint32 SPELOCK:32;              /* Sector Program and Erase Lock [31:0] */
  } B;
} FLASH_SPELOCK_tag;

typedef union FLASH_SSPELOCK_union_tag { /* Super Sector Program and Erase Hardware Lock */
  vuint32 R;
  struct {
    vuint32 SSPELOCK:12;             /* Super Sector Program and Erase Lock [11:0] */
    vuint32 _unused_12:20;           /* Reserved */
  } B;
} FLASH_SSPELOCK_tag;

typedef union FLASH_XSPELOCK_union_tag { /* Express Sector Program and Erase Hardware Lock */
  vuint32 R;
  struct {
    vuint32 XSPELOCK:32;             /* Express Sector Program and Erase Lock [31:0] */
  } B;
} FLASH_XSPELOCK_tag;

typedef union FLASH_XSSPELOCK_union_tag { /* Express Super Sector Program and Erase Hardware Lock */
  vuint32 R;
  struct {
    vuint32 XSSPELOCK:12;            /* Express Super Sector Program and Erase Lock [11:0] */
    vuint32 _unused_12:20;           /* Reserved */
  } B;
} FLASH_XSSPELOCK_tag;

typedef union FLASH_TMD_union_tag {    /* Test Mode Disable Password Check */
  vuint32 R;
  struct {
    vuint32 PWD:32;                  /* Password Challenge */
  } B;
} FLASH_TMD_tag;

typedef union FLASH_UT0_union_tag {    /* UTest 0 */
  vuint32 R;
  struct {
    vuint32 AID:1;                   /* Array Integrity Done */
    vuint32 AIE:1;                   /* Array Integrity Enable */
    vuint32 AIS:1;                   /* Array Integrity Sequence */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 MRV:1;                   /* Margin Read Value */
    vuint32 MRE:1;                   /* Margin Read Enable */
    vuint32 AISUS:1;                 /* Array Integrity Suspend */
    vuint32 _unused_7:1;             /* Reserved */
    vuint32 AIBPE:1;                 /* Array Integrity Break Point Enable */
    vuint32 NAIBP:1;                 /* Next Array Integrity Break Point */
    vuint32 _unused_10:2;            /* Reserved */
    vuint32 EIE:1;                   /* ECC Data Input Enable */
    vuint32 EDIE:1;                  /* EDC after ECC Data Input Enable */
    vuint32 AEIE:1;                  /* Address Encode Invert Enable */
    vuint32 RRIE:1;                  /* Read Reference Input Enable */
    vuint32 _unused_16:14;           /* Reserved */
    vuint32 SBCE:1;                  /* Single Bit Correction Enable */
    vuint32 UTE:1;                   /* UTest Enable */
  } B;
} FLASH_UT0_tag;

typedef union FLASH_UM_union_tag {     /* UMISRn */
  vuint32 R;
  struct {
    vuint32 MISR:32;                 /* MISR[31:0] */
  } B;
} FLASH_UM_tag;

typedef union FLASH_UM9_union_tag {    /* UMISR9 */
  vuint32 R;
  struct {
    vuint32 MISR:1;                  /* MISR[288] */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} FLASH_UM9_tag;

typedef union FLASH_UD0_union_tag {    /* UTest Data 0 */
  vuint32 R;
  struct {
    vuint32 EDATA:32;                /* ECC Data [31:0] */
  } B;
} FLASH_UD0_tag;

typedef union FLASH_UD1_union_tag {    /* UTest Data 1 */
  vuint32 R;
  struct {
    vuint32 EDATA:32;                /* ECC Data [63:32] */
  } B;
} FLASH_UD1_tag;

typedef union FLASH_UD2_union_tag {    /* UTest Data 2 */
  vuint32 R;
  struct {
    vuint32 EDATAC:8;                /* ECC Data Check Bits [7:0] */
    vuint32 _unused_8:16;            /* Reserved */
    vuint32 ED0:1;                   /* ECC Logic Check Double Word 0 */
    vuint32 ED1:1;                   /* ECC Logic Check Double Word 1 */
    vuint32 ED2:1;                   /* ECC Logic Check Double Word 2 */
    vuint32 ED3:1;                   /* ECC Logic Check Double Word 3 */
    vuint32 _unused_28:4;            /* Reserved */
  } B;
} FLASH_UD2_tag;

typedef union FLASH_UD3_union_tag {    /* UTest Data 3 */
  vuint32 R;
  struct {
    vuint32 EDDATA:32;               /* EDC After ECC Data [31:0] */
  } B;
} FLASH_UD3_tag;

typedef union FLASH_UD4_union_tag {    /* UTest Data 4 */
  vuint32 R;
  struct {
    vuint32 EDDATA:32;               /* EDC After ECC Data [63:31] */
  } B;
} FLASH_UD4_tag;

typedef union FLASH_UD5_union_tag {    /* UTest Data 5 */
  vuint32 R;
  struct {
    vuint32 EDDATAC:8;               /* EDC After ECC Data Check Bits [7:0] */
    vuint32 _unused_8:16;            /* Reserved */
    vuint32 EDD0:1;                  /* EDC After ECC Logic Check Double Word 0 */
    vuint32 EDD1:1;                  /* EDC After ECC Logic Check Double Word 1 */
    vuint32 EDD2:1;                  /* EDC after ECC Logic Check Double Word 2 */
    vuint32 EDD3:1;                  /* EDC After ECC Logic Check Double Word 3 */
    vuint32 _unused_28:4;            /* Reserved */
  } B;
} FLASH_UD5_tag;

typedef union FLASH_UA0_union_tag {    /* UTest Address 0 */
  vuint32 R;
  struct {
    vuint32 AEI:32;                  /* Address Encode Invert [31:0] */
  } B;
} FLASH_UA0_tag;

typedef union FLASH_UA1_union_tag {    /* UTest Address 1 */
  vuint32 R;
  struct {
    vuint32 AEI:20;                  /* Address Encode Invert [51:32] */
    vuint32 _unused_20:12;           /* Reserved */
  } B;
} FLASH_UA1_tag;

typedef union FLASH_XMCR_union_tag {   /* Express Module Configuration */
  vuint32 R;
  struct {
    vuint32 XEHV:1;                  /* Express Enable High Voltage */
    vuint32 _unused_1:7;             /* Reserved */
    vuint32 XPGM:1;                  /* Express Program */
    vuint32 XEPEG:1;                 /* Express ECC Enabled Program Good */
    vuint32 _unused_10:1;            /* Reserved */
    vuint32 XWDIE:1;                 /* Express Watch Dog Interrupt Enable */
    vuint32 XWDI:1;                  /* Express Watch Dog Interrupt */
    vuint32 XDOK:1;                  /* Express Data OK */
    vuint32 XPEG:1;                  /* Express Program Good */
    vuint32 XDONE:1;                 /* Express State Machine Status */
    vuint32 XPEID:8;                 /* Express Program Master/Domain ID */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} FLASH_XMCR_tag;

typedef union FLASH_XPEADR_union_tag { /* Express Program Address */
  vuint32 R;
  struct {
    vuint32 _unused_0:5;             /* Reserved */
    vuint32 XPEADDR:14;              /* Express Program Address */
    vuint32 XPEA0:1;                 /* Express Program Address Region 0 */
    vuint32 XPEA1:1;                 /* Express Program Address Region 1 */
    vuint32 XPEA2:1;                 /* Express Program Address Region 2 */
    vuint32 XPEA3:1;                 /* Express Program Address Region 3 */
    vuint32 XPEA4:1;                 /* Express Program Address Region 4 */
    vuint32 XPEA5:1;                 /* Express Program Address Region 5 */
    vuint32 _unused_25:7;            /* Reserved */
  } B;
} FLASH_XPEADR_tag;

typedef union FLASH_DATA_union_tag {   /* Program Data */
  vuint32 R;
  struct {
    vuint32 PDATA:32;                /* Program Data */
  } B;
} FLASH_DATA_tag;

struct FLASH_tag {
  FLASH_MCR_tag MCR;                   /* Module Configuration */
  FLASH_MCRS_tag MCRS;                 /* Module Configuration Status */
  FLASH_MCRE_tag MCRE;                 /* Extended Module Configuration */
  FLASH_CTL_tag CTL;                   /* Module Control */
  FLASH_ADR_tag ADR;                   /* Address */
  FLASH_PEADR_tag PEADR;               /* Program and Erase Address */
  uint8 FLASH_reserved0[56];
  FLASH_SPELOCK_tag SPELOCK;           /* Sector Program and Erase Hardware Lock */
  FLASH_SSPELOCK_tag SSPELOCK;         /* Super Sector Program and Erase Hardware Lock */
  uint8 FLASH_reserved1[24];
  FLASH_XSPELOCK_tag XSPELOCK;         /* Express Sector Program and Erase Hardware Lock */
  FLASH_XSSPELOCK_tag XSSPELOCK;       /* Express Super Sector Program and Erase Hardware Lock */
  uint8 FLASH_reserved2[24];
  FLASH_TMD_tag TMD;                   /* Test Mode Disable Password Check */
  FLASH_UT0_tag UT0;                   /* UTest 0 */
  FLASH_UM_tag UM[9];                  /* UMISRn */
  FLASH_UM9_tag UM9;                   /* UMISR9 */
  uint8 FLASH_reserved3[16];
  FLASH_UD0_tag UD0;                   /* UTest Data 0 */
  FLASH_UD1_tag UD1;                   /* UTest Data 1 */
  FLASH_UD2_tag UD2;                   /* UTest Data 2 */
  FLASH_UD3_tag UD3;                   /* UTest Data 3 */
  FLASH_UD4_tag UD4;                   /* UTest Data 4 */
  FLASH_UD5_tag UD5;                   /* UTest Data 5 */
  FLASH_UA0_tag UA0;                   /* UTest Address 0 */
  FLASH_UA1_tag UA1;                   /* UTest Address 1 */
  FLASH_XMCR_tag XMCR;                 /* Express Module Configuration */
  FLASH_XPEADR_tag XPEADR;             /* Express Program Address */
  uint8 FLASH_reserved4[8];
  FLASH_DATA_tag DATA[32];             /* Program Data */
};

/* ============================================================================
   =============================== Module: CMU_FC =============================
   ============================================================================
   * @usage: sBoot
*/
typedef union CMU_FC_GCR_union_tag {   /* Global Configuration Register */
  vuint32 R;
  struct {
    vuint32 FCE:1;                   /* Frequency Check Enable */
    vuint32 _unused_1:31;
  } B;
} CMU_FC_GCR_tag;

typedef union CMU_FC_RCCR_union_tag {  /* Reference Count Configuration Register */
  vuint32 R;
  struct {
    vuint32 REF_CNT:16;              /* Reference clock count */
    vuint32 _unused_16:16;
  } B;
} CMU_FC_RCCR_tag;

typedef union CMU_FC_HTCR_union_tag {  /* High Threshold Configuration Register */
  vuint32 R;
  struct {
    vuint32 HFREF:24;                /* High frequency reference threshold */
    vuint32 _unused_24:8;
  } B;
} CMU_FC_HTCR_tag;

typedef union CMU_FC_LTCR_union_tag {  /* Low Threshold Configuration Register */
  vuint32 R;
  struct {
    vuint32 LFREF:24;                /* Low Frequency Reference Threshold */
    vuint32 _unused_24:8;
  } B;
} CMU_FC_LTCR_tag;

typedef union CMU_FC_SR_union_tag {    /* Status Register */
  vuint32 R;
  struct {
    vuint32 FLL:1;                   /* Frequency lower than low frequency reference threshold event status */
    vuint32 FHH:1;                   /* Frequency higher than high frequency reference threshold event status */
    vuint32 STATE:2;                 /* Module State */
    vuint32 RS:1;                    /* Run Status */
    vuint32 _unused_5:27;
  } B;
} CMU_FC_SR_tag;

typedef union CMU_FC_IER_union_tag {   /* Interrupt Enable Register */
  vuint32 R;
  struct {
    vuint32 FLLIE:1;                 /* Frequency Lower than Low Frequency Reference Threshold Synchronous Interrupt Enable */
    vuint32 FHHIE:1;                 /* Frequency Higher than High Frequency Reference Threshold Synchronous Interrupt Enable */
    vuint32 FLLAIE:1;                /* Frequency Lower than Low Frequency Reference Threshold Asynchronous Interrupt Enable */
    vuint32 FHHAIE:1;                /* Frequency Higher than High Frequency Reference Threshold Asynchronous Interrupt Enable */
    vuint32 _unused_4:28;
  } B;
} CMU_FC_IER_tag;

struct CMU_FC_tag {
  CMU_FC_GCR_tag GCR;                  /* Global Configuration Register */
  CMU_FC_RCCR_tag RCCR;                /* Reference Count Configuration Register */
  CMU_FC_HTCR_tag HTCR;                /* High Threshold Configuration Register */
  CMU_FC_LTCR_tag LTCR;                /* Low Threshold Configuration Register */
  CMU_FC_SR_tag SR;                    /* Status Register */
  CMU_FC_IER_tag IER;                  /* Interrupt Enable Register */
};

/* ============================================================================
   =============================== Module: CMU_FM =============================
   ============================================================================
   * @usage: sBoot
*/
typedef union CMU_FM_GCR_union_tag {   /* Global Configuration Register */
  vuint32 R;
  struct {
    vuint32 FME:1;                   /* Frequency Meter Enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} CMU_FM_GCR_tag;

typedef union CMU_FM_RCCR_union_tag {  /* Reference Count Configuration Register */
  vuint32 R;
  struct {
    vuint32 REF_CNT:16;              /* Reference Clock Count */
    vuint32 _unused_16:16;
  } B;
} CMU_FM_RCCR_tag;

typedef union CMU_FM_SR_union_tag {    /* Status Register */
  vuint32 R;
  struct {
    vuint32 FMC:1;                   /* Frequency Meter Operation Complete */
    vuint32 FMTO:1;                  /* Frequency Meter Time Out */
    vuint32 STATE:2;                 /* Module State */
    vuint32 RS:1;                    /* Run Status */
    vuint32 _unused_5:3;             /* Reserved */
    vuint32 MET_CNT:24;              /* Meter Clock Count */
  } B;
} CMU_FM_SR_tag;

typedef union CMU_FM_IER_union_tag {   /* Interrupt Enable Register */
  vuint32 R;
  struct {
    vuint32 FMCIE:1;                 /* Frequency Meter Complete Interrupt Enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} CMU_FM_IER_tag;

struct CMU_FM_tag {
  CMU_FM_GCR_tag GCR;                  /* Global Configuration Register */
  CMU_FM_RCCR_tag RCCR;                /* Reference Count Configuration Register */
  CMU_FM_SR_tag SR;                    /* Status Register */
  CMU_FM_IER_tag IER;                  /* Interrupt Enable Register */
};

/* ============================================================================
   =============================== Module: PFLASH =============================
   ============================================================================ */

typedef union PFLASH_PFCR_union_tag {  /* Platform Flash Memory Configuration 0 */
  vuint32 R;
  struct {
    vuint32 P0_CBFEN:1;              /* Port0 PFLASH Line Read Code Buffers Enable */
    vuint32 P0_DBFEN:1;              /* Port0 PFLASH Line Read Data Buffers Enable */
    vuint32 _unused_2:2;             /* Reserved */
    vuint32 P0_CPFEN:1;              /* Port0 Code Prefetch Enable */
    vuint32 P0_DPFEN:1;              /* Port0 Data Prefetch Enable */
    vuint32 _unused_6:26;            /* Reserved */
  } B;
} PFLASH_PFCR_tag;

typedef union PFLASH_PFCR4_union_tag { /* Platform Flash Memory Configuration 4 */
  vuint32 R;
  struct {
    vuint32 DERR_SUP:1;              /* Data Error Suppression */
    vuint32 BLK4_PS:3;               /* Block 4 Pipe Select */
    vuint32 _unused_4:3;             /* Reserved */
    vuint32 DMEEE:1;                 /* Disable Multi-Bit ECC Error Exception */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} PFLASH_PFCR4_tag;

typedef union PFLASH_PFAPR_union_tag { /* Platform Flash Memory Access Protection */
  vuint32 R;
  struct {
    vuint32 M15AP:2;                 /* Master n Access Protection */
    vuint32 M14AP:2;                 /* Master n Access Protection */
    vuint32 M13AP:2;                 /* Master n Access Protection */
    vuint32 M12AP:2;                 /* Master n Access Protection */
    vuint32 M11AP:2;                 /* Master n Access Protection */
    vuint32 M10AP:2;                 /* Master n Access Protection */
    vuint32 M9AP:2;                  /* Master n Access Protection */
    vuint32 M8AP:2;                  /* Master n Access Protection */
    vuint32 M7AP:2;                  /* Master n Access Protection */
    vuint32 M6AP:2;                  /* Master n Access Protection */
    vuint32 M5AP:2;                  /* Master n Access Protection */
    vuint32 M4AP:2;                  /* Master n Access Protection */
    vuint32 _unused_24:2;            /* Master n Access Protection */
    vuint32 M2AP:2;                  /* Master n Access Protection */
    vuint32 M1AP:2;                  /* Master n Access Protection */
    vuint32 M0AP:2;                  /* Master n Access Protection */
  } B;
} PFLASH_PFAPR_tag;

typedef union PFLASH_PFCPGM_PEADR_L_union_tag { /* Platform Flash Memory Program Erase Address Logical */
  vuint32 R;
  struct {
    vuint32 PEADR_L:32;              /* Program Erase Address Logical */
  } B;
} PFLASH_PFCPGM_PEADR_L_tag;

typedef union PFLASH_PFCPGM_PEADR_P_union_tag { /* Platform Flash Memory Program Erase Address Physical */
  vuint32 R;
  struct {
    vuint32 PEADR_P:32;              /* Program Erase Address Physical */
  } B;
} PFLASH_PFCPGM_PEADR_P_tag;

typedef union PFLASH_PFCPGM_XPEADR_L_union_tag { /* Platform Flash Memory Express Program Erase Address Logical */
  vuint32 R;
  struct {
    vuint32 XPEADR_L:32;             /* Express Program Erase Address Logical */
  } B;
} PFLASH_PFCPGM_XPEADR_L_tag;

typedef union PFLASH_PFCPGM_XPEADR_P_union_tag { /* Platform Flash Memory Express Program Erase Address Physical */
  vuint32 R;
  struct {
    vuint32 XPEADR_P:32;             /* Express Program Erase Address Physical */
  } B;
} PFLASH_PFCPGM_XPEADR_P_tag;

typedef union PFLASH_PFCBLK_SPELOCK_union_tag { /* Block n Sector Program Erase Lock */
  vuint32 R;
  struct {
    vuint32 SLCK:32;                 /* Sector Lock */
  } B;
} PFLASH_PFCBLK_SPELOCK_tag;

typedef union PFLASH_PFCBLKU_SPELOCK_union_tag { /* Block UTEST Sector Program Erase Lock */
  vuint32 R;
  struct {
    vuint32 SLCK:1;                  /* Sector Lock */
    vuint32 _unused_1:31;
  } B;
} PFLASH_PFCBLKU_SPELOCK_tag;

typedef union PFLASH_PFCBLK_SSPELOCK_union_tag { /* Block n Super Sector Program Erase Lock */
  vuint32 R;
  struct {
    vuint32 SSLCK:12;                /* Super Sector Lock */
    vuint32 _unused_12:20;
  } B;
} PFLASH_PFCBLK_SSPELOCK_tag;

typedef union PFLASH_PFCBLK_SETSLOCK_union_tag { /* Block n Set Sector Lock */
  vuint32 R;
  struct {
    vuint32 SETSLCK:32;
  } B;
} PFLASH_PFCBLK_SETSLOCK_tag;

typedef union PFLASH_PFCBLKU_SETSLOCK_union_tag { /* Block UTEST Set Sector Lock */
  vuint32 R;
  struct {
    vuint32 SETSLCK:1;               /* Set Sector Lock */
    vuint32 _unused_1:31;
  } B;
} PFLASH_PFCBLKU_SETSLOCK_tag;

typedef union PFLASH_PFCBLK_SSETSLOCK_union_tag { /* Block n Set Super Sector Lock */
  vuint32 R;
  struct {
    vuint32 SSETSLCK:12;             /* Set Super Sector Lock */
    vuint32 _unused_12:20;
  } B;
} PFLASH_PFCBLK_SSETSLOCK_tag;

typedef union PFLASH_PFCBLK_LOCKMASTER_S_union_tag { /* Block a Lock Master Sectorb */
  vuint32 R;
  struct {
    vuint32 LOCKMASTER_S:32;         /* Block a Lock Master Sectorb */
  } B;
} PFLASH_PFCBLK_LOCKMASTER_S_tag;

typedef union PFLASH_PFCBLKU_LOCKMASTER_S_union_tag { /* Block UTEST Lock Master Sector */
  vuint32 R;
  struct {
    vuint32 LOCKMASTER_S:8;          /* Lock Master Sector */
    vuint32 _unused_8:24;
  } B;
} PFLASH_PFCBLKU_LOCKMASTER_S_tag;

typedef union PFLASH_PFCBLKI_LOCKMASTER_SS_PFCBLK_LOCKMASTER_SS_union_tag { /* Block m Lock Master Super Sector n */
  vuint32 R;
  struct {
    vuint32 LOCKMASTER_SS:32;        /* Block a Lock Master Super Sectorb */
  } B;
} PFLASH_PFCBLKI_LOCKMASTER_SS_PFCBLK_LOCKMASTER_SS_tag;

typedef struct PFLASH_PFCBLKI_LOCKMASTER_SS_struct_tag {
  PFLASH_PFCBLKI_LOCKMASTER_SS_PFCBLK_LOCKMASTER_SS_tag PFCBLK_LOCKMASTER_SS[3]; /* Block m Lock Master Super Sector n */
  uint8 PFCBLKI_LOCKMASTER_SS_reserved0[4];
} PFLASH_PFCBLKI_LOCKMASTER_SS_tag;

struct PFLASH_tag {
  PFLASH_PFCR_tag PFCR[3];             /* Platform Flash Memory Configuration 0 */
  uint8 PFLASH_reserved0[4];
  PFLASH_PFCR4_tag PFCR4;              /* Platform Flash Memory Configuration 4 */
  PFLASH_PFAPR_tag PFAPR;              /* Platform Flash Memory Access Protection */
  uint8 PFLASH_reserved1[744];
  PFLASH_PFCPGM_PEADR_L_tag PFCPGM_PEADR_L; /* Platform Flash Memory Program Erase Address Logical */
  PFLASH_PFCPGM_PEADR_P_tag PFCPGM_PEADR_P; /* Platform Flash Memory Program Erase Address Physical */
  PFLASH_PFCPGM_XPEADR_L_tag PFCPGM_XPEADR_L; /* Platform Flash Memory Express Program Erase Address Logical */
  PFLASH_PFCPGM_XPEADR_P_tag PFCPGM_XPEADR_P; /* Platform Flash Memory Express Program Erase Address Physical */
  uint8 PFLASH_reserved2[48];
  PFLASH_PFCBLK_SPELOCK_tag PFCBLK_SPELOCK[5]; /* Block n Sector Program Erase Lock */
  uint8 PFLASH_reserved3[4];
  PFLASH_PFCBLKU_SPELOCK_tag PFCBLKU_SPELOCK[1]; /* Block UTEST Sector Program Erase Lock */
  PFLASH_PFCBLK_SSPELOCK_tag PFCBLK_SSPELOCK[4]; /* Block n Super Sector Program Erase Lock */
  uint8 PFLASH_reserved4[20];
  PFLASH_PFCBLK_SETSLOCK_tag PFCBLK_SETSLOCK[5]; /* Block n Set Sector Lock */
  uint8 PFLASH_reserved5[4];
  PFLASH_PFCBLKU_SETSLOCK_tag PFCBLKU_SETSLOCK[1]; /* Block UTEST Set Sector Lock */
  PFLASH_PFCBLK_SSETSLOCK_tag PFCBLK_SSETSLOCK[4]; /* Block n Set Super Sector Lock */
  uint8 PFLASH_reserved6[20];
  PFLASH_PFCBLK_LOCKMASTER_S_tag PFCBLK_LOCKMASTER_S[5][8]; /* Block a Lock Master Sectorb */
  uint8 PFLASH_reserved7[32];
  PFLASH_PFCBLKU_LOCKMASTER_S_tag PFCBLKU_LOCKMASTER_S[1]; /* Block UTEST Lock Master Sector */
  PFLASH_PFCBLKI_LOCKMASTER_SS_tag PFCBLKI_LOCKMASTER_SS[4];
};

/* ============================================================================
   =============================== Module: PIT ================================
   ============================================================================
   * @usage: sBoot
*/

typedef union PIT_MCR_union_tag {      /* PIT Module Control Register */
  vuint32 R;
  struct {
    vuint32 FRZ:1;                   /* Freeze */
    vuint32 MDIS:1;                  /* Module Disable for PIT */
    vuint32 MDIS_RTI:1;              /* Module Disable for RTI */
    vuint32 _unused_3:29;            /* Reserved */
  } B;
} PIT_MCR_tag;

typedef union PIT_LTMR64H_union_tag {  /* PIT Upper Lifetime Timer Register */
  vuint32 R;
  struct {
    vuint32 LTH:32;                  /* Life Timer value */
  } B;
} PIT_LTMR64H_tag;

typedef union PIT_LTMR64L_union_tag {  /* PIT Lower Lifetime Timer Register */
  vuint32 R;
  struct {
    vuint32 LTL:32;                  /* Life Timer value */
  } B;
} PIT_LTMR64L_tag;

typedef union PIT_RTI_LDVAL_STAT_union_tag { /* RTI Timer Load Value Sync Status Register */
  vuint32 R;
  struct {
    vuint32 RT_STAT:1;               /* RTI Timer Load Value Sync Status */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} PIT_RTI_LDVAL_STAT_tag;

typedef union PIT_RTI_LDVAL_union_tag { /* Timer Load Value Register */
  vuint32 R;
  struct {
    vuint32 TSV:32;                  /* Timer Start Value */
  } B;
} PIT_RTI_LDVAL_tag;

typedef union PIT_RTI_CVAL_union_tag { /* Current Timer Value Register */
  vuint32 R;
  struct {
    vuint32 TVL:32;                  /* Current Timer Value */
  } B;
} PIT_RTI_CVAL_tag;

typedef union PIT_RTI_TCTRL_union_tag { /* Timer Control Register */
  vuint32 R;
  struct {
    vuint32 TEN:1;                   /* Timer Enable Bit */
    vuint32 TIE:1;                   /* Timer Interrupt Enable */
    vuint32 CHN:1;                   /* Chain Mode */
    vuint32 _unused_3:29;            /* Reserved */
  } B;
} PIT_RTI_TCTRL_tag;

typedef union PIT_RTI_TFLG_union_tag { /* Timer Flag Register */
  vuint32 R;
  struct {
    vuint32 TIF:1;                   /* Timer Interrupt Flag */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} PIT_RTI_TFLG_tag;

typedef union PIT_TIMER_LDVAL_union_tag { /* Timer Load Value Register */
  vuint32 R;
  struct {
    vuint32 TSV:32;                  /* Timer Start Value */
  } B;
} PIT_TIMER_LDVAL_tag;

typedef union PIT_TIMER_CVAL_union_tag { /* Current Timer Value Register */
  vuint32 R;
  struct {
    vuint32 TVL:32;                  /* Current Timer Value */
  } B;
} PIT_TIMER_CVAL_tag;

typedef union PIT_TIMER_TCTRL_union_tag { /* Timer Control Register */
  vuint32 R;
  struct {
    vuint32 TEN:1;                   /* Timer Enable */
    vuint32 TIE:1;                   /* Timer Interrupt Enable */
    vuint32 CHN:1;                   /* Chain Mode */
    vuint32 _unused_3:29;            /* Reserved */
  } B;
} PIT_TIMER_TCTRL_tag;

typedef union PIT_TIMER_TFLG_union_tag { /* Timer Flag Register */
  vuint32 R;
  struct {
    vuint32 TIF:1;                   /* Timer Interrupt Flag */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} PIT_TIMER_TFLG_tag;

typedef struct PIT_TIMER_struct_tag {
  PIT_TIMER_LDVAL_tag LDVAL;           /* Timer Load Value Register */
  PIT_TIMER_CVAL_tag CVAL;             /* Current Timer Value Register */
  PIT_TIMER_TCTRL_tag TCTRL;           /* Timer Control Register */
  PIT_TIMER_TFLG_tag TFLG;             /* Timer Flag Register */
} PIT_TIMER_tag;

struct PIT_tag {
  PIT_MCR_tag MCR;                     /* PIT Module Control Register */
  uint8 PIT_reserved0[220];
  PIT_LTMR64H_tag LTMR64H;             /* PIT Upper Lifetime Timer Register */
  PIT_LTMR64L_tag LTMR64L;             /* PIT Lower Lifetime Timer Register */
  uint8 PIT_reserved1[4];
  PIT_RTI_LDVAL_STAT_tag RTI_LDVAL_STAT; /* RTI Timer Load Value Sync Status Register */
  PIT_RTI_LDVAL_tag RTI_LDVAL;         /* Timer Load Value Register */
  PIT_RTI_CVAL_tag RTI_CVAL;           /* Current Timer Value Register */
  PIT_RTI_TCTRL_tag RTI_TCTRL;         /* Timer Control Register */
  PIT_RTI_TFLG_tag RTI_TFLG;           /* Timer Flag Register */
  PIT_TIMER_tag TIMER[4];
};

/* ============================================================================
   =============================== Module: SPI ================================
   ============================================================================
   * @usage: sBoot
*/

typedef union SPI_VERID_union_tag {  /* Version ID Register */
  vuint32 R;
  struct {
    vuint32 FEATURE:16;              /* Module Identification Number */
    vuint32 MINOR:8;                 /* Minor Version Number */
    vuint32 MAJOR:8;                 /* Major Version Number */
  } B;
} SPI_VERID_tag;

typedef union SPI_PARAM_union_tag {  /* Parameter Register */
  vuint32 R;
  struct {
    vuint32 TXFIFO:8;                /* Transmit FIFO Size */
    vuint32 RXFIFO:8;                /* Receive FIFO Size */
    vuint32 PCSNUM:8;                /* PCS Number */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} SPI_PARAM_tag;

typedef union SPI_CR_union_tag {     /* Control Register */
  vuint32 R;
  struct {
    vuint32 MEN:1;                   /* Module Enable */
    vuint32 RST:1;                   /* Software Reset */
    vuint32 _unused_2:1;             /* Reserved */
    vuint32 DBGEN:1;                 /* Debug Enable */
    vuint32 _unused_4:4;             /* Reserved */
    vuint32 RTF:1;                   /* Reset Transmit FIFO */
    vuint32 RRF:1;                   /* Reset Receive FIFO */
    vuint32 _unused_10:22;           /* Reserved */
  } B;
} SPI_CR_tag;

typedef union SPI_SR_union_tag {     /* Status Register */
  vuint32 R;
  struct {
    vuint32 TDF:1;                   /* Transmit Data Flag */
    vuint32 RDF:1;                   /* Receive Data Flag */
    vuint32 _unused_2:6;             /* Reserved */
    vuint32 WCF:1;                   /* Word Complete Flag */
    vuint32 FCF:1;                   /* Frame Complete Flag */
    vuint32 TCF:1;                   /* Transfer Complete Flag */
    vuint32 TEF:1;                   /* Transmit Error Flag */
    vuint32 REF:1;                   /* Receive Error Flag */
    vuint32 DMF:1;                   /* Data Match Flag */
    vuint32 _unused_14:10;           /* Reserved */
    vuint32 MBF:1;                   /* Module Busy Flag */
    vuint32 _unused_25:7;            /* Reserved */
  } B;
} SPI_SR_tag;

typedef union SPI_IER_union_tag {    /* Interrupt Enable Register */
  vuint32 R;
  struct {
    vuint32 TDIE:1;                  /* Transmit Data Interrupt Enable */
    vuint32 RDIE:1;                  /* Receive Data Interrupt Enable */
    vuint32 _unused_2:6;             /* Reserved */
    vuint32 WCIE:1;                  /* Word Complete Interrupt Enable */
    vuint32 FCIE:1;                  /* Frame Complete Interrupt Enable */
    vuint32 TCIE:1;                  /* Transfer Complete Interrupt Enable */
    vuint32 TEIE:1;                  /* Transmit Error Interrupt Enable */
    vuint32 REIE:1;                  /* Receive Error Interrupt Enable */
    vuint32 DMIE:1;                  /* Data Match Interrupt Enable */
    vuint32 _unused_14:18;           /* Reserved */
  } B;
} SPI_IER_tag;

typedef union SPI_DER_union_tag {    /* DMA Enable Register */
  vuint32 R;
  struct {
    vuint32 TDDE:1;                  /* Transmit Data DMA Enable */
    vuint32 RDDE:1;                  /* Receive Data DMA Enable */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} SPI_DER_tag;

typedef union SPI_CFGR0_union_tag {  /* Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 HREN:1;                  /* Host Request Enable */
    vuint32 HRPOL:1;                 /* Host Request Polarity */
    vuint32 HRSEL:1;                 /* Host Request Select */
    vuint32 HRDIR:1;                 /* Host Request Direction */
    vuint32 _unused_4:4;             /* Reserved */
    vuint32 CIRFIFO:1;               /* Circular FIFO Enable */
    vuint32 RDMO:1;                  /* Receive Data Match Only */
    vuint32 _unused_10:22;           /* Reserved */
  } B;
} SPI_CFGR0_tag;

typedef union SPI_CFGR1_union_tag {  /* Configuration Register 1 */
  vuint32 R;
  struct {
    vuint32 MASTER:1;                /* Master Mode */
    vuint32 SAMPLE:1;                /* Sample Point */
    vuint32 AUTOPCS:1;               /* Automatic PCS */
    vuint32 NOSTALL:1;               /* No Stall */
    vuint32 PARTIAL:1;               /* Partial Enable */
    vuint32 _unused_5:3;             /* Reserved */
    vuint32 PCSPOL:8;                /* Peripheral Chip Select Polarity, merged from more bitFields with different positions or sizes */
    vuint32 MATCFG:3;                /* Match Configuration */
    vuint32 _unused_19:5;            /* Reserved */
    vuint32 PINCFG:2;                /* Pin Configuration */
    vuint32 OUTCFG:1;                /* Output Configuration */
    vuint32 PCSCFG:2;                /* Peripheral Chip Select Configuration, merged from more bitFields with different positions or sizes */
    vuint32 _unused_29:3;            /* Reserved */
  } B;
} SPI_CFGR1_tag;

typedef union SPI_DMR0_union_tag {   /* Data Match Register 0 */
  vuint32 R;
  struct {
    vuint32 MATCH0:32;               /* Match 0 Value */
  } B;
} SPI_DMR0_tag;

typedef union SPI_DMR1_union_tag {   /* Data Match Register 1 */
  vuint32 R;
  struct {
    vuint32 MATCH1:32;               /* Match 1 Value */
  } B;
} SPI_DMR1_tag;

typedef union SPI_CCR_union_tag {    /* Clock Configuration Register */
  vuint32 R;
  struct {
    vuint32 SCKDIV:8;                /* SCK Divider */
    vuint32 DBT:8;                   /* Delay Between Transfers */
    vuint32 PCSSCK:8;                /* PCS-to-SCK Delay */
    vuint32 SCKPCS:8;                /* SCK-to-PCS Delay */
  } B;
} SPI_CCR_tag;

typedef union SPI_CCR1_union_tag {   /* Clock Configuration Register 1 */
  vuint32 R;
  struct {
    vuint32 SCKSET:8;                /* SCK Setup */
    vuint32 SCKHLD:8;                /* SCK Hold */
    vuint32 PCSPCS:8;                /* PCS to PCS delay */
    vuint32 SCKSCK:8;                /* SCK Inter-Frame Delay */
  } B;
} SPI_CCR1_tag;

typedef union SPI_FCR_union_tag {    /* The FIFO Control register contains the RXWATER and TXWATER control fields. */
  vuint32 R;
  struct {
    vuint32 TXWATER:2;               /* Transmit FIFO Watermark */
    vuint32 _unused_2:6;             /* Reserved */
    vuint32 _unused_8:8;             /* Reserved */
    vuint32 RXWATER:2;               /* Receive FIFO Watermark */
    vuint32 _unused_18:6;            /* Reserved */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} SPI_FCR_tag;

typedef union SPI_FSR_union_tag {    /* FIFO Status Register */
  vuint32 R;
  struct {
    vuint32 TXCOUNT:3;               /* Transmit FIFO Count */
    vuint32 _unused_3:5;             /* Reserved */
    vuint32 _unused_8:8;             /* Reserved */
    vuint32 RXCOUNT:3;               /* Receive FIFO Count */
    vuint32 _unused_19:5;            /* Reserved */
    vuint32 _unused_24:8;            /* Reserved */
  } B;
} SPI_FSR_tag;

typedef union SPI_TCR_union_tag {    /* Transmit Command Register */
  vuint32 R;
  struct {
    vuint32 FRAMESZ:12;              /* Frame Size */
    vuint32 _unused_12:4;            /* Reserved. Software should only write zero to this field. */
    vuint32 WIDTH:2;                 /* Transfer Width */
    vuint32 TXMSK:1;                 /* Transmit Data Mask */
    vuint32 RXMSK:1;                 /* Receive Data Mask */
    vuint32 CONTC:1;                 /* Continuing Command */
    vuint32 CONT:1;                  /* Continuous Transfer */
    vuint32 BYSW:1;                  /* Byte Swap */
    vuint32 LSBF:1;                  /* LSB First */
    vuint32 PCS:3;                   /* Peripheral Chip Select, merged from more bitFields with different positions or sizes */
    vuint32 PRESCALE:3;              /* Prescaler Value */
    vuint32 CPHA:1;                  /* Clock Phase */
    vuint32 CPOL:1;                  /* Clock Polarity */
  } B;
} SPI_TCR_tag;

typedef union SPI_TDR_union_tag {    /* Transmit Data Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Transmit Data */
  } B;
} SPI_TDR_tag;

typedef union SPI_RSR_union_tag {    /* Receive Status Register */
  vuint32 R;
  struct {
    vuint32 SOF:1;                   /* Start Of Frame */
    vuint32 RXEMPTY:1;               /* RX FIFO Empty */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} SPI_RSR_tag;

typedef union SPI_RDR_union_tag {    /* Receive Data Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Receive Data */
  } B;
} SPI_RDR_tag;

typedef union SPI_RDROR_union_tag {  /* Receive Data Read Only Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Receive Data */
  } B;
} SPI_RDROR_tag;

typedef union SPI_TCBR_union_tag {   /* Transmit Command Burst Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Command Data */
  } B;
} SPI_TCBR_tag;

typedef union SPI_TDBR_union_tag {   /* Transmit Data Burst Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Data */
  } B;
} SPI_TDBR_tag;

typedef union SPI_RDBR_union_tag {   /* Receive Data Burst Register */
  vuint32 R;
  struct {
    vuint32 DATA:32;                 /* Data */
  } B;
} SPI_RDBR_tag;

struct SPI_tag {
  SPI_VERID_tag VERID;               /* Version ID Register */
  SPI_PARAM_tag PARAM;               /* Parameter Register */
  uint8 SPI_reserved0[8];
  SPI_CR_tag CR;                     /* Control Register */
  SPI_SR_tag SR;                     /* Status Register */
  SPI_IER_tag IER;                   /* Interrupt Enable Register */
  SPI_DER_tag DER;                   /* DMA Enable Register */
  SPI_CFGR0_tag CFGR0;               /* Configuration Register 0 */
  SPI_CFGR1_tag CFGR1;               /* Configuration Register 1 */
  uint8 SPI_reserved1[8];
  SPI_DMR0_tag DMR0;                 /* Data Match Register 0 */
  SPI_DMR1_tag DMR1;                 /* Data Match Register 1 */
  uint8 SPI_reserved2[8];
  SPI_CCR_tag CCR;                   /* Clock Configuration Register */
  SPI_CCR1_tag CCR1;                 /* Clock Configuration Register 1 */
  uint8 SPI_reserved3[16];
  SPI_FCR_tag FCR;                   /* The FIFO Control register contains the RXWATER and TXWATER control fields. */
  SPI_FSR_tag FSR;                   /* FIFO Status Register */
  SPI_TCR_tag TCR;                   /* Transmit Command Register */
  SPI_TDR_tag TDR;                   /* Transmit Data Register */
  uint8 SPI_reserved4[8];
  SPI_RSR_tag RSR;                   /* Receive Status Register */
  SPI_RDR_tag RDR;                   /* Receive Data Register */
  SPI_RDROR_tag RDROR;               /* Receive Data Read Only Register */
  uint8 SPI_reserved5[896];
  SPI_TCBR_tag TCBR;                 /* Transmit Command Burst Register */
  SPI_TDBR_tag TDBR;                 /* Transmit Data Burst Register */
  uint8 SPI_reserved6[508];
  SPI_RDBR_tag RDBR;                 /* Receive Data Burst Register */
};

/* ============================================================================
   =============================== Module: FLEXCAN ============================
   ============================================================================
   * @usage: sBoot
*/

typedef union FLEXCAN_MCR_union_tag {  /* Module Configuration register */
  vuint32 R;
  struct {
    vuint32 MAXMB:7;                 /* Number Of The Last Message Buffer */
    vuint32 _unused_7:1;             /* Reserved */
    vuint32 IDAM:2;                  /* ID Acceptance Mode */
    vuint32 _unused_10:1;            /* Reserved */
    vuint32 FDEN:1;                  /* CAN FD operation enable */
    vuint32 AEN:1;                   /* Abort Enable */
    vuint32 LPRIOEN:1;               /* Local Priority Enable */
    vuint32 _unused_14:1;            /* Reserved */
    vuint32 DMA:1;                   /* DMA Enable */
    vuint32 IRMQ:1;                  /* Individual Rx Masking And Queue Enable */
    vuint32 SRXDIS:1;                /* Self Reception Disable */
    vuint32 _unused_18:1;            /* Reserved */
    vuint32 _unused_19:1;            /* Reserved */
    vuint32 LPMACK:1;                /* Low-Power Mode Acknowledge */
    vuint32 WRNEN:1;                 /* Warning Interrupt Enable */
    vuint32 _unused_22:1;            /* Reserved */
    vuint32 SUPV:1;                  /* Supervisor Mode */
    vuint32 FRZACK:1;                /* Freeze Mode Acknowledge */
    vuint32 SOFTRST:1;               /* Soft Reset */
    vuint32 _unused_26:1;            /* Reserved */
    vuint32 NOTRDY:1;                /* FlexCAN Not Ready */
    vuint32 HALT:1;                  /* Halt FlexCAN */
    vuint32 RFEN:1;                  /* Rx FIFO Enable */
    vuint32 FRZ:1;                   /* Freeze Enable */
    vuint32 MDIS:1;                  /* Module Disable */
  } B;
} FLEXCAN_MCR_tag;

typedef union FLEXCAN_CTRL1_union_tag { /* Control 1 register */
  vuint32 R;
  struct {
    vuint32 PROPSEG:3;               /* Propagation Segment */
    vuint32 LOM:1;                   /* Listen-Only Mode */
    vuint32 LBUF:1;                  /* Lowest Buffer Transmitted First */
    vuint32 TSYN:1;                  /* Timer Sync */
    vuint32 BOFFREC:1;               /* Bus Off Recovery */
    vuint32 SMP:1;                   /* CAN Bit Sampling */
    vuint32 _unused_8:1;             /* Reserved */
    vuint32 _unused_9:1;             /* Reserved */
    vuint32 RWRNMSK:1;               /* Rx Warning Interrupt Mask */
    vuint32 TWRNMSK:1;               /* Tx Warning Interrupt Mask */
    vuint32 LPB:1;                   /* Loop Back Mode */
    vuint32 _unused_13:1;            /* Reserved */
    vuint32 ERRMSK:1;                /* Error Interrupt Mask */
    vuint32 BOFFMSK:1;               /* Bus Off Interrupt Mask */
    vuint32 PSEG2:3;                 /* Phase Segment 2 */
    vuint32 PSEG1:3;                 /* Phase Segment 1 */
    vuint32 RJW:2;                   /* Resync Jump Width */
    vuint32 PRESDIV:8;               /* Prescaler Division Factor */
  } B;
} FLEXCAN_CTRL1_tag;

typedef union FLEXCAN_TIMER_union_tag { /* Free Running Timer */
  vuint32 R;
  struct {
    vuint32 TIMER:16;                /* Timer Value */
    vuint32 _unused_16:16;           /* Reserved */
  } B;
} FLEXCAN_TIMER_tag;

typedef union FLEXCAN_RXMGMASK_union_tag { /* Rx Mailboxes Global Mask register */
  vuint32 R;
  struct {
    vuint32 MG:32;                   /* Rx Mailboxes Global Mask Bits */
  } B;
} FLEXCAN_RXMGMASK_tag;

typedef union FLEXCAN_RX14MASK_union_tag { /* Rx 14 Mask register */
  vuint32 R;
  struct {
    vuint32 RX14M:32;                /* Rx Buffer 14 Mask Bits */
  } B;
} FLEXCAN_RX14MASK_tag;

typedef union FLEXCAN_RX15MASK_union_tag { /* Rx 15 Mask register */
  vuint32 R;
  struct {
    vuint32 RX15M:32;                /* Rx Buffer 15 Mask Bits */
  } B;
} FLEXCAN_RX15MASK_tag;

typedef union FLEXCAN_ECR_union_tag {  /* Error Counter */
  vuint32 R;
  struct {
    vuint32 TXERRCNT:8;              /* Transmit Error Counter */
    vuint32 RXERRCNT:8;              /* Receive Error Counter */
    vuint32 TXERRCNT_FAST:8;         /* Transmit Error Counter for fast bits */
    vuint32 RXERRCNT_FAST:8;         /* Receive Error Counter for fast bits */
  } B;
} FLEXCAN_ECR_tag;

typedef union FLEXCAN_ESR1_union_tag { /* Error and Status 1 register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;             /* Reserved */
    vuint32 ERRINT:1;                /* Error Interrupt */
    vuint32 BOFFINT:1;               /* Bus Off Interrupt */
    vuint32 RX:1;                    /* FlexCAN In Reception */
    vuint32 FLTCONF:2;               /* Fault Confinement State */
    vuint32 TX:1;                    /* FlexCAN In Transmission */
    vuint32 IDLE:1;                  /* IDLE */
    vuint32 RXWRN:1;                 /* Rx Error Warning */
    vuint32 TXWRN:1;                 /* TX Error Warning */
    vuint32 STFERR:1;                /* Stuffing Error */
    vuint32 FRMERR:1;                /* Form Error */
    vuint32 CRCERR:1;                /* Cyclic Redundancy Check Error */
    vuint32 ACKERR:1;                /* Acknowledge Error */
    vuint32 BIT0ERR:1;               /* Bit0 Error */
    vuint32 BIT1ERR:1;               /* Bit1 Error */
    vuint32 RWRNINT:1;               /* Rx Warning Interrupt Flag */
    vuint32 TWRNINT:1;               /* Tx Warning Interrupt Flag */
    vuint32 SYNCH:1;                 /* CAN Synchronization Status */
    vuint32 BOFFDONEINT:1;           /* Bus Off Done Interrupt */
    vuint32 ERRINT_FAST:1;           /* Error interrupt for errors detected in Data Phase of CAN FD frames with BRS bit set */
    vuint32 ERROVR:1;                /* Error Overrun */
    vuint32 _unused_22:4;            /* Reserved */
    vuint32 STFERR_FAST:1;           /* Stuffing Error in the Data Phase of CAN FD frames with the BRS bit set */
    vuint32 FRMERR_FAST:1;           /* Form Error in the Data Phase of CAN FD frames with the BRS bit set */
    vuint32 CRCERR_FAST:1;           /* Cyclic Redundancy Check Error in the CRC field of CAN FD frames with the BRS bit set */
    vuint32 _unused_29:1;            /* Reserved */
    vuint32 BIT0ERR_FAST:1;          /* Bit0 Error in the Data Phase of CAN FD frames with the BRS bit set */
    vuint32 BIT1ERR_FAST:1;          /* Bit1 Error in the Data Phase of CAN FD frames with the BRS bit set */
  } B;
} FLEXCAN_ESR1_tag;

typedef union FLEXCAN_IMASK2_union_tag { /* Interrupt Masks 2 register */
  vuint32 R;
  struct {
    vuint32 BUF63TO32M:32;           /* Buffer MBi Mask */
  } B;
} FLEXCAN_IMASK2_tag;

typedef union FLEXCAN_IMASK1_union_tag { /* Interrupt Masks 1 register */
  vuint32 R;
  struct {
    vuint32 BUF31TO0M:32;            /* Buffer MBi Mask */
  } B;
} FLEXCAN_IMASK1_tag;

typedef union FLEXCAN_IFLAG2_union_tag { /* Interrupt Flags 2 register */
  vuint32 R;
  struct {
    vuint32 BUF63TO32I:32;           /* Buffer MBi Interrupt */
  } B;
} FLEXCAN_IFLAG2_tag;

typedef union FLEXCAN_IFLAG1_union_tag { /* Interrupt Flags 1 register */
  vuint32 R;
  struct {
    vuint32 BUF0I:1;                 /* Buffer MB0 Interrupt Or Clear FIFO bit */
    vuint32 BUF4TO1I:4;              /* Buffer MBi Interrupt Or Reserved */
    vuint32 BUF5I:1;                 /* Buffer MB5 Interrupt Or Frames available in Rx FIFO */
    vuint32 BUF6I:1;                 /* Buffer MB6 Interrupt Or Rx FIFO Warning */
    vuint32 BUF7I:1;                 /* Buffer MB7 Interrupt Or Rx FIFO Overflow */
    vuint32 BUF31TO8I:24;            /* Buffer MBi Interrupt */
  } B;
} FLEXCAN_IFLAG1_tag;

typedef union FLEXCAN_CTRL2_union_tag { /* Control 2 register */
  vuint32 R;
  struct {
    vuint32 _unused_0:6;             /* Reserved */
    vuint32 TSTAMPCAP:2;             /* Time Stamp Capture Point */
    vuint32 MBTSBASE:2;              /* Message Buffer Time Stamp Base */
    vuint32 _unused_10:1;            /* Reserved */
    vuint32 EDFLTDIS:1;              /* Edge Filter Disable */
    vuint32 ISOCANFDEN:1;            /* ISO CAN FD Enable */
    vuint32 BTE:1;                   /* Bit Timing Expansion enable */
    vuint32 PREXCEN:1;               /* Protocol Exception Enable */
    vuint32 TIMER_SRC:1;             /* Timer Source */
    vuint32 EACEN:1;                 /* Entire Frame Arbitration Field Comparison Enable For Rx Mailboxes */
    vuint32 RRS:1;                   /* Remote Request Storing */
    vuint32 MRP:1;                   /* Mailboxes Reception Priority */
    vuint32 TASD:5;                  /* Tx Arbitration Start Delay */
    vuint32 RFFN:4;                  /* Number Of Rx FIFO Filters */
    vuint32 WRMFRZ:1;                /* Write-Access To Memory In Freeze Mode */
    vuint32 ECRWRE:1;                /* Error-correction Configuration Register Write Enable */
    vuint32 BOFFDONEMSK:1;           /* Bus Off Done Interrupt Mask */
    vuint32 ERRMSK_FAST:1;           /* Error Interrupt Mask for errors detected in the data phase of fast CAN FD frames */
  } B;
} FLEXCAN_CTRL2_tag;

typedef union FLEXCAN_ESR2_union_tag { /* Error and Status 2 register */
  vuint32 R;
  struct {
    vuint32 _unused_0:13;            /* Reserved */
    vuint32 IMB:1;                   /* Inactive Mailbox */
    vuint32 VPS:1;                   /* Valid Priority Status */
    vuint32 _unused_15:1;            /* Reserved */
    vuint32 LPTM:7;                  /* Lowest Priority Tx Mailbox */
    vuint32 _unused_23:9;            /* Reserved */
  } B;
} FLEXCAN_ESR2_tag;

typedef union FLEXCAN_CRCR_union_tag { /* CRC register */
  vuint32 R;
  struct {
    vuint32 TXCRC:15;                /* Transmitted CRC value */
    vuint32 _unused_15:1;            /* Reserved */
    vuint32 MBCRC:7;                 /* CRC Mailbox */
    vuint32 _unused_23:9;            /* Reserved */
  } B;
} FLEXCAN_CRCR_tag;

typedef union FLEXCAN_RXFGMASK_union_tag { /* Rx FIFO Global Mask register */
  vuint32 R;
  struct {
    vuint32 FGM:32;                  /* Rx FIFO Global Mask Bits */
  } B;
} FLEXCAN_RXFGMASK_tag;

typedef union FLEXCAN_RXFIR_union_tag { /* Rx FIFO Information register */
  vuint32 R;
  struct {
    vuint32 IDHIT:9;                 /* Identifier Acceptance Filter Hit Indicator */
    vuint32 _unused_9:23;            /* Reserved */
  } B;
} FLEXCAN_RXFIR_tag;

typedef union FLEXCAN_CBT_union_tag {  /* CAN Bit Timing register */
  vuint32 R;
  struct {
    vuint32 EPSEG2:5;                /* Extended Phase Segment 2 */
    vuint32 EPSEG1:5;                /* Extended Phase Segment 1 */
    vuint32 EPROPSEG:6;              /* Extended Propagation Segment */
    vuint32 ERJW:5;                  /* Extended Resync Jump Width */
    vuint32 EPRESDIV:10;             /* Extended Prescaler Division Factor */
    vuint32 BTF:1;                   /* Bit Timing Format Enable */
  } B;
} FLEXCAN_CBT_tag;

typedef union FLEXCAN_RXIMR_union_tag { /* Rx Individual Mask registers */
  vuint32 R;
  struct {
    vuint32 MI:32;                   /* Individual Mask Bits */
  } B;
} FLEXCAN_RXIMR_tag;

typedef union FLEXCAN_MECR_union_tag { /* Memory Error Control register */
  vuint32 R;
  struct {
    vuint32 _unused_0:7;             /* Reserved */
    vuint32 NCEFAFRZ:1;              /* Non-Correctable Errors In FlexCAN Access Put Device In Freeze Mode */
    vuint32 ECCDIS:1;                /* Error Correction Disable */
    vuint32 RERRDIS:1;               /* Error Report Disable */
    vuint32 _unused_10:3;            /* Reserved */
    vuint32 EXTERRIE:1;              /* Extended Error Injection Enable */
    vuint32 FAERRIE:1;               /* FlexCAN Access Error Injection Enable */
    vuint32 HAERRIE:1;               /* Host Access Error Injection Enable */
    vuint32 CEI_MSK:1;               /* Correctable Errors Interrupt Mask */
    vuint32 _unused_17:1;            /* Reserved */
    vuint32 FANCEI_MSK:1;            /* FlexCAN Access With Non-Correctable Errors Interrupt Mask */
    vuint32 HANCEI_MSK:1;            /* Host Access With Non-Correctable Errors Interrupt Mask */
    vuint32 _unused_20:11;           /* Reserved */
    vuint32 ECRWRDIS:1;              /* Error Configuration Register Write Disable */
  } B;
} FLEXCAN_MECR_tag;

typedef union FLEXCAN_ERRIAR_union_tag { /* Error Injection Address register */
  vuint32 R;
  struct {
    vuint32 INJADDR_L:2;             /* Error Injection Address Low */
    vuint32 INJADDR_H:12;            /* Error Injection Address High */
    vuint32 _unused_14:18;           /* Reserved */
  } B;
} FLEXCAN_ERRIAR_tag;

typedef union FLEXCAN_ERRIDPR_union_tag { /* Error Injection Data Pattern register */
  vuint32 R;
  struct {
    vuint32 DFLIP:32;                /* Data flip pattern */
  } B;
} FLEXCAN_ERRIDPR_tag;

typedef union FLEXCAN_ERRIPPR_union_tag { /* Error Injection Parity Pattern register */
  vuint32 R;
  struct {
    vuint32 PFLIP0:5;                /* Parity Flip Pattern For Byte 0 (Least Significant) */
    vuint32 _unused_5:3;             /* Reserved */
    vuint32 PFLIP1:5;                /* Parity Flip Pattern For Byte 1 */
    vuint32 _unused_13:3;            /* Reserved */
    vuint32 PFLIP2:5;                /* Parity Flip Pattern For Byte 2 */
    vuint32 _unused_21:3;            /* Reserved */
    vuint32 PFLIP3:5;                /* Parity Flip Pattern For Byte 3 (most significant) */
    vuint32 _unused_29:3;            /* Reserved */
  } B;
} FLEXCAN_ERRIPPR_tag;

typedef union FLEXCAN_RERRAR_union_tag { /* Error Report Address register */
  vuint32 R;
  struct {
    vuint32 ERRADDR:14;              /* Address Where Error Detected */
    vuint32 _unused_14:2;            /* Reserved */
    vuint32 SAID:3;                  /* SAID */
    vuint32 _unused_19:5;            /* Reserved */
    vuint32 NCE:1;                   /* Non-Correctable Error */
    vuint32 _unused_25:7;            /* Reserved */
  } B;
} FLEXCAN_RERRAR_tag;

typedef union FLEXCAN_RERRDR_union_tag { /* Error Report Data register */
  vuint32 R;
  struct {
    vuint32 RDATA:32;                /* Raw data word read from memory with error */
  } B;
} FLEXCAN_RERRDR_tag;

typedef union FLEXCAN_RERRSYNR_union_tag { /* Error Report Syndrome register */
  vuint32 R;
  struct {
    vuint32 SYND0:5;                 /* Error Syndrome For Byte 0 (least significant) */
    vuint32 _unused_5:2;             /* Reserved */
    vuint32 BE0:1;                   /* Byte Enabled For Byte 0 (least significant) */
    vuint32 SYND1:5;                 /* Error Syndrome for Byte 1 */
    vuint32 _unused_13:2;            /* Reserved */
    vuint32 BE1:1;                   /* Byte Enabled For Byte 1 */
    vuint32 SYND2:5;                 /* Error Syndrome For Byte 2 */
    vuint32 _unused_21:2;            /* Reserved */
    vuint32 BE2:1;                   /* Byte Enabled For Byte 2 */
    vuint32 SYND3:5;                 /* Error Syndrome For Byte 3 (most significant) */
    vuint32 _unused_29:2;            /* Reserved */
    vuint32 BE3:1;                   /* Byte Enabled For Byte 3 (most significant) */
  } B;
} FLEXCAN_RERRSYNR_tag;

typedef union FLEXCAN_ERRSR_union_tag { /* Error Status register */
  vuint32 R;
  struct {
    vuint32 CEIOF:1;                 /* Correctable Error Interrupt Overrun Flag */
    vuint32 _unused_1:1;             /* Reserved */
    vuint32 FANCEIOF:1;              /* FlexCAN Access With Non-Correctable Error Interrupt Overrun Flag */
    vuint32 HANCEIOF:1;              /* Host Access With Non-Correctable Error Interrupt Overrun Flag */
    vuint32 _unused_4:12;            /* Reserved */
    vuint32 CEIF:1;                  /* Correctable Error Interrupt Flag */
    vuint32 _unused_17:1;            /* Reserved */
    vuint32 FANCEIF:1;               /* FlexCAN Access With Non-Correctable Error Interrupt Flag */
    vuint32 HANCEIF:1;               /* Host Access With Non-Correctable Error Interrupt Flag */
    vuint32 _unused_20:12;           /* Reserved */
  } B;
} FLEXCAN_ERRSR_tag;

typedef union FLEXCAN_EPRS_union_tag { /* Enhanced CAN Bit Timing Prescalers */
  vuint32 R;
  struct {
    vuint32 ENPRESDIV:10;            /* Extended Nominal Prescaler Division Factor */
    vuint32 _unused_10:6;            /* Reserved. */
    vuint32 EDPRESDIV:10;            /* Extended Data Phase Prescaler Division Factor */
    vuint32 _unused_26:6;
  } B;
} FLEXCAN_EPRS_tag;

typedef union FLEXCAN_ENCBT_union_tag { /* Enhanced Nominal CAN Bit Timing */
  vuint32 R;
  struct {
    vuint32 NTSEG1:8;                /* Nominal Time Segment 1 */
    vuint32 _unused_8:4;
    vuint32 NTSEG2:7;                /* Nominal Time Segment 2 */
    vuint32 _unused_19:3;
    vuint32 NRJW:7;                  /* Nominal Resynchronization Jump Width */
    vuint32 _unused_29:3;
  } B;
} FLEXCAN_ENCBT_tag;

typedef union FLEXCAN_EDCBT_union_tag { /* Enhanced Data Phase CAN bit Timing */
  vuint32 R;
  struct {
    vuint32 DTSEG1:5;                /* Data Phase Segment 1 */
    vuint32 _unused_5:7;
    vuint32 DTSEG2:4;                /* Data Phase Time Segment 2 */
    vuint32 _unused_16:6;
    vuint32 DRJW:4;                  /* Data Phase Resynchronization Jump Width */
    vuint32 _unused_26:6;
  } B;
} FLEXCAN_EDCBT_tag;

typedef union FLEXCAN_ETDC_union_tag { /* Enhanced Transceiver Delay Compensation */
  vuint32 R;
  struct {
    vuint32 ETDCVAL:8;               /* Enhanced Transceiver Delay Compensation Value */
    vuint32 _unused_8:7;
    vuint32 ETDCFAIL:1;              /* Transceiver Delay Compensation Fail */
    vuint32 ETDCOFF:7;               /* Enhanced Transceiver Delay Compensation Offset */
    vuint32 _unused_23:7;
    vuint32 TDMDIS:1;                /* Transceiver Delay Measurement Disable */
    vuint32 ETDCEN:1;                /* Transceiver Delay Compensation Enable */
  } B;
} FLEXCAN_ETDC_tag;

typedef union FLEXCAN_FDCTRL_union_tag { /* CAN FD Control register */
  vuint32 R;
  struct {
    vuint32 TDCVAL:6;                /* Transceiver Delay Compensation Value */
    vuint32 _unused_6:2;             /* Reserved */
    vuint32 TDCOFF:5;                /* Transceiver Delay Compensation Offset */
    vuint32 _unused_13:1;            /* Reserved */
    vuint32 TDCFAIL:1;               /* Transceiver Delay Compensation Fail */
    vuint32 TDCEN:1;                 /* Transceiver Delay Compensation Enable */
    vuint32 MBDSR0:2;                /* Message Buffer Data Size for Region 0 */
    vuint32 _unused_18:1;            /* Reserved */
    vuint32 MBDSR1:2;                /* Message Buffer Data Size for Region 1 */
    vuint32 _unused_21:10;           /* Reserved */
    vuint32 FDRATE:1;                /* Bit Rate Switch Enable */
  } B;
} FLEXCAN_FDCTRL_tag;

typedef union FLEXCAN_FDCBT_union_tag { /* CAN FD Bit Timing register */
  vuint32 R;
  struct {
    vuint32 FPSEG2:3;                /* Fast Phase Segment 2 */
    vuint32 _unused_3:2;             /* Reserved */
    vuint32 FPSEG1:3;                /* Fast Phase Segment 1 */
    vuint32 _unused_8:2;             /* Reserved */
    vuint32 FPROPSEG:5;              /* Fast Propagation Segment */
    vuint32 _unused_15:1;            /* Reserved */
    vuint32 FRJW:3;                  /* Fast Resync Jump Width */
    vuint32 _unused_19:1;            /* Reserved */
    vuint32 FPRESDIV:10;             /* Fast Prescaler Division Factor */
    vuint32 _unused_30:2;            /* Reserved */
  } B;
} FLEXCAN_FDCBT_tag;

typedef union FLEXCAN_FDCRC_union_tag { /* CAN FD CRC register */
  vuint32 R;
  struct {
    vuint32 FD_TXCRC:21;             /* Extended Transmitted CRC value */
    vuint32 _unused_21:3;            /* Reserved */
    vuint32 FD_MBCRC:7;              /* CRC Mailbox Number for FD_TXCRC */
    vuint32 _unused_31:1;            /* Reserved */
  } B;
} FLEXCAN_FDCRC_tag;

typedef union FLEXCAN_HR_TIME_STAMP_union_tag { /* High Resolution Time Stamp */
  vuint32 R;
  struct {
    vuint32 TS:32;                   /* High Resolution Time Stamp */
  } B;
} FLEXCAN_HR_TIME_STAMP_tag;

struct FLEXCAN_tag {
  FLEXCAN_MCR_tag MCR;                 /* Module Configuration register */
  FLEXCAN_CTRL1_tag CTRL1;             /* Control 1 register */
  FLEXCAN_TIMER_tag TIMER;             /* Free Running Timer */
  uint8 FLEXCAN_reserved0[4];
  FLEXCAN_RXMGMASK_tag RXMGMASK;       /* Rx Mailboxes Global Mask register */
  FLEXCAN_RX14MASK_tag RX14MASK;       /* Rx 14 Mask register */
  FLEXCAN_RX15MASK_tag RX15MASK;       /* Rx 15 Mask register */
  FLEXCAN_ECR_tag ECR;                 /* Error Counter */
  FLEXCAN_ESR1_tag ESR1;               /* Error and Status 1 register */
  FLEXCAN_IMASK2_tag IMASK2;           /* Interrupt Masks 2 register */
  FLEXCAN_IMASK1_tag IMASK1;           /* Interrupt Masks 1 register */
  FLEXCAN_IFLAG2_tag IFLAG2;           /* Interrupt Flags 2 register */
  FLEXCAN_IFLAG1_tag IFLAG1;           /* Interrupt Flags 1 register */
  FLEXCAN_CTRL2_tag CTRL2;             /* Control 2 register */
  FLEXCAN_ESR2_tag ESR2;               /* Error and Status 2 register */
  uint8 FLEXCAN_reserved1[8];
  FLEXCAN_CRCR_tag CRCR;               /* CRC register */
  FLEXCAN_RXFGMASK_tag RXFGMASK;       /* Rx FIFO Global Mask register */
  FLEXCAN_RXFIR_tag RXFIR;             /* Rx FIFO Information register */
  FLEXCAN_CBT_tag CBT;                 /* CAN Bit Timing register */
  uint8 FLEXCAN_reserved2[2092];
  FLEXCAN_RXIMR_tag RXIMR[64];         /* Rx Individual Mask registers */
  uint8 FLEXCAN_reserved3[352];
  FLEXCAN_MECR_tag MECR;               /* Memory Error Control register */
  FLEXCAN_ERRIAR_tag ERRIAR;           /* Error Injection Address register */
  FLEXCAN_ERRIDPR_tag ERRIDPR;         /* Error Injection Data Pattern register */
  FLEXCAN_ERRIPPR_tag ERRIPPR;         /* Error Injection Parity Pattern register */
  FLEXCAN_RERRAR_tag RERRAR;           /* Error Report Address register */
  FLEXCAN_RERRDR_tag RERRDR;           /* Error Report Data register */
  FLEXCAN_RERRSYNR_tag RERRSYNR;       /* Error Report Syndrome register */
  FLEXCAN_ERRSR_tag ERRSR;             /* Error Status register */
  uint8 FLEXCAN_reserved4[240];
  FLEXCAN_EPRS_tag EPRS;               /* Enhanced CAN Bit Timing Prescalers */
  FLEXCAN_ENCBT_tag ENCBT;             /* Enhanced Nominal CAN Bit Timing */
  FLEXCAN_EDCBT_tag EDCBT;             /* Enhanced Data Phase CAN bit Timing */
  FLEXCAN_ETDC_tag ETDC;               /* Enhanced Transceiver Delay Compensation */
  FLEXCAN_FDCTRL_tag FDCTRL;           /* CAN FD Control register */
  FLEXCAN_FDCBT_tag FDCBT;             /* CAN FD Bit Timing register */
  FLEXCAN_FDCRC_tag FDCRC;             /* CAN FD CRC register */
  uint8 FLEXCAN_reserved5[36];
  FLEXCAN_HR_TIME_STAMP_tag HR_TIME_STAMP[64]; /* High Resolution Time Stamp */
};

/* ============================================================================
   =============================== Module: INTM ===============================
   ============================================================================ */

typedef union INTM_INTM_MM_union_tag { /* Monitor Mode */
  vuint32 R;
  struct {
    vuint32 MM:1;                    /* Enable */
    vuint32 _unused_1:31;
  } B;
} INTM_INTM_MM_tag;

typedef union INTM_INTM_IACK_union_tag { /* Interrupt Acknowledge */
  vuint32 R;
  struct {
    vuint32 IRQ:10;
    vuint32 _unused_10:22;
  } B;
} INTM_INTM_IACK_tag;

typedef union INTM_MON_INTM_IRQSEL_union_tag { /* Interrupt Request Select 0 */
  vuint32 R;
  struct {
    vuint32 IRQ:10;
    vuint32 _unused_10:22;
  } B;
} INTM_MON_INTM_IRQSEL_tag;

typedef union INTM_MON_INTM_LATENCY_union_tag { /* LATENCY0 */
  vuint32 R;
  struct {
    vuint32 LAT:24;
    vuint32 _unused_24:8;
  } B;
} INTM_MON_INTM_LATENCY_tag;

typedef union INTM_MON_INTM_TIMER_union_tag { /* Timer 0 */
  vuint32 R;
  struct {
    vuint32 TIMER:24;
    vuint32 _unused_24:8;
  } B;
} INTM_MON_INTM_TIMER_tag;

typedef union INTM_MON_INTM_STATUS_union_tag { /* Status 0 */
  vuint32 R;
  struct {
    vuint32 STATUS:1;                /* Monitor status */
    vuint32 _unused_1:31;
  } B;
} INTM_MON_INTM_STATUS_tag;

typedef struct INTM_MON_struct_tag {
  INTM_MON_INTM_IRQSEL_tag INTM_IRQSEL; /* Interrupt Request Select 0 */
  INTM_MON_INTM_LATENCY_tag INTM_LATENCY; /* LATENCY0 */
  INTM_MON_INTM_TIMER_tag INTM_TIMER;  /* Timer 0 */
  INTM_MON_INTM_STATUS_tag INTM_STATUS; /* Status 0 */
} INTM_MON_tag;

struct INTM_tag {
  INTM_INTM_MM_tag INTM_MM;            /* Monitor Mode */
  INTM_INTM_IACK_tag INTM_IACK;        /* Interrupt Acknowledge */
  INTM_MON_tag MON[4];
};

/* ============================================================================
   =============================== Module: XRDC ===============================
   ============================================================================ */
typedef union XRDC_CR_union_tag {    /* Control Register */
  vuint32 R;
  struct {
    vuint32 GVLD:1;                  /* Global Valid (XRDC global enable/disable). */
    vuint32 HRL:4;                   /* Hardware Revision Level */
    vuint32 _unused_5:2;
    vuint32 MRF:1;                   /* Memory Region Format */
    vuint32 VAW:1;                   /* Virtualization aware */
    vuint32 _unused_9:21;
    vuint32 LK1:1;                   /* 1-bit Lock */
    vuint32 _unused_31:1;
  } B;
} XRDC_CR_tag;

typedef union XRDC_HWCFG0_union_tag { /* Hardware Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 NDID:8;                  /* Number of domains */
    vuint32 NMSTR:8;                 /* Number of bus masters */
    vuint32 NMRC:8;                  /* Number of MRCs */
    vuint32 NPAC:4;                  /* Number of PACs */
    vuint32 MID:4;                   /* Module ID */
  } B;
} XRDC_HWCFG0_tag;

typedef union XRDC_HWCFG1_union_tag { /* Hardware Configuration Register 1 */
  vuint32 R;
  struct {
    vuint32 DID:4;                   /* Domain identifier number */
    vuint32 _unused_4:28;
  } B;
} XRDC_HWCFG1_tag;

typedef union XRDC_HWCFG2_union_tag { /* Hardware Configuration Register 2 */
  vuint32 R;
  struct {
    vuint32 PIDP0:1;                 /* Process identifier */
    vuint32 PIDP1:1;                 /* Process identifier */
    vuint32 PIDP2:1;                 /* Process identifier */
    vuint32 PIDP3:1;                 /* Process identifier */
    vuint32 PIDP4:1;                 /* Process identifier */
    vuint32 PIDP5:1;                 /* Process identifier */
    vuint32 PIDP6:1;                 /* Process identifier */
    vuint32 PIDP7:1;                 /* Process identifier */
    vuint32 PIDP8:1;                 /* Process identifier */
    vuint32 PIDP9:1;                 /* Process identifier */
    vuint32 PIDP10:1;                /* Process identifier */
    vuint32 PIDP11:1;                /* Process identifier */
    vuint32 PIDP12:1;                /* Process identifier */
    vuint32 PIDP13:1;                /* Process identifier */
    vuint32 PIDP14:1;                /* Process identifier */
    vuint32 PIDP15:1;                /* Process identifier */
    vuint32 PIDP16:1;                /* Process identifier */
    vuint32 PIDP17:1;                /* Process identifier */
    vuint32 PIDP18:1;                /* Process identifier */
    vuint32 PIDP19:1;                /* Process identifier */
    vuint32 PIDP20:1;                /* Process identifier */
    vuint32 PIDP21:1;                /* Process identifier */
    vuint32 PIDP22:1;                /* Process identifier */
    vuint32 PIDP23:1;                /* Process identifier */
    vuint32 PIDP24:1;                /* Process identifier */
    vuint32 PIDP25:1;                /* Process identifier */
    vuint32 PIDP26:1;                /* Process identifier */
    vuint32 PIDP27:1;                /* Process identifier */
    vuint32 PIDP28:1;                /* Process identifier */
    vuint32 PIDP29:1;                /* Process identifier */
    vuint32 PIDP30:1;                /* Process identifier */
    vuint32 PIDP31:1;                /* Process identifier */
  } B;
} XRDC_HWCFG2_tag;

typedef union XRDC_MDACFG_union_tag {  /* Master Domain Assignment Configuration Register */
  vuint8 R;
  struct {
    /* @violates @ref safetybase_s32k3xx_h_REF0601 */
    vuint8 NMDAR:4;                    /* Number of master domain assignment registers for bus master m */
    /* @violates @ref safetybase_s32k3xx_h_REF0601 */
    vuint8 _unused_4:3;
    /* @violates @ref safetybase_s32k3xx_h_REF0601 */
    vuint8 NCM:1;                      /* Non-CPU Master */
  } B;
} XRDC_MDACFG_tag;

typedef union XRDC_MRCFG_union_tag {   /* Memory Region Configuration Register */
  vuint8 R;
  struct {
    /* @violates @ref safetybase_s32k3xx_h_REF0601 */
    vuint8 NMRGD:5;                    /* Number of memory region descriptors for memory region controller n */
    /* @violates @ref safetybase_s32k3xx_h_REF0601 */
    vuint8 _unused_5:3;
  } B;
} XRDC_MRCFG_tag;

typedef union XRDC_DERRLOC_union_tag { /* Domain Error Location Register */
  vuint32 R;
  struct {
    vuint32 MRCINST:16;                /* MRC instance */
    vuint32 PACINST:4;                 /* PAC instance */
    vuint32 _unused_20:12;
  } B;
} XRDC_DERRLOC_tag;

typedef union XRDC_DERR_W0_union_tag { /* Domain Error Word0 Register */
  vuint32 R;
  struct {
    vuint32 EADDR:32;                  /* Error address */
  } B;
} XRDC_DERR_W0_tag;

typedef union XRDC_DERR_W1_union_tag { /* Domain Error Word1 Register */
  vuint32 R;
  struct {
    vuint32 EDID:4;                    /* Error domain identifier */
    vuint32 _unused_4:4;
    vuint32 EATR:3;                    /* Error attributes */
    vuint32 ERW:1;                     /* Error read/write */
    vuint32 _unused_12:4;
    vuint32 EA40FMT:1;                 /* Error Address 40 Format */
    vuint32 _unused_17:7;
    vuint32 EPORT:3;                   /* Error port */
    vuint32 _unused_27:3;
    vuint32 EST:2;                     /* Error state */
  } B;
} XRDC_DERR_W1_tag;

typedef union XRDC_DERR_W2_union_tag { /* Domain Error Word2 Register */
  vuint32 R;
  struct {
    vuint32 EADDR39_32:8;              /* EADDR[39:32] */
    vuint32 _unused_8:24;
  } B;
} XRDC_DERR_W2_tag;

typedef union XRDC_DERR_W3_union_tag { /* Domain Error Word3 Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:30;
    vuint32 RECR:2;                    /* Rearm Error Capture Registers */
  } B;
} XRDC_DERR_W3_tag;

typedef struct XRDC_DERR_struct_tag {  /* Domain Error Registers */
  XRDC_DERR_W0_tag W0;                 /* Word0 */
  XRDC_DERR_W1_tag W1;                 /* Word1 */
  XRDC_DERR_W2_tag W2;                 /* Word2 */
  XRDC_DERR_W3_tag W3;                 /* Word3 */

} XRDC_DERR_tag;

typedef union XRDC_PID_union_tag {  /* Process Identifier */
  vuint32 R;
  struct {
    vuint32 PID:6;                   /* Process identifier */
    vuint32 _unused_6:10;
    vuint32 LMNUM:6;                 /* Locked Master NUMber */
    vuint32 _unused_22:2;
    vuint32 ELK22H:1;                /* Enable (LK2 = 2) special handling */
    vuint32 _unused_25:3;
    vuint32 TSM:1;                   /* Three-state model */
    vuint32 LK2:2;                   /* Lock */
    vuint32 _unused_31:1;
  } B;
} XRDC_PID_tag;

typedef union XRDC_MDA_DFMT_union_tag { /* Master Domain Assignment */
  vuint32 R;

  struct {
    vuint32 DID:3;                   /* Domain identifier */
    vuint32 _unused_3:1;
    vuint32 DIDS:2;                  /* DID Select */
    vuint32 PE:2;                    /* Process identifier enable */
    vuint32 PIDM:6;                  /* Process Identifier Mask */
    vuint32 _unused_14:2;            /* Reserved */
    vuint32 PID:6;                   /* Process Identifier */
    vuint32 _unused_22:2;            /* Reserved */
    vuint32 LPID:4;                  /* Logical partition Identifier */
    vuint32 _unused_28:1;
    vuint32 _reserved_common:3;      /* Common data */
  } B_DFMT0;

  struct {
    vuint32 DID:3;                   /* Domain identifier */
    vuint32 _unused_3:1;
    vuint32 PA:2;                    /* Privileged attribute */
    vuint32 SA:2;                    /* Secure attribute */
    vuint32 DIDB:1;                  /* DID Bypass */
    vuint32 _unused_9:5;
    vuint32 _unused_14:2;            /* Reserved */
    vuint32 _unused_16:6;
    vuint32 _unused_22:2;            /* Reserved */
    vuint32 LPID:4;                  /* Logical partition Identifier */
    vuint32 _unused_28:1;
    vuint32 _reserved_common:3;      /* Common data */
  } B_DFMT1;

  struct {
    vuint32 _reserved_dfmt:29;       /* DFMT data */
    vuint32 DFMT:1;                  /* Domain format */
    vuint32 LK1:1;                   /* 1-bit Lock */
    vuint32 VLD:1;                   /* Valid */
  } B;

} XRDC_MDA_DFMT_tag;

typedef union XRDC_PDAC_W0_union_tag { /* Peripheral Domain Access Control */
  vuint32 R;
  struct {
    vuint32 D0ACP:3;                 /* Domain 0 access control policy */
    vuint32 D1ACP:3;                 /* Domain 1 access control policy */
    vuint32 D2ACP:3;                 /* Domain 2 access control policy */
    vuint32 D3ACP:3;                 /* Domain 3 access control policy */
    vuint32 D4ACP:3;                 /* Domain 4 access control policy */
    vuint32 D5ACP:3;                 /* Domain 5 access control policy */
    vuint32 D6ACP:3;                 /* Domain 6 access control policy */
    vuint32 D7ACP:3;                 /* Domain 7 access control policy */
    vuint32 SNUM:4;                  /* Semaphore number */
    vuint32 _unused_28:2;
    vuint32 SE:1;                    /* Semaphore enable */
    vuint32 _unused_31:1;
  } B;
} XRDC_PDAC_W0_tag;

typedef union XRDC_PDAC_W1_union_tag { /* Peripheral Domain Access Control */
  vuint32 R;
  struct {
    vuint32 _unused_0:3;
    vuint32 _unused_3:3;
    vuint32 _unused_6:3;
    vuint32 _unused_9:3;
    vuint32 _unused_12:3;
    vuint32 _unused_15:3;
    vuint32 _unused_18:3;
    vuint32 _unused_21:3;
    vuint32 _unused_24:5;
    vuint32 LK2:2;                   /* Lock */
    vuint32 VLD:1;                   /* Valid */
  } B;
} XRDC_PDAC_W1_tag;

typedef union XRDC_PDAC_union_tag
{
    vuint32 R[2];
    struct {
      XRDC_PDAC_W0_tag W0;    /* Word0 */
      XRDC_PDAC_W1_tag W1;    /* Word1 */
    } B;
} XRDC_PDAC_tag;

typedef union XRDC_MRGD_W0_union_tag { /* Memory Region Descriptor */  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 SRTADDR:31;              /* Start Address */
  } B;
} XRDC_MRGD_W0_tag;

typedef union XRDC_MRGD_W1_union_tag { /* Memory Region Descriptor */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 ENDADDR:31;              /* End Address */
  } B;
} XRDC_MRGD_W1_tag;

typedef union XRDC_MRGD_W2_union_tag { /* Memory Region Descriptor */
  vuint32 R;
  struct {
    vuint32 D0ACP:3;                 /* Domain 0 access control policy */
    vuint32 D1ACP:3;                 /* Domain 1 access control policy */
    vuint32 D2ACP:3;                 /* Domain 2 access control policy */
    vuint32 D3ACP:3;                 /* Domain 3 access control policy */
    vuint32 D4ACP:3;                 /* Domain 4 access control policy */
    vuint32 D5ACP:3;                 /* Domain 5 access control policy */
    vuint32 D6ACP:3;                 /* Domain 6 access control policy */
    vuint32 D7ACP:3;                 /* Domain 7 access control policy */
    vuint32 SNUM:4;                  /* Semaphore number */
    vuint32 _unused_28:2;
    vuint32 SE:1;                    /* Semaphore enable */
    vuint32 _unused_31:1;
  } B;
} XRDC_MRGD_W2_tag;

typedef union XRDC_MRGD_W3_union_tag { /* Memory Region Descriptor */
  vuint32 R;
  struct {
    vuint32 _unused_0:3;
    vuint32 _unused_3:3;
    vuint32 _unused_6:3;
    vuint32 _unused_9:3;
    vuint32 _unused_12:3;
    vuint32 _unused_15:3;
    vuint32 _unused_18:3;
    vuint32 _unused_21:3;
    vuint32 _unused_24:5;
    vuint32 LK2:2;                   /* Lock */
    vuint32 VLD:1;                   /* Valid */
  } B;
} XRDC_MRGD_W3_tag;

typedef union XRDC_MRGD_union_tag {    /* Memory Region Descriptor */
  vuint32 _reserved_32[8];
  vuint32 R[4];
  struct {
    XRDC_MRGD_W0_tag W0;               /* Word 0 */
    XRDC_MRGD_W1_tag W1;               /* Word 1 */
    XRDC_MRGD_W2_tag W2;               /* Word 2 */
    XRDC_MRGD_W3_tag W3;               /* Word 3 */
  } B;
} XRDC_MRGD_tag;

struct XRDC_tag {
  /* @offset 0x0 */
  XRDC_CR_tag CR;                           /* Control Register */
  /* @offset 0x4 */
  vuint8 XRDC_reserved0[236];
  /* @offset 0xF0 */
  XRDC_HWCFG0_tag HWCFG0;                   /* Hardware Configuration Register 0 */
  /* @offset 0xF4 */
  XRDC_HWCFG1_tag HWCFG1;                   /* Hardware Configuration Register 1 */
  /* @offset 0xF8 */
  XRDC_HWCFG2_tag HWCFG2;                   /* Hardware Configuration Register 2 */
  /* @offset 0xFC */
  vuint8 XRDC_reserved1[4];
  /* @offset 0x100 */
  XRDC_MDACFG_tag MDACFG[XRDC_MASTERS_MAX_NUM];  /* Master Domain Assignment Configuration Register */
  /* @offset 0x140 */
  XRDC_MRCFG_tag MRCFG[XRDC_MRCFG_MAX_NUM];     /* Memory Region Configuration Register */
  /* @offset 0x150 */
  vuint8 XRDC_reserved2[176];
  /* @offset 0x200 */
  XRDC_DERRLOC_tag DERRLOC[XRDC_DOMAINS_MAX_NUM]; /* Domain Error Location Registers */
  /* @offset 0x220 */
  vuint8 XRDC_reserved3[480];
  /* @offset 0x400 */
  XRDC_DERR_tag DERR[XRDC_DERR_MAX_NUM];        /* Domain Error Registers */
  /* @offset 0x700 */
  XRDC_PID_tag PID[XRDC_PID_MAX_NUM];           /* Process Identifier */
  /* @offset 0x800 */
  XRDC_MDA_DFMT_tag MDA_DFMT[XRDC_MASTERS_MAX_NUM][XRDC_MDA_MAX_NUM];  /* Master Domain Assignment */
  /* @offset 0x1000 */
  XRDC_PDAC_tag PDAC[XRDC_PAC_MAX_NUM][XRDC_PDAC_MAX_NUM]; /* Peripheral Domain Access Control */
  /* @offset 0x2000 */
  XRDC_MRGD_tag MRGD[XRDC_MRC_MAX_NUM][XRDC_MRGD_MAX_NUM]; /* Memory Region Descriptors */
};

/* ============================================================================
   =============================== Module: GMAC ===============================
   ============================================================================
   * @usage: sBoot
*/
typedef union GMAC_MAC_CONFIGURATION_union_tag {
  vuint32 R;
  struct {
    vuint32 RE:1;
    vuint32 TE:1;
    vuint32 PRELEN:2;
    vuint32 DC:1;
    vuint32 BL:2;
    vuint32 RESERVED_7:1;
    vuint32 DR:1;
    vuint32 DCRS:1;
    vuint32 DO:1;
    vuint32 ECRSFD:1;
    vuint32 LM:1;
    vuint32 DM:1;
    vuint32 FES:1;
    vuint32 PS:1;
    vuint32 JE:1;
    vuint32 JD:1;
    vuint32 BE:1;
    vuint32 WD:1;
    vuint32 ACS:1;
    vuint32 CST:1;
    vuint32 S2KP:1;
    vuint32 GPSLCE:1;
    vuint32 IPG:3;
    vuint32 IPC:1;
    vuint32 SARC:3;
    vuint32 ARPEN:1;
  } B;
} GMAC_MAC_CONFIGURATION_tag;

typedef union GMAC_MAC_EXT_CONFIGURATION_union_tag {
  vuint32 R;
  struct {
    vuint32 GPSL:14;
    vuint32 RESERVED_15_14:2;
    vuint32 DCRCC:1;
    vuint32 SPEN:1;
    vuint32 USP:1;
    vuint32 PDC:1;
    vuint32 HDSMS:3;
    vuint32 RESERVED_23:1;
    vuint32 EIPGEN:1;
    vuint32 EIPG:5;
    vuint32 APDIM:1;
    vuint32 RESERVED_FHE:1;
  } B;
} GMAC_MAC_EXT_CONFIGURATION_tag;

typedef union GMAC_MAC_PACKET_FILTER_union_tag {
  vuint32 R;
  struct {
    vuint32 PR:1;
    vuint32 HUC:1;
    vuint32 HMC:1;
    vuint32 DAIF:1;
    vuint32 PM:1;
    vuint32 DBF:1;
    vuint32 PCF:2;
    vuint32 SAIF:1;
    vuint32 SAF:1;
    vuint32 HPF:1;
    vuint32 RESERVED_15_11:5;
    vuint32 VTFE:1;
    vuint32 RESERVED_19_17:3;
    vuint32 IPFE:1;
    vuint32 DNTU:1;
    vuint32 RESERVED_30_22:9;
    vuint32 RA:1;
  } B;
} GMAC_MAC_PACKET_FILTER_tag;

typedef union GMAC_MAC_WATCHDOG_TIMEOUT_union_tag {
  vuint32 R;
  struct {
    vuint32 WTO:4;
    vuint32 RESERVED_7_4:4;
    vuint32 PWE:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MAC_WATCHDOG_TIMEOUT_tag;

typedef union GMAC_MAC_HASH_TABLE_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 HT31T0:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG0_tag;

typedef union GMAC_MAC_HASH_TABLE_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 HT63T32:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG1_tag;

typedef union GMAC_MAC_HASH_TABLE_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 HT95T64:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG2_tag;

typedef union GMAC_MAC_HASH_TABLE_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 HT127T96:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG3_tag;

typedef union GMAC_MAC_HASH_TABLE_REG4_union_tag {
  vuint32 R;
  struct {
    vuint32 HT159T128:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG4_tag;

typedef union GMAC_MAC_HASH_TABLE_REG5_union_tag {
  vuint32 R;
  struct {
    vuint32 HT191T160:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG5_tag;

typedef union GMAC_MAC_HASH_TABLE_REG6_union_tag {
  vuint32 R;
  struct {
    vuint32 HT223T192:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG6_tag;

typedef union GMAC_MAC_HASH_TABLE_REG7_union_tag {
  vuint32 R;
  struct {
    vuint32 HT255T224:32;
  } B;
} GMAC_MAC_HASH_TABLE_REG7_tag;

typedef union GMAC_MAC_VLAN_TAG_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 OB:1;
    vuint32 CT:1;
    vuint32 OFS:5;
    vuint32 RESERVED_15_Y:9;
    vuint32 ETV:1;
    vuint32 VTIM:1;
    vuint32 ESVL:1;
    vuint32 ERSVLM:1;
    vuint32 DOVLTC:1;
    vuint32 EVLS:2;
    vuint32 RESERVED_23:1;
    vuint32 EVLRXS:1;
    vuint32 VTHM:1;
    vuint32 EDVLP:1;
    vuint32 ERIVLT:1;
    vuint32 EIVLS:2;
    vuint32 RESERVED_30:1;
    vuint32 EIVLRXS:1;
  } B;
} GMAC_MAC_VLAN_TAG_CTRL_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_DATA_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER0_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER0_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER1_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER1_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER10_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER10_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER11_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER11_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER12_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER12_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER13_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER13_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER14_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER14_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER15_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER15_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER16_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER16_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER17_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER17_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER18_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER18_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER19_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER19_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER2_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER2_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER20_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER20_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER21_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER21_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER22_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER22_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER23_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER23_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER24_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER24_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER25_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER25_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER26_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER26_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER27_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER27_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER28_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER28_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER29_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER29_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER3_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER3_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER30_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER30_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER31_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER31_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER4_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER4_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER5_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER5_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER6_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER6_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER7_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER7_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER8_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER8_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER9_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 RESERVED_23_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:2;
    vuint32 RESERVED_31_Y:5;
  } B;
} GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER9_tag;

typedef union GMAC_MAC_VLAN_TAG_DATA_union_tag {
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_DATA_tag MAC_VLAN_TAG_DATA;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER0_tag MAC_VLAN_TAG_FILTER0;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER1_tag MAC_VLAN_TAG_FILTER1;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER10_tag MAC_VLAN_TAG_FILTER10;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER11_tag MAC_VLAN_TAG_FILTER11;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER12_tag MAC_VLAN_TAG_FILTER12;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER13_tag MAC_VLAN_TAG_FILTER13;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER14_tag MAC_VLAN_TAG_FILTER14;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER15_tag MAC_VLAN_TAG_FILTER15;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER16_tag MAC_VLAN_TAG_FILTER16;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER17_tag MAC_VLAN_TAG_FILTER17;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER18_tag MAC_VLAN_TAG_FILTER18;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER19_tag MAC_VLAN_TAG_FILTER19;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER2_tag MAC_VLAN_TAG_FILTER2;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER20_tag MAC_VLAN_TAG_FILTER20;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER21_tag MAC_VLAN_TAG_FILTER21;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER22_tag MAC_VLAN_TAG_FILTER22;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER23_tag MAC_VLAN_TAG_FILTER23;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER24_tag MAC_VLAN_TAG_FILTER24;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER25_tag MAC_VLAN_TAG_FILTER25;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER26_tag MAC_VLAN_TAG_FILTER26;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER27_tag MAC_VLAN_TAG_FILTER27;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER28_tag MAC_VLAN_TAG_FILTER28;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER29_tag MAC_VLAN_TAG_FILTER29;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER3_tag MAC_VLAN_TAG_FILTER3;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER30_tag MAC_VLAN_TAG_FILTER30;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER31_tag MAC_VLAN_TAG_FILTER31;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER4_tag MAC_VLAN_TAG_FILTER4;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER5_tag MAC_VLAN_TAG_FILTER5;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER6_tag MAC_VLAN_TAG_FILTER6;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER7_tag MAC_VLAN_TAG_FILTER7;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER8_tag MAC_VLAN_TAG_FILTER8;
  GMAC_MAC_VLAN_TAG_DATA_MAC_VLAN_TAG_FILTER9_tag MAC_VLAN_TAG_FILTER9;
} GMAC_MAC_VLAN_TAG_DATA_tag;

typedef union GMAC_MAC_VLAN_HASH_TABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 VLHT:16;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_VLAN_HASH_TABLE_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 VLC:2;
    vuint32 VLP:1;
    vuint32 CSVL:1;
    vuint32 VLTI:1;
    vuint32 CBTI:1;
    vuint32 RESERVED_23_22:2;
    vuint32 ADDR:2;
    vuint32 RESERVED_29_Y:4;
    vuint32 RDWR:1;
    vuint32 BUSY:1;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL0_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL0_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL1_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL1_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL2_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL2_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL3_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL3_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL4_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL4_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL5_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL5_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL6_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL6_tag;

typedef union GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL7_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 RESERVED_18_16:3;
    vuint32 CSVL:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL7_tag;

typedef union GMAC_MAC_VLAN_INCL_union_tag {
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL_tag MAC_VLAN_INCL;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL0_tag MAC_VLAN_INCL0;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL1_tag MAC_VLAN_INCL1;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL2_tag MAC_VLAN_INCL2;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL3_tag MAC_VLAN_INCL3;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL4_tag MAC_VLAN_INCL4;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL5_tag MAC_VLAN_INCL5;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL6_tag MAC_VLAN_INCL6;
  GMAC_MAC_VLAN_INCL_MAC_VLAN_INCL7_tag MAC_VLAN_INCL7;
} GMAC_MAC_VLAN_INCL_tag;

typedef union GMAC_MAC_INNER_VLAN_INCL_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 VLC:2;
    vuint32 VLP:1;
    vuint32 CSVL:1;
    vuint32 VLTI:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INNER_VLAN_INCL_tag;

typedef union GMAC_MAC_Q0_TX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 FCB_BPA:1;
    vuint32 TFE:1;
    vuint32 RESERVED_3_2:2;
    vuint32 PLT:3;
    vuint32 DZPQ:1;
    vuint32 RESERVED_15_8:8;
    vuint32 PT:16;
  } B;
} GMAC_MAC_Q0_TX_FLOW_CTRL_tag;

typedef union GMAC_MAC_Q1_TX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 FCB_BPA:1;
    vuint32 TFE:1;
    vuint32 RESERVED_3_2:2;
    vuint32 PLT:3;
    vuint32 DZPQ:1;
    vuint32 RESERVED_15_8:8;
    vuint32 PT:16;
  } B;
} GMAC_MAC_Q1_TX_FLOW_CTRL_tag;

typedef union GMAC_MAC_Q2_TX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 FCB_BPA:1;
    vuint32 TFE:1;
    vuint32 RESERVED_3_2:2;
    vuint32 PLT:3;
    vuint32 DZPQ:1;
    vuint32 RESERVED_15_8:8;
    vuint32 PT:16;
  } B;
} GMAC_MAC_Q2_TX_FLOW_CTRL_tag;

typedef union GMAC_MAC_RX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 RFE:1;
    vuint32 UP:1;
    vuint32 RESERVED_7_2:6;
    vuint32 PFCE:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MAC_RX_FLOW_CTRL_tag;

typedef union GMAC_MAC_RXQ_CTRL4_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFQE:1;
    vuint32 UFFQ:2;
    vuint32 RESERVED_7_Y:5;
    vuint32 MFFQE:1;
    vuint32 MFFQ:2;
    vuint32 RESERVED_15_Y:5;
    vuint32 VFFQE:1;
    vuint32 VFFQ:2;
    vuint32 RESERVED_31_Y:13;
  } B;
} GMAC_MAC_RXQ_CTRL4_tag;

typedef union GMAC_MAC_TXQ_PRTY_MAP0_union_tag {
  vuint32 R;
  struct {
    vuint32 PSTQ0:8;
    vuint32 PSTQ1:8;
    vuint32 PSTQ2:8;
    vuint32 RESERVED_PSTQ3:8;
  } B;
} GMAC_MAC_TXQ_PRTY_MAP0_tag;

typedef union GMAC_MAC_RXQ_CTRL0_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ0EN:2;
    vuint32 RXQ1EN:2;
    vuint32 RXQ2EN:2;
    vuint32 RESERVED_RXQ3EN:2;
    vuint32 RESERVED_RXQ4EN:2;
    vuint32 RESERVED_RXQ5EN:2;
    vuint32 RESERVED_RXQ6EN:2;
    vuint32 RESERVED_RXQ7EN:2;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_RXQ_CTRL0_tag;

typedef union GMAC_MAC_RXQ_CTRL1_union_tag {
  vuint32 R;
  struct {
    vuint32 AVCPQ:3;
    vuint32 RESERVED_3:1;
    vuint32 PTPQ:3;
    vuint32 RESERVED_7:1;
    vuint32 DCBCPQ:3;
    vuint32 RESERVED_11:1;
    vuint32 UPQ:3;
    vuint32 RESERVED_15:1;
    vuint32 MCBCQ:3;
    vuint32 RESERVED_19:1;
    vuint32 MCBCQEN:1;
    vuint32 TACPQE:1;
    vuint32 TPQC:2;
    vuint32 FPRQ:3;
    vuint32 RESERVED_27:1;
    vuint32 OMCBCQ:1;
    vuint32 TBRQE:1;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MAC_RXQ_CTRL1_tag;

typedef union GMAC_MAC_RXQ_CTRL2_union_tag {
  vuint32 R;
  struct {
    vuint32 PSRQ0:8;
    vuint32 PSRQ1:8;
    vuint32 PSRQ2:8;
    vuint32 RESERVED_PSRQ3:8;
  } B;
} GMAC_MAC_RXQ_CTRL2_tag;

typedef union GMAC_MAC_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 RGSMIIIS:1;
    vuint32 RESERVED_PCSLCHGIS:1;
    vuint32 RESERVED_PCSANCIS:1;
    vuint32 PHYIS:1;
    vuint32 RESERVED_PMTIS:1;
    vuint32 RESERVED_LPIIS:1;
    vuint32 RESERVED_7_6:2;
    vuint32 MMCIS:1;
    vuint32 MMCRXIS:1;
    vuint32 MMCTXIS:1;
    vuint32 RESERVED_MMCRXIPIS:1;
    vuint32 TSIS:1;
    vuint32 TXSTSIS:1;
    vuint32 RXSTSIS:1;
    vuint32 RESERVED_GPIIS:1;
    vuint32 RESERVED_16:1;
    vuint32 FPEIS:1;
    vuint32 MDIOIS:1;
    vuint32 MFTIS:1;
    vuint32 MFRIS:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INTERRUPT_STATUS_tag;

typedef union GMAC_MAC_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 RGSMIIIE:1;
    vuint32 RESERVED_PCSLCHGIE:1;
    vuint32 RESERVED_PCSANCIE:1;
    vuint32 PHYIE:1;
    vuint32 RESERVED_PMTIE:1;
    vuint32 RESERVED_LPIIE:1;
    vuint32 RESERVED_11_6:6;
    vuint32 TSIE:1;
    vuint32 TXSTSIE:1;
    vuint32 RXSTSIE:1;
    vuint32 RESERVED_15:1;
    vuint32 RESERVED_16:1;
    vuint32 FPEIE:1;
    vuint32 MDIOIE:1;
    vuint32 RESERVED_31_19:13;
  } B;
} GMAC_MAC_INTERRUPT_ENABLE_tag;

typedef union GMAC_MAC_RX_TX_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TJT:1;
    vuint32 NCARR:1;
    vuint32 LCARR:1;
    vuint32 EXDEF:1;
    vuint32 LCOL:1;
    vuint32 EXCOL:1;
    vuint32 RESERVED_7_6:2;
    vuint32 RWT:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MAC_RX_TX_STATUS_tag;

typedef union GMAC_MAC_PHYIF_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TC:1;
    vuint32 LUD:1;
    vuint32 RESERVED_SFTERR:1;
    vuint32 RESERVED_3:1;
    vuint32 RESERVED_SMIDRXS:1;
    vuint32 RESERVED_15_5:11;
    vuint32 LNKMOD:1;
    vuint32 LNKSPEED:2;
    vuint32 LNKSTS:1;
    vuint32 RESERVED_JABTO:1;
    vuint32 RESERVED_FALSCARDET:1;
    vuint32 RESERVED_31_22:10;
  } B;
} GMAC_MAC_PHYIF_CONTROL_STATUS_tag;

typedef union GMAC_MAC_VERSION_union_tag {
  vuint32 R;
  struct {
    vuint32 IPVER:8;                 /* IP version */
    vuint32 USERVER:8;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_VERSION_tag;

typedef union GMAC_MAC_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RPESTS:1;
    vuint32 RFCFCSTS:2;
    vuint32 RESERVED_15_3:13;
    vuint32 TPESTS:1;
    vuint32 TFCSTS:2;
    vuint32 RESERVED_31_19:13;
  } B;
} GMAC_MAC_DEBUG_tag;

typedef union GMAC_MAC_HW_FEATURE0_union_tag {
  vuint32 R;
  struct {
    vuint32 MIISEL:1;
    vuint32 GMIISEL:1;
    vuint32 HDSEL:1;
    vuint32 PCSSEL:1;
    vuint32 VLHASH:1;
    vuint32 SMASEL:1;
    vuint32 RWKSEL:1;
    vuint32 MGKSEL:1;
    vuint32 MMCSEL:1;
    vuint32 ARPOFFSEL:1;
    vuint32 RESERVED_11_10:2;
    vuint32 TSSEL:1;
    vuint32 EEESEL:1;
    vuint32 TXCOESEL:1;
    vuint32 RESERVED_15:1;
    vuint32 RXCOESEL:1;
    vuint32 RESERVED_17:1;
    vuint32 ADDMACADRSEL:5;
    vuint32 MACADR32SEL:1;
    vuint32 MACADR64SEL:1;
    vuint32 TSSTSSEL:2;
    vuint32 SAVLANINS:1;
    vuint32 ACTPHYSEL:3;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_MAC_HW_FEATURE0_tag;

typedef union GMAC_MAC_HW_FEATURE1_union_tag {
  vuint32 R;
  struct {
    vuint32 RXFIFOSIZE:5;
    vuint32 SPRAM:1;
    vuint32 TXFIFOSIZE:5;
    vuint32 OSTEN:1;
    vuint32 PTOEN:1;
    vuint32 ADVTHWORD:1;
    vuint32 ADDR64:2;
    vuint32 DCBEN:1;
    vuint32 SPHEN:1;
    vuint32 TSOEN:1;
    vuint32 DBGMEMA:1;
    vuint32 AVSEL:1;
    vuint32 RAVSEL:1;
    vuint32 RESERVED_22:1;
    vuint32 POUOST:1;
    vuint32 HASHTBLSZ:2;
    vuint32 RESERVED_26:1;
    vuint32 L3L4FNUM:4;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_MAC_HW_FEATURE1_tag;

typedef union GMAC_MAC_HW_FEATURE2_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQCNT:4;
    vuint32 RESERVED_5_4:2;
    vuint32 TXQCNT:4;
    vuint32 RESERVED_11_10:2;
    vuint32 RXCHCNT:4;
    vuint32 RDCSZ:2;
    vuint32 TXCHCNT:4;
    vuint32 TDCSZ:2;
    vuint32 PPSOUTNUM:3;
    vuint32 RESERVED_27:1;
    vuint32 AUXSNAPNUM:3;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_MAC_HW_FEATURE2_tag;

typedef union GMAC_MAC_HW_FEATURE3_union_tag {
  vuint32 R;
  struct {
    vuint32 NRVF:3;
    vuint32 RESERVED_3:1;
    vuint32 CBTISEL:1;
    vuint32 DVLAN:1;
    vuint32 RESERVED_7_6:3;
    vuint32 PDUPSEL:1;
    vuint32 FRPSEL:1;
    vuint32 FRPBS:2;
    vuint32 FRPES:2;
    vuint32 RESERVED_15:1;
    vuint32 ESTSEL:1;
    vuint32 ESTDEP:3;
    vuint32 ESTWID:2;
    vuint32 RESERVED_25_22:4;
    vuint32 FPESEL:1;
    vuint32 TBSSEL:1;
    vuint32 ASP:2;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MAC_HW_FEATURE3_tag;

typedef union GMAC_MAC_DPP_FSM_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_ATPES:1;
    vuint32 RESERVED_TPES:1;
    vuint32 RDPES:1;
    vuint32 MPES:1;
    vuint32 MTSPES:1;
    vuint32 ARPES:1;
    vuint32 RESERVED_CWPES:1;
    vuint32 RESERVED_ASRPES:1;
    vuint32 TTES:1;
    vuint32 RTES:1;
    vuint32 RESERVED_CTES:1;
    vuint32 ATES:1;
    vuint32 PTES:1;
    vuint32 RESERVED_T125ES:1;
    vuint32 RESERVED_R125ES:1;
    vuint32 RESERVED_RVCTES:1;
    vuint32 MSTTES:1;
    vuint32 RESERVED_SLVTES:1;
    vuint32 RESERVED_23_18:6;
    vuint32 FSMPES:1;
    vuint32 MTBUPES:1;
    vuint32 MTFCPES:1;
    vuint32 MRWCPES:1;
    vuint32 RESERVED_DCPES:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_DPP_FSM_INTERRUPT_STATUS_tag;

typedef union GMAC_MAC_FSM_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 TMOUTEN:1;
    vuint32 PRTYEN:1;
    vuint32 RESERVED_7_2:6;
    vuint32 TTEIN:1;
    vuint32 RTEIN:1;
    vuint32 RESERVED_CTEIN:1;
    vuint32 ATEIN:1;
    vuint32 PTEIN:1;
    vuint32 RESERVED_T125TEIN:1;
    vuint32 RESERVED_R125TEIN:1;
    vuint32 RESERVED_RVCTEIN:1;
    vuint32 TPEIN:1;
    vuint32 RPEIN:1;
    vuint32 RESERVED_CPEIN:1;
    vuint32 APEIN:1;
    vuint32 PPEIN:1;
    vuint32 RESERVED_T125PEIN:1;
    vuint32 RESERVED_R125PEIN:1;
    vuint32 RESERVED_RVCPEIN:1;
    vuint32 TLGRNML:1;
    vuint32 RLGRNML:1;
    vuint32 RESERVED_CLGRNML:1;
    vuint32 ALGRNML:1;
    vuint32 PLGRNML:1;
    vuint32 RESERVED_T125LGRNML:1;
    vuint32 RESERVED_R125LGRNML:1;
    vuint32 RESERVED_RVCLGRNML:1;
  } B;
} GMAC_MAC_FSM_CONTROL_tag;

typedef union GMAC_MAC_FSM_ACT_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 TMR:10;
    vuint32 RESERVED_15_10:6;
    vuint32 NTMRMD:4;
    vuint32 LTMRMD:4;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MAC_FSM_ACT_TIMER_tag;

typedef union GMAC_SCS_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 MAC_SCS1:32;
  } B;
} GMAC_SCS_REG1_tag;

typedef union GMAC_MAC_MDIO_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 GB:1;
    vuint32 C45E:1;
    vuint32 GOC_0:1;
    vuint32 GOC_1:1;
    vuint32 SKAP:1;
    vuint32 RESERVED_7_5:3;
    vuint32 CR:4;
    vuint32 NTC:3;
    vuint32 RESERVED_15:1;
    vuint32 RDA:5;
    vuint32 PA:5;
    vuint32 BTB:1;
    vuint32 PSE:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MAC_MDIO_ADDRESS_tag;

typedef union GMAC_MAC_MDIO_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 GD:16;
    vuint32 RA:16;
  } B;
} GMAC_MAC_MDIO_DATA_tag;

typedef union GMAC_MAC_ARP_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 ARPPA:32;
  } B;
} GMAC_MAC_ARP_ADDRESS_tag;

typedef union GMAC_MAC_CSR_SW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 RCWE:1;
    vuint32 RESERVED_7_1:7;
    vuint32 SEEN:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MAC_CSR_SW_CTRL_tag;

typedef union GMAC_MAC_FPE_CTRL_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 EFPE:1;
    vuint32 SVER:1;
    vuint32 SRSP:1;
    vuint32 S1_SET_0:1;
    vuint32 RESERVED_15_4:12;
    vuint32 RVER:1;
    vuint32 RRSP:1;
    vuint32 TVER:1;
    vuint32 TRSP:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_FPE_CTRL_STS_tag;

typedef union GMAC_MAC_EXT_CFG1_union_tag {
  vuint32 R;
  struct {
    vuint32 SPLOFST:7;
    vuint32 RESERVED_7:1;
    vuint32 SPLM:2;
    vuint32 RESERVED_15_10:6;
    vuint32 SAVO:7;
    vuint32 RESERVED_23:1;
    vuint32 SAVE:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_MAC_EXT_CFG1_tag;

typedef union GMAC_MAC_PRESN_TIME_NS_union_tag {
  vuint32 R;
  struct {
    vuint32 MPTN:32;
  } B;
} GMAC_MAC_PRESN_TIME_NS_tag;

typedef union GMAC_MAC_PRESN_TIME_UPDT_union_tag {
  vuint32 R;
  struct {
    vuint32 MPTU:32;
  } B;
} GMAC_MAC_PRESN_TIME_UPDT_tag;

typedef union GMAC_MAC_ADDRESS0_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:3;
    vuint32 RESERVED_30_Y:12;
    vuint32 AE:1;
  } B;
} GMAC_MAC_ADDRESS0_HIGH_tag;

typedef union GMAC_MAC_ADDRESS0_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} GMAC_MAC_ADDRESS0_LOW_tag;

typedef union GMAC_MAC_ADDRESS1_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:3;
    vuint32 RESERVED_23_Y:5;
    vuint32 MBC:6;
    vuint32 SA:1;
    vuint32 AE:1;
  } B;
} GMAC_MAC_ADDRESS1_HIGH_tag;

typedef union GMAC_MAC_ADDRESS1_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} GMAC_MAC_ADDRESS1_LOW_tag;

typedef union GMAC_MAC_ADDRESS2_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:3;
    vuint32 RESERVED_23_Y:5;
    vuint32 MBC:6;
    vuint32 SA:1;
    vuint32 AE:1;
  } B;
} GMAC_MAC_ADDRESS2_HIGH_tag;

typedef union GMAC_MAC_ADDRESS2_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} GMAC_MAC_ADDRESS2_LOW_tag;

typedef union GMAC_MMC_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 CNTRST:1;
    vuint32 CNTSTOPRO:1;
    vuint32 RSTONRD:1;
    vuint32 CNTFREEZ:1;
    vuint32 CNTPRST:1;
    vuint32 CNTPRSTLVL:1;
    vuint32 RESERVED_7_6:2;
    vuint32 UCDBC:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MMC_CONTROL_tag;

typedef union GMAC_MMC_RX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXGBPKTIS:1;
    vuint32 RXGBOCTIS:1;
    vuint32 RXGOCTIS:1;
    vuint32 RXBCGPIS:1;
    vuint32 RXMCGPIS:1;
    vuint32 RXCRCERPIS:1;
    vuint32 RXALGNERPIS:1;
    vuint32 RXRUNTPIS:1;
    vuint32 RXJABERPIS:1;
    vuint32 RXUSIZEGPIS:1;
    vuint32 RXOSIZEGPIS:1;
    vuint32 RX64OCTGBPIS:1;
    vuint32 RX65T127OCTGBPIS:1;
    vuint32 RX128T255OCTGBPIS:1;
    vuint32 RX256T511OCTGBPIS:1;
    vuint32 RX512T1023OCTGBPIS:1;
    vuint32 RX1024TMAXOCTGBPIS:1;
    vuint32 RXUCGPIS:1;
    vuint32 RXLENERPIS:1;
    vuint32 RXORANGEPIS:1;
    vuint32 RXPAUSPIS:1;
    vuint32 RXFOVPIS:1;
    vuint32 RXVLANGBPIS:1;
    vuint32 RXWDOGPIS:1;
    vuint32 RXRCVERRPIS:1;
    vuint32 RXCTRLPIS:1;
    vuint32 RESERVED_RXLPIUSCIS:1;
    vuint32 RESERVED_RXLPITRCIS:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MMC_RX_INTERRUPT_tag;

typedef union GMAC_MMC_TX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 TXGBOCTIS:1;
    vuint32 TXGBPKTIS:1;
    vuint32 TXBCGPIS:1;
    vuint32 TXMCGPIS:1;
    vuint32 TX64OCTGBPIS:1;
    vuint32 TX65T127OCTGBPIS:1;
    vuint32 TX128T255OCTGBPIS:1;
    vuint32 TX256T511OCTGBPIS:1;
    vuint32 TX512T1023OCTGBPIS:1;
    vuint32 TX1024TMAXOCTGBPIS:1;
    vuint32 TXUCGBPIS:1;
    vuint32 TXMCGBPIS:1;
    vuint32 TXBCGBPIS:1;
    vuint32 TXUFLOWERPIS:1;
    vuint32 TXSCOLGPIS:1;
    vuint32 TXMCOLGPIS:1;
    vuint32 TXDEFPIS:1;
    vuint32 TXLATCOLPIS:1;
    vuint32 TXEXCOLPIS:1;
    vuint32 TXCARERPIS:1;
    vuint32 TXGOCTIS:1;
    vuint32 TXGPKTIS:1;
    vuint32 TXEXDEFPIS:1;
    vuint32 TXPAUSPIS:1;
    vuint32 TXVLANGPIS:1;
    vuint32 TXOSIZEGPIS:1;
    vuint32 RESERVED_TXLPIUSCIS:1;
    vuint32 RESERVED_TXLPITRCIS:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MMC_TX_INTERRUPT_tag;

typedef union GMAC_MMC_RX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 RXGBPKTIM:1;
    vuint32 RXGBOCTIM:1;
    vuint32 RXGOCTIM:1;
    vuint32 RXBCGPIM:1;
    vuint32 RXMCGPIM:1;
    vuint32 RXCRCERPIM:1;
    vuint32 RXALGNERPIM:1;
    vuint32 RXRUNTPIM:1;
    vuint32 RXJABERPIM:1;
    vuint32 RXUSIZEGPIM:1;
    vuint32 RXOSIZEGPIM:1;
    vuint32 RX64OCTGBPIM:1;
    vuint32 RX65T127OCTGBPIM:1;
    vuint32 RX128T255OCTGBPIM:1;
    vuint32 RX256T511OCTGBPIM:1;
    vuint32 RX512T1023OCTGBPIM:1;
    vuint32 RX1024TMAXOCTGBPIM:1;
    vuint32 RXUCGPIM:1;
    vuint32 RXLENERPIM:1;
    vuint32 RXORANGEPIM:1;
    vuint32 RXPAUSPIM:1;
    vuint32 RXFOVPIM:1;
    vuint32 RXVLANGBPIM:1;
    vuint32 RXWDOGPIM:1;
    vuint32 RXRCVERRPIM:1;
    vuint32 RXCTRLPIM:1;
    vuint32 RESERVED_RXLPIUSCIM:1;
    vuint32 RESERVED_RXLPITRCIM:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MMC_RX_INTERRUPT_MASK_tag;

typedef union GMAC_MMC_TX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 TXGBOCTIM:1;
    vuint32 TXGBPKTIM:1;
    vuint32 TXBCGPIM:1;
    vuint32 TXMCGPIM:1;
    vuint32 TX64OCTGBPIM:1;
    vuint32 TX65T127OCTGBPIM:1;
    vuint32 TX128T255OCTGBPIM:1;
    vuint32 TX256T511OCTGBPIM:1;
    vuint32 TX512T1023OCTGBPIM:1;
    vuint32 TX1024TMAXOCTGBPIM:1;
    vuint32 TXUCGBPIM:1;
    vuint32 TXMCGBPIM:1;
    vuint32 TXBCGBPIM:1;
    vuint32 TXUFLOWERPIM:1;
    vuint32 TXSCOLGPIM:1;
    vuint32 TXMCOLGPIM:1;
    vuint32 TXDEFPIM:1;
    vuint32 TXLATCOLPIM:1;
    vuint32 TXEXCOLPIM:1;
    vuint32 TXCARERPIM:1;
    vuint32 TXGOCTIM:1;
    vuint32 TXGPKTIM:1;
    vuint32 TXEXDEFPIM:1;
    vuint32 TXPAUSPIM:1;
    vuint32 TXVLANGPIM:1;
    vuint32 TXOSIZEGPIM:1;
    vuint32 RESERVED_TXLPIUSCIM:1;
    vuint32 RESERVED_TXLPITRCIM:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MMC_TX_INTERRUPT_MASK_tag;

typedef union GMAC_TX_OCTET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOCTGB:32;
  } B;
} GMAC_TX_OCTET_COUNT_GOOD_BAD_tag;

typedef union GMAC_TX_PACKET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPKTGB:32;
  } B;
} GMAC_TX_PACKET_COUNT_GOOD_BAD_tag;

typedef union GMAC_TX_BROADCAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXBCASTG:32;
  } B;
} GMAC_TX_BROADCAST_PACKETS_GOOD_tag;

typedef union GMAC_TX_MULTICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMCASTG:32;
  } B;
} GMAC_TX_MULTICAST_PACKETS_GOOD_tag;

typedef union GMAC_TX_64OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX64OCTGB:32;
  } B;
} GMAC_TX_64OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX65_127OCTGB:32;
  } B;
} GMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX128_255OCTGB:32;
  } B;
} GMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX256_511OCTGB:32;
  } B;
} GMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX512_1023OCTGB:32;
  } B;
} GMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX1024_MAXOCTGB:32;
  } B;
} GMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_UNICAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUCASTGB:32;
  } B;
} GMAC_TX_UNICAST_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_MULTICAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMCASTGB:32;
  } B;
} GMAC_TX_MULTICAST_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_BROADCAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXBCASTGB:32;
  } B;
} GMAC_TX_BROADCAST_PACKETS_GOOD_BAD_tag;

typedef union GMAC_TX_UNDERFLOW_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNDRFLW:32;
  } B;
} GMAC_TX_UNDERFLOW_ERROR_PACKETS_tag;

typedef union GMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXSNGLCOLG:32;
  } B;
} GMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_tag;

typedef union GMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMULTCOLG:32;
  } B;
} GMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_tag;

typedef union GMAC_TX_DEFERRED_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXDEFRD:32;
  } B;
} GMAC_TX_DEFERRED_PACKETS_tag;

typedef union GMAC_TX_LATE_COLLISION_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXLATECOL:32;
  } B;
} GMAC_TX_LATE_COLLISION_PACKETS_tag;

typedef union GMAC_TX_EXCESSIVE_COLLISION_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXEXSCOL:32;
  } B;
} GMAC_TX_EXCESSIVE_COLLISION_PACKETS_tag;

typedef union GMAC_TX_CARRIER_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCARR:32;
  } B;
} GMAC_TX_CARRIER_ERROR_PACKETS_tag;

typedef union GMAC_TX_OCTET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOCTG:32;
  } B;
} GMAC_TX_OCTET_COUNT_GOOD_tag;

typedef union GMAC_TX_PACKET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPKTG:32;
  } B;
} GMAC_TX_PACKET_COUNT_GOOD_tag;

typedef union GMAC_TX_EXCESSIVE_DEFERRAL_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXEXSDEF:32;
  } B;
} GMAC_TX_EXCESSIVE_DEFERRAL_ERROR_tag;

typedef union GMAC_TX_PAUSE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPAUSE:32;
  } B;
} GMAC_TX_PAUSE_PACKETS_tag;

typedef union GMAC_TX_VLAN_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXVLANG:32;
  } B;
} GMAC_TX_VLAN_PACKETS_GOOD_tag;

typedef union GMAC_TX_OSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOSIZG:32;
  } B;
} GMAC_TX_OSIZE_PACKETS_GOOD_tag;

typedef union GMAC_RX_PACKETS_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPKTGB:32;
  } B;
} GMAC_RX_PACKETS_COUNT_GOOD_BAD_tag;

typedef union GMAC_RX_OCTET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOCTGB:32;
  } B;
} GMAC_RX_OCTET_COUNT_GOOD_BAD_tag;

typedef union GMAC_RX_OCTET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOCTG:32;
  } B;
} GMAC_RX_OCTET_COUNT_GOOD_tag;

typedef union GMAC_RX_BROADCAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXBCASTG:32;
  } B;
} GMAC_RX_BROADCAST_PACKETS_GOOD_tag;

typedef union GMAC_RX_MULTICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXMCASTG:32;
  } B;
} GMAC_RX_MULTICAST_PACKETS_GOOD_tag;

typedef union GMAC_RX_CRC_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXCRCERR:32;
  } B;
} GMAC_RX_CRC_ERROR_PACKETS_tag;

typedef union GMAC_RX_ALIGNMENT_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXALGNERR:32;
  } B;
} GMAC_RX_ALIGNMENT_ERROR_PACKETS_tag;

typedef union GMAC_RX_RUNT_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXRUNTERR:32;
  } B;
} GMAC_RX_RUNT_ERROR_PACKETS_tag;

typedef union GMAC_RX_JABBER_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXJABERR:32;
  } B;
} GMAC_RX_JABBER_ERROR_PACKETS_tag;

typedef union GMAC_RX_UNDERSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXUNDERSZG:32;
  } B;
} GMAC_RX_UNDERSIZE_PACKETS_GOOD_tag;

typedef union GMAC_RX_OVERSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOVERSZG:32;
  } B;
} GMAC_RX_OVERSIZE_PACKETS_GOOD_tag;

typedef union GMAC_RX_64OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX64OCTGB:32;
  } B;
} GMAC_RX_64OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX65_127OCTGB:32;
  } B;
} GMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX128_255OCTGB:32;
  } B;
} GMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX256_511OCTGB:32;
  } B;
} GMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX512_1023OCTGB:32;
  } B;
} GMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX1024_MAXOCTGB:32;
  } B;
} GMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_UNICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXUCASTG:32;
  } B;
} GMAC_RX_UNICAST_PACKETS_GOOD_tag;

typedef union GMAC_RX_LENGTH_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXLENERR:32;
  } B;
} GMAC_RX_LENGTH_ERROR_PACKETS_tag;

typedef union GMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOUTOFRNG:32;
  } B;
} GMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_tag;

typedef union GMAC_RX_PAUSE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAUSEPKT:32;
  } B;
} GMAC_RX_PAUSE_PACKETS_tag;

typedef union GMAC_RX_FIFO_OVERFLOW_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXFIFOOVFL:32;
  } B;
} GMAC_RX_FIFO_OVERFLOW_PACKETS_tag;

typedef union GMAC_RX_VLAN_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXVLANPKTGB:32;
  } B;
} GMAC_RX_VLAN_PACKETS_GOOD_BAD_tag;

typedef union GMAC_RX_WATCHDOG_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXWDGERR:32;
  } B;
} GMAC_RX_WATCHDOG_ERROR_PACKETS_tag;

typedef union GMAC_RX_RECEIVE_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXRCVERR:32;
  } B;
} GMAC_RX_RECEIVE_ERROR_PACKETS_tag;

typedef union GMAC_RX_CONTROL_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXCTRLG:32;
  } B;
} GMAC_RX_CONTROL_PACKETS_GOOD_tag;

typedef union GMAC_MMC_FPE_TX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 FCIS:1;
    vuint32 HRCIS:1;
    vuint32 RESERVED_31_2:30;
  } B;
} GMAC_MMC_FPE_TX_INTERRUPT_tag;

typedef union GMAC_MMC_FPE_TX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 FCIM:1;
    vuint32 HRCIM:1;
    vuint32 RESERVED_31_2:30;
  } B;
} GMAC_MMC_FPE_TX_INTERRUPT_MASK_tag;

typedef union GMAC_MMC_TX_FPE_FRAGMENT_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXFFC:32;
  } B;
} GMAC_MMC_TX_FPE_FRAGMENT_CNTR_tag;

typedef union GMAC_MMC_TX_HOLD_REQ_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXHRC:32;
  } B;
} GMAC_MMC_TX_HOLD_REQ_CNTR_tag;

typedef union GMAC_MMC_FPE_RX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 PAECIS:1;
    vuint32 PSECIS:1;
    vuint32 PAOCIS:1;
    vuint32 FCIS:1;
    vuint32 RESERVED_31_4:28;
  } B;
} GMAC_MMC_FPE_RX_INTERRUPT_tag;

typedef union GMAC_MMC_FPE_RX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 PAECIM:1;
    vuint32 PSECIM:1;
    vuint32 PAOCIM:1;
    vuint32 FCIM:1;
    vuint32 RESERVED_31_4:28;
  } B;
} GMAC_MMC_FPE_RX_INTERRUPT_MASK_tag;

typedef union GMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PAEC:32;
  } B;
} GMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_tag;

typedef union GMAC_MMC_RX_PACKET_SMD_ERR_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PSEC:32;
  } B;
} GMAC_MMC_RX_PACKET_SMD_ERR_CNTR_tag;

typedef union GMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PAOC:32;
  } B;
} GMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_tag;

typedef union GMAC_MMC_RX_FPE_FRAGMENT_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 FFC:32;
  } B;
} GMAC_MMC_RX_FPE_FRAGMENT_CNTR_tag;

typedef union GMAC_MAC_L3_L4_CONTROL0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN0:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM0:1;
    vuint32 L3SAIM0:1;
    vuint32 L3DAM0:1;
    vuint32 L3DAIM0:1;
    vuint32 L3HSBM0:5;
    vuint32 L3HDBM0:5;
    vuint32 L4PEN0:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM0:1;
    vuint32 L4SPIM0:1;
    vuint32 L4DPM0:1;
    vuint32 L4DPIM0:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN0:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN0:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL0_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS0_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP0:16;
    vuint32 L4DP0:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS0_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A00:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG0_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A10:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG0_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A20:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG0_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A30:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG0_tag;

typedef union GMAC_MAC_L3_L4_CONTROL1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN1:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM1:1;
    vuint32 L3SAIM1:1;
    vuint32 L3DAM1:1;
    vuint32 L3DAIM1:1;
    vuint32 L3HSBM1:5;
    vuint32 L3HDBM1:5;
    vuint32 L4PEN1:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM1:1;
    vuint32 L4SPIM1:1;
    vuint32 L4DPM1:1;
    vuint32 L4DPIM1:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN1:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN1:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL1_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS1_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP1:16;
    vuint32 L4DP1:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS1_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A01:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG1_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A11:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG1_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A21:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG1_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A31:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG1_tag;

typedef union GMAC_MAC_L3_L4_CONTROL2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN2:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM2:1;
    vuint32 L3SAIM2:1;
    vuint32 L3DAM2:1;
    vuint32 L3DAIM2:1;
    vuint32 L3HSBM2:5;
    vuint32 L3HDBM2:5;
    vuint32 L4PEN2:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM2:1;
    vuint32 L4SPIM2:1;
    vuint32 L4DPM2:1;
    vuint32 L4DPIM2:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN2:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN2:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL2_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS2_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP2:16;
    vuint32 L4DP2:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS2_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A02:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG2_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A12:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG2_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A22:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG2_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A32:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG2_tag;

typedef union GMAC_MAC_L3_L4_CONTROL3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN3:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM3:1;
    vuint32 L3SAIM3:1;
    vuint32 L3DAM3:1;
    vuint32 L3DAIM3:1;
    vuint32 L3HSBM3:5;
    vuint32 L3HDBM3:5;
    vuint32 L4PEN3:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM3:1;
    vuint32 L4SPIM3:1;
    vuint32 L4DPM3:1;
    vuint32 L4DPIM3:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN3:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN3:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL3_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS3_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP3:16;
    vuint32 L4DP3:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS3_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A03:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG3_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A13:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG3_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A23:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG3_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A33:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG3_tag;

typedef union GMAC_MAC_L3_L4_CONTROL4_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN4:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM4:1;
    vuint32 L3SAIM4:1;
    vuint32 L3DAM4:1;
    vuint32 L3DAIM4:1;
    vuint32 L3HSBM4:5;
    vuint32 L3HDBM4:5;
    vuint32 L4PEN4:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM4:1;
    vuint32 L4SPIM4:1;
    vuint32 L4DPM4:1;
    vuint32 L4DPIM4:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN4:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN4:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL4_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS4_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP4:16;
    vuint32 L4DP4:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS4_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG4_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A04:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG4_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG4_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A14:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG4_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG4_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A24:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG4_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG4_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A34:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG4_tag;

typedef union GMAC_MAC_L3_L4_CONTROL5_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN5:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM5:1;
    vuint32 L3SAIM5:1;
    vuint32 L3DAM5:1;
    vuint32 L3DAIM5:1;
    vuint32 L3HSBM5:5;
    vuint32 L3HDBM5:5;
    vuint32 L4PEN5:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM5:1;
    vuint32 L4SPIM5:1;
    vuint32 L4DPM5:1;
    vuint32 L4DPIM5:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN5:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN5:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL5_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS5_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP5:16;
    vuint32 L4DP5:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS5_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG5_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A05:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG5_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG5_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A15:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG5_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG5_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A25:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG5_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG5_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A35:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG5_tag;

typedef union GMAC_MAC_L3_L4_CONTROL6_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN6:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM6:1;
    vuint32 L3SAIM6:1;
    vuint32 L3DAM6:1;
    vuint32 L3DAIM6:1;
    vuint32 L3HSBM6:5;
    vuint32 L3HDBM6:5;
    vuint32 L4PEN6:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM6:1;
    vuint32 L4SPIM6:1;
    vuint32 L4DPM6:1;
    vuint32 L4DPIM6:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN6:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN6:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL6_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS6_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP6:16;
    vuint32 L4DP6:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS6_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG6_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A06:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG6_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG6_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A16:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG6_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG6_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A26:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG6_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG6_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A36:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG6_tag;

typedef union GMAC_MAC_L3_L4_CONTROL7_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN7:1;
    vuint32 RESERVED_1:1;
    vuint32 L3SAM7:1;
    vuint32 L3SAIM7:1;
    vuint32 L3DAM7:1;
    vuint32 L3DAIM7:1;
    vuint32 L3HSBM7:5;
    vuint32 L3HDBM7:5;
    vuint32 L4PEN7:1;
    vuint32 RESERVED_17:1;
    vuint32 L4SPM7:1;
    vuint32 L4SPIM7:1;
    vuint32 L4DPM7:1;
    vuint32 L4DPIM7:1;
    vuint32 RESERVED_23_22:2;
    vuint32 DMCHN7:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 DMCHEN7:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_L3_L4_CONTROL7_tag;

typedef union GMAC_MAC_LAYER4_ADDRESS7_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP7:16;
    vuint32 L4DP7:16;
  } B;
} GMAC_MAC_LAYER4_ADDRESS7_tag;

typedef union GMAC_MAC_LAYER3_ADDR0_REG7_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A07:32;
  } B;
} GMAC_MAC_LAYER3_ADDR0_REG7_tag;

typedef union GMAC_MAC_LAYER3_ADDR1_REG7_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A17:32;
  } B;
} GMAC_MAC_LAYER3_ADDR1_REG7_tag;

typedef union GMAC_MAC_LAYER3_ADDR2_REG7_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A27:32;
  } B;
} GMAC_MAC_LAYER3_ADDR2_REG7_tag;

typedef union GMAC_MAC_LAYER3_ADDR3_REG7_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A37:32;
  } B;
} GMAC_MAC_LAYER3_ADDR3_REG7_tag;

typedef union GMAC_MAC_INDIR_ACCESS_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 OB:1;
    vuint32 COM:1;
    vuint32 RESERVED_4_2:3;
    vuint32 AUTO:1;
    vuint32 RESERVED_7_6:2;
    vuint32 AOFF:8;
    vuint32 MSEL:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MAC_INDIR_ACCESS_CTRL_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_INDIR_ACCESS_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 DATA:32;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_INDIR_ACCESS_DATA_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS0_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS0_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS1_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS1_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS2_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS2_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS3_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS3_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS4_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS4_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS5_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS5_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS6_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS6_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS7_union_tag {
  vuint32 R;
  struct {
    vuint32 TYP:16;
    vuint32 TMRQ:3;
    vuint32 RESERVED_19:1;
    vuint32 PFEX:1;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS7_tag;

typedef union GMAC_MAC_INDIR_ACCESS_DATA_union_tag {
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_INDIR_ACCESS_DATA_tag MAC_INDIR_ACCESS_DATA;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS0_tag MAC_TMRQ_REGS0;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS1_tag MAC_TMRQ_REGS1;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS2_tag MAC_TMRQ_REGS2;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS3_tag MAC_TMRQ_REGS3;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS4_tag MAC_TMRQ_REGS4;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS5_tag MAC_TMRQ_REGS5;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS6_tag MAC_TMRQ_REGS6;
  GMAC_MAC_INDIR_ACCESS_DATA_MAC_TMRQ_REGS7_tag MAC_TMRQ_REGS7;
} GMAC_MAC_INDIR_ACCESS_DATA_tag;

typedef union GMAC_MAC_TIMESTAMP_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 TSENA:1;
    vuint32 TSCFUPDT:1;
    vuint32 TSINIT:1;
    vuint32 TSUPDT:1;
    vuint32 RESERVED_TSTRIG:1;
    vuint32 TSADDREG:1;
    vuint32 PTGE:1;
    vuint32 RESERVED_7:1;
    vuint32 TSENALL:1;
    vuint32 TSCTRLSSR:1;
    vuint32 TSVER2ENA:1;
    vuint32 TSIPENA:1;
    vuint32 TSIPV6ENA:1;
    vuint32 TSIPV4ENA:1;
    vuint32 TSEVNTENA:1;
    vuint32 TSMSTRENA:1;
    vuint32 SNAPTYPSEL:2;
    vuint32 TSENMACADDR:1;
    vuint32 RESERVED_CSC:1;
    vuint32 ESTI:1;
    vuint32 RESERVED_23_21:3;
    vuint32 TXTSSTSM:1;
    vuint32 RESERVED_27_25:3;
    vuint32 AV8021ASMEN:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MAC_TIMESTAMP_CONTROL_tag;

typedef union GMAC_MAC_SUB_SECOND_INCREMENT_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_7_0:8;
    vuint32 SNSINC:8;
    vuint32 SSINC:8;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MAC_SUB_SECOND_INCREMENT_tag;

typedef union GMAC_MAC_SYSTEM_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSS:32;
  } B;
} GMAC_MAC_SYSTEM_TIME_SECONDS_tag;

typedef union GMAC_MAC_SYSTEM_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSS:31;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_MAC_SYSTEM_TIME_NANOSECONDS_tag;

typedef union GMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_union_tag {
  vuint32 R;
  struct {
    vuint32 TSS:32;
  } B;
} GMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_tag;

typedef union GMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSS:31;
    vuint32 ADDSUB:1;
  } B;
} GMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_tag;

typedef union GMAC_MAC_TIMESTAMP_ADDEND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSAR:32;
  } B;
} GMAC_MAC_TIMESTAMP_ADDEND_tag;

typedef union GMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSHWR:16;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_tag;

typedef union GMAC_MAC_TIMESTAMP_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSOVF:1;
    vuint32 TSTARGT0:1;
    vuint32 RESERVED_AUXTSTRIG:1;
    vuint32 TSTRGTERR0:1;
    vuint32 TSTARGT1:1;
    vuint32 TSTRGTERR1:1;
    vuint32 TSTARGT2:1;
    vuint32 TSTRGTERR2:1;
    vuint32 TSTARGT3:1;
    vuint32 TSTRGTERR3:1;
    vuint32 RESERVED_14_10:5;
    vuint32 TXTSSIS:1;
    vuint32 RESERVED_ATSSTN:4;
    vuint32 RESERVED_23_20:4;
    vuint32 RESERVED_ATSSTM:1;
    vuint32 RESERVED_ATSNS:5;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MAC_TIMESTAMP_STATUS_tag;

typedef union GMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXTSSLO:31;
    vuint32 TXTSSMIS:1;
  } B;
} GMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_tag;

typedef union GMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXTSSHI:32;
  } B;
} GMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_tag;

typedef union GMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_union_tag {
  vuint32 R;
  struct {
    vuint32 OSTIAC:32;
  } B;
} GMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_tag;

typedef union GMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_union_tag {
  vuint32 R;
  struct {
    vuint32 OSTEAC:32;
  } B;
} GMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_tag;

typedef union GMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSIC:32;
  } B;
} GMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_tag;

typedef union GMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSEC:32;
  } B;
} GMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_tag;

typedef union GMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_7_0:8;
    vuint32 TSICSNS:8;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_tag;

typedef union GMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_7_0:8;
    vuint32 TSECSNS:8;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_tag;

typedef union GMAC_MAC_TIMESTAMP_INGRESS_LATENCY_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_7_0:8;
    vuint32 ITLSNS:8;
    vuint32 ITLNS:12;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MAC_TIMESTAMP_INGRESS_LATENCY_tag;

typedef union GMAC_MAC_TIMESTAMP_EGRESS_LATENCY_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_7_0:8;
    vuint32 ETLSNS:8;
    vuint32 ETLNS:12;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MAC_TIMESTAMP_EGRESS_LATENCY_tag;

typedef union GMAC_MAC_PPS_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSCTRL_PPSCMD:4;
    vuint32 PPSEN0:1;
    vuint32 TRGTMODSEL0:2;
    vuint32 MCGREN0:1;
    vuint32 PPSCMD1:4;
    vuint32 RESERVED_12:1;
    vuint32 TRGTMODSEL1:2;
    vuint32 MCGREN1:1;
    vuint32 PPSCMD2:4;
    vuint32 RESERVED_20:1;
    vuint32 TRGTMODSEL2:2;
    vuint32 MCGREN2:1;
    vuint32 PPSCMD3:4;
    vuint32 TIMESEL:1;
    vuint32 TRGTMODSEL3:2;
    vuint32 MCGREN3:1;
  } B;
} GMAC_MAC_PPS_CONTROL_tag;

typedef union GMAC_MAC_PPS0_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH0:32;
  } B;
} GMAC_MAC_PPS0_TARGET_TIME_SECONDS_tag;

typedef union GMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL0:31;
    vuint32 TRGTBUSY0:1;
  } B;
} GMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_tag;

typedef union GMAC_MAC_PPS0_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT0:32;
  } B;
} GMAC_MAC_PPS0_INTERVAL_tag;

typedef union GMAC_MAC_PPS0_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH0:32;
  } B;
} GMAC_MAC_PPS0_WIDTH_tag;

typedef union GMAC_MAC_PPS1_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH1:32;
  } B;
} GMAC_MAC_PPS1_TARGET_TIME_SECONDS_tag;

typedef union GMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL1:31;
    vuint32 TRGTBUSY1:1;
  } B;
} GMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_tag;

typedef union GMAC_MAC_PPS1_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT1:32;
  } B;
} GMAC_MAC_PPS1_INTERVAL_tag;

typedef union GMAC_MAC_PPS1_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH1:32;
  } B;
} GMAC_MAC_PPS1_WIDTH_tag;

typedef union GMAC_MAC_PPS2_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH2:32;
  } B;
} GMAC_MAC_PPS2_TARGET_TIME_SECONDS_tag;

typedef union GMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL2:31;
    vuint32 TRGTBUSY2:1;
  } B;
} GMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_tag;

typedef union GMAC_MAC_PPS2_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT2:32;
  } B;
} GMAC_MAC_PPS2_INTERVAL_tag;

typedef union GMAC_MAC_PPS2_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH2:32;
  } B;
} GMAC_MAC_PPS2_WIDTH_tag;

typedef union GMAC_MAC_PPS3_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH3:32;
  } B;
} GMAC_MAC_PPS3_TARGET_TIME_SECONDS_tag;

typedef union GMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL3:31;
    vuint32 TRGTBUSY3:1;
  } B;
} GMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_tag;

typedef union GMAC_MAC_PPS3_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT3:32;
  } B;
} GMAC_MAC_PPS3_INTERVAL_tag;

typedef union GMAC_MAC_PPS3_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH3:32;
  } B;
} GMAC_MAC_PPS3_WIDTH_tag;

typedef union GMAC_MTL_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_0:1;
    vuint32 DTXSTS:1;
    vuint32 RAA:1;
    vuint32 RESERVED_4_3:2;
    vuint32 SCHALG:2;
    vuint32 RESERVED_7:1;
    vuint32 CNTPRST:1;
    vuint32 CNTCLR:1;
    vuint32 RESERVED_13_10:4;
    vuint32 RXPED:1;
    vuint32 FRPE:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_MTL_OPERATION_MODE_tag;

typedef union GMAC_MTL_DBG_CTL_union_tag {
  vuint32 R;
  struct {
    vuint32 FDBGEN:1;
    vuint32 DBGMOD:1;
    vuint32 BYTEEN:2;
    vuint32 RESERVED_4:1;
    vuint32 PKTSTATE:2;
    vuint32 RESERVED_7:1;
    vuint32 RSTALL:1;
    vuint32 RSTSEL:1;
    vuint32 FIFORDEN:1;
    vuint32 FIFOWREN:1;
    vuint32 FIFOSEL:2;
    vuint32 PKTIE:1;
    vuint32 STSIE:1;
    vuint32 EIEE:1;
    vuint32 EIAEE:1;
    vuint32 EIEC:1;
    vuint32 RESERVED_31_19:13;
  } B;
} GMAC_MTL_DBG_CTL_tag;

typedef union GMAC_MTL_DBG_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 FIFOBUSY:1;
    vuint32 PKTSTATE:2;
    vuint32 BYTEEN:2;
    vuint32 RESERVED_7_5:3;
    vuint32 PKTI:1;
    vuint32 STSI:1;
    vuint32 RESERVED_14_10:5;
    vuint32 LOCR:17;
  } B;
} GMAC_MTL_DBG_STS_tag;

typedef union GMAC_MTL_FIFO_DEBUG_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 FDBGDATA:32;
  } B;
} GMAC_MTL_FIFO_DEBUG_DATA_tag;

typedef union GMAC_MTL_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 Q0IS:1;
    vuint32 Q1IS:1;
    vuint32 Q2IS:1;
    vuint32 RESERVED_Q3IS:1;
    vuint32 RESERVED_Q4IS:1;
    vuint32 RESERVED_Q5IS:1;
    vuint32 RESERVED_Q6IS:1;
    vuint32 RESERVED_Q7IS:1;
    vuint32 RESERVED_15_8:8;
    vuint32 RESERVED_MACIS:1;
    vuint32 DBGIS:1;
    vuint32 ESTIS:1;
    vuint32 RESERVED_22_19:4;
    vuint32 MTLPIS:1;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MTL_INTERRUPT_STATUS_tag;

typedef union GMAC_MTL_RXQ_DMA_MAP0_union_tag {
  vuint32 R;
  struct {
    vuint32 Q0MDMACH:2;
    vuint32 RESERVED_3_Y:2;
    vuint32 Q0DDMACH:1;
    vuint32 RESERVED_7_5:3;
    vuint32 Q1MDMACH:2;
    vuint32 RESERVED_11_Y:2;
    vuint32 Q1DDMACH:1;
    vuint32 RESERVED_15_13:3;
    vuint32 Q2MDMACH:2;
    vuint32 RESERVED_19_Y:2;
    vuint32 Q2DDMACH:1;
    vuint32 RESERVED_23_21:3;
    vuint32 RESERVED_Q3MDMACH:2;
    vuint32 RESERVED_27_Y:2;
    vuint32 RESERVED_Q3DDMACH:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_RXQ_DMA_MAP0_tag;

typedef union GMAC_MTL_TBS_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 ESTM:1;
    vuint32 LEOV:1;
    vuint32 RESERVED_3_2:2;
    vuint32 LEGOS:3;
    vuint32 RESERVED_7:1;
    vuint32 LEOS:24;
  } B;
} GMAC_MTL_TBS_CTRL_tag;

typedef union GMAC_MTL_EST_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 EEST:1;
    vuint32 SSWL:1;
    vuint32 RESERVED_2:1;
    vuint32 QHLBF:1;
    vuint32 DDBF:1;
    vuint32 DFBS:1;
    vuint32 LCSE:2;
    vuint32 TILS:3;
    vuint32 RESERVED_11:1;
    vuint32 CTOV:12;
    vuint32 PTOV:8;
  } B;
} GMAC_MTL_EST_CONTROL_tag;

typedef union GMAC_MTL_EST_EXT_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 OVHD:6;
    vuint32 RESERVED_31_6:26;
  } B;
} GMAC_MTL_EST_EXT_CONTROL_tag;

typedef union GMAC_MTL_EST_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 SWLC:1;
    vuint32 BTRE:1;
    vuint32 HLBF:1;
    vuint32 HLBS:1;
    vuint32 CGCE:1;
    vuint32 RESERVED_6_5:2;
    vuint32 SWOL:1;
    vuint32 BTRL:8;
    vuint32 CGSN:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MTL_EST_STATUS_tag;

typedef union GMAC_MTL_EST_SCH_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 SEQN:3;
    vuint32 RESERVED_31_X:29;
  } B;
} GMAC_MTL_EST_SCH_ERROR_tag;

typedef union GMAC_MTL_EST_FRM_SIZE_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 FEQN:3;
    vuint32 RESERVED_31_X:29;
  } B;
} GMAC_MTL_EST_FRM_SIZE_ERROR_tag;

typedef union GMAC_MTL_EST_FRM_SIZE_CAPTURE_union_tag {
  vuint32 R;
  struct {
    vuint32 HBFS:15;
    vuint32 RESERVED_15:1;
    vuint32 HBFQ:2;
    vuint32 RESERVED_31_X:14;
  } B;
} GMAC_MTL_EST_FRM_SIZE_CAPTURE_tag;

typedef union GMAC_MTL_EST_INTR_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 IECC:1;
    vuint32 IEBE:1;
    vuint32 IEHF:1;
    vuint32 IEHS:1;
    vuint32 CGCE:1;
    vuint32 RESERVED_31_5:27;
  } B;
} GMAC_MTL_EST_INTR_ENABLE_tag;

typedef union GMAC_MTL_EST_GCL_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SRWO:1;
    vuint32 R1W0:1;
    vuint32 GCRR:1;
    vuint32 RESERVED_3:1;
    vuint32 DBGM:1;
    vuint32 DBGB:1;
    vuint32 RESERVED_7_6:2;
    vuint32 ADDR:8;
    vuint32 RESERVED_20_Y:5;
    vuint32 ESTEIEE:1;
    vuint32 ESTEIAEE:1;
    vuint32 ESTEIEC:1;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MTL_EST_GCL_CONTROL_tag;

typedef union GMAC_MTL_EST_GCL_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 GCD:32;
  } B;
} GMAC_MTL_EST_GCL_DATA_tag;

typedef union GMAC_MTL_FPE_CTRL_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 AFSZ:2;
    vuint32 RESERVED_7_2:6;
    vuint32 PEC:3;
    vuint32 RESERVED_15_Y:5;
    vuint32 RESERVED_27_16:12;
    vuint32 HRS:1;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_FPE_CTRL_STS_tag;

typedef union GMAC_MTL_FPE_ADVANCE_union_tag {
  vuint32 R;
  struct {
    vuint32 HADV:16;
    vuint32 RADV:16;
  } B;
} GMAC_MTL_FPE_ADVANCE_tag;

typedef union GMAC_MTL_RXP_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 NVE:6;
    vuint32 RESERVED_15_X:10;
    vuint32 NPE:6;
    vuint32 RESERVED_29_X:8;
    vuint32 ELIRS:1;
    vuint32 RXPI:1;
  } B;
} GMAC_MTL_RXP_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 NVEOVIS:1;
    vuint32 NPEOVIS:1;
    vuint32 FOOVIS:1;
    vuint32 PDRFIS:1;
    vuint32 RESERVED_15_4:12;
    vuint32 NVEOVIE:1;
    vuint32 NPEOVIE:1;
    vuint32 FOOVIE:1;
    vuint32 PDRFIE:1;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXP_DROP_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPDC:31;
    vuint32 RXPDCOVF:1;
  } B;
} GMAC_MTL_RXP_DROP_CNT_tag;

typedef union GMAC_MTL_RXP_ERROR_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPEC:31;
    vuint32 RXPECOVF:1;
  } B;
} GMAC_MTL_RXP_ERROR_CNT_tag;

typedef union GMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDR:8;
    vuint32 RESERVED_15_X:8;
    vuint32 WRRDN:1;
    vuint32 RESERVED_19_17:3;
    vuint32 RXPEIEE:1;
    vuint32 RXPEIAEE:1;
    vuint32 RXPEIEC:1;
    vuint32 RESERVED_30_23:8;
    vuint32 STARTBUSY:1;
  } B;
} GMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXP_INDIRECT_ACC_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 DATA:32;
  } B;
} GMAC_MTL_RXP_INDIRECT_ACC_DATA_tag;

typedef union GMAC_MTL_RXP_BYPASS_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPBC:31;
    vuint32 RXPBCOF:1;
  } B;
} GMAC_MTL_RXP_BYPASS_CNT_tag;

typedef union GMAC_MTL_ECC_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 MTXEE:1;
    vuint32 MRXEE:1;
    vuint32 MESTEE:1;
    vuint32 MRXPEE:1;
    vuint32 RESERVED_TSOEE:1;
    vuint32 RESERVED_DSCEE:1;
    vuint32 RESERVED_7_6:2;
    vuint32 MEEAO:1;
    vuint32 RESERVED_31_9:23;
  } B;
} GMAC_MTL_ECC_CONTROL_tag;

typedef union GMAC_MTL_SAFETY_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 MECIS:1;
    vuint32 MEUIS:1;
    vuint32 RESERVED_30_2:29;
    vuint32 RESERVED_MCSIS:1;
  } B;
} GMAC_MTL_SAFETY_INTERRUPT_STATUS_tag;

typedef union GMAC_MTL_ECC_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCEIE:1;
    vuint32 RESERVED_3_1:3;
    vuint32 RXCEIE:1;
    vuint32 RESERVED_7_5:3;
    vuint32 ECEIE:1;
    vuint32 RESERVED_11_9:3;
    vuint32 RPCEIE:1;
    vuint32 RESERVED_31_13:19;
  } B;
} GMAC_MTL_ECC_INTERRUPT_ENABLE_tag;

typedef union GMAC_MTL_ECC_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCES:1;
    vuint32 TXAMS:1;
    vuint32 TXUES:1;
    vuint32 RESERVED_3:1;
    vuint32 RXCES:1;
    vuint32 RXAMS:1;
    vuint32 RXUES:1;
    vuint32 RESERVED_7:1;
    vuint32 ECES:1;
    vuint32 EAMS:1;
    vuint32 EUES:1;
    vuint32 RESERVED_11:1;
    vuint32 RPCES:1;
    vuint32 RPAMS:1;
    vuint32 RPUES:1;
    vuint32 RESERVED_31_15:17;
  } B;
} GMAC_MTL_ECC_INTERRUPT_STATUS_tag;

typedef union GMAC_MTL_ECC_ERR_STS_RCTL_union_tag {
  vuint32 R;
  struct {
    vuint32 EESRE:1;
    vuint32 EMS:3;
    vuint32 CCES:1;
    vuint32 CUES:1;
    vuint32 RESERVED_31_6:26;
  } B;
} GMAC_MTL_ECC_ERR_STS_RCTL_tag;

typedef union GMAC_MTL_ECC_ERR_ADDR_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ECEAS:16;
    vuint32 EUEAS:16;
  } B;
} GMAC_MTL_ECC_ERR_ADDR_STATUS_tag;

typedef union GMAC_MTL_ECC_ERR_CNTR_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ECECS:8;
    vuint32 RESERVED_15_8:8;
    vuint32 EUECS:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_MTL_ECC_ERR_CNTR_STATUS_tag;

typedef union GMAC_MTL_DPP_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 EDPP:1;
    vuint32 OPE:1;
    vuint32 RESERVED_EPSI:1;
    vuint32 RESERVED_3:1;
    vuint32 RESERVED_IPETID:1;
    vuint32 RESERVED_IPETH:1;
    vuint32 IPETRD:1;
    vuint32 IPEMTF:1;
    vuint32 IPEMTS:1;
    vuint32 IPERID:1;
    vuint32 RESERVED_IPEASW:1;
    vuint32 RESERVED_IPEMSW:1;
    vuint32 RESERVED_IPEASR:1;
    vuint32 IPEMTBU:1;
    vuint32 IPEMTFC:1;
    vuint32 IPEMRWC:1;
    vuint32 RESERVED_IPEDC:1;
    vuint32 RESERVED_31_17:15;
  } B;
} GMAC_MTL_DPP_CONTROL_tag;

typedef union GMAC_MTL_DPP_ECC_EIC_union_tag {
  vuint32 R;
  struct {
    vuint32 BLEI:8;
    vuint32 RESERVED_15_8:8;
    vuint32 RESERVED_16:1;
    vuint32 RESERVED_31_17:15;
  } B;
} GMAC_MTL_DPP_ECC_EIC_tag;

typedef union GMAC_MTL_TXQ0_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FTQ:1;
    vuint32 TSF:1;
    vuint32 TXQEN:2;
    vuint32 TTC:3;
    vuint32 RESERVED_15_7:9;
    vuint32 TQS:6;
    vuint32 RESERVED_31_Y:10;
  } B;
} GMAC_MTL_TXQ0_OPERATION_MODE_tag;

typedef union GMAC_MTL_TXQ0_UNDERFLOW_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFRMCNT:11;
    vuint32 UFCNTOVF:1;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_MTL_TXQ0_UNDERFLOW_tag;

typedef union GMAC_MTL_TXQ0_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 TXQPAUSED:1;
    vuint32 TRCSTS:2;
    vuint32 TWCSTS:1;
    vuint32 TXQSTS:1;
    vuint32 TXSTSFSTS:1;
    vuint32 RESERVED_15_6:10;
    vuint32 PTXQ:3;
    vuint32 RESERVED_19:1;
    vuint32 STXSTSF:3;
    vuint32 RESERVED_31_23:9;
  } B;
} GMAC_MTL_TXQ0_DEBUG_tag;

typedef union GMAC_MTL_TXQ0_ETS_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ABS:24;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MTL_TXQ0_ETS_STATUS_tag;

typedef union GMAC_MTL_TXQ0_QUANTUM_WEIGHT_union_tag {
  vuint32 R;
  struct {
    vuint32 ISCQW:21;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MTL_TXQ0_QUANTUM_WEIGHT_tag;

typedef union GMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNFIS:1;
    vuint32 ABPSIS:1;
    vuint32 RESERVED_7_2:6;
    vuint32 TXUIE:1;
    vuint32 ABPSIE:1;
    vuint32 RESERVED_15_10:6;
    vuint32 RXOVFIS:1;
    vuint32 RESERVED_23_17:7;
    vuint32 RXOIE:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXQ0_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RTCf:2;
    vuint32 RESERVED_2:1;
    vuint32 FUP:1;
    vuint32 FEP:1;
    vuint32 RSF:1;
    vuint32 DIS_TCP_EF:1;
    vuint32 EHFC:1;
    vuint32 RFA:5;
    vuint32 RESERVED_13_Y:1;
    vuint32 RFD:5;
    vuint32 RESERVED_19_Y:1;
    vuint32 RQS:6;
    vuint32 RESERVED_31_Y:6;
  } B;
} GMAC_MTL_RXQ0_OPERATION_MODE_tag;

typedef union GMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 OVFPKTCNT:11;
    vuint32 OVFCNTOVF:1;
    vuint32 RESERVED_15_12:4;
    vuint32 MISPKTCNT:11;
    vuint32 MISCNTOVF:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_tag;

typedef union GMAC_MTL_RXQ0_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RWCSTS:1;
    vuint32 RRCSTS:2;
    vuint32 RESERVED_3:1;
    vuint32 RXQSTS:2;
    vuint32 RESERVED_15_6:10;
    vuint32 PRXQ:14;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MTL_RXQ0_DEBUG_tag;

typedef union GMAC_MTL_RXQ0_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ_WEGT:3;
    vuint32 RXQ_FRM_ARBIT:1;
    vuint32 RESERVED_31_4:28;
  } B;
} GMAC_MTL_RXQ0_CONTROL_tag;

typedef union GMAC_MTL_TXQ1_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FTQ:1;
    vuint32 TSF:1;
    vuint32 TXQEN:2;
    vuint32 TTC:3;
    vuint32 RESERVED_15_7:9;
    vuint32 TQS:6;
    vuint32 RESERVED_31_Y:10;
  } B;
} GMAC_MTL_TXQ1_OPERATION_MODE_tag;

typedef union GMAC_MTL_TXQ1_UNDERFLOW_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFRMCNT:11;
    vuint32 UFCNTOVF:1;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_MTL_TXQ1_UNDERFLOW_tag;

typedef union GMAC_MTL_TXQ1_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 TXQPAUSED:1;
    vuint32 TRCSTS:2;
    vuint32 TWCSTS:1;
    vuint32 TXQSTS:1;
    vuint32 TXSTSFSTS:1;
    vuint32 RESERVED_15_6:10;
    vuint32 PTXQ:3;
    vuint32 RESERVED_19:1;
    vuint32 STXSTSF:3;
    vuint32 RESERVED_31_23:9;
  } B;
} GMAC_MTL_TXQ1_DEBUG_tag;

typedef union GMAC_MTL_TXQ1_ETS_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_1_0:2;
    vuint32 AVALG:1;
    vuint32 CC:1;
    vuint32 SLC:3;
    vuint32 RESERVED_31_7:25;
  } B;
} GMAC_MTL_TXQ1_ETS_CONTROL_tag;

typedef union GMAC_MTL_TXQ1_ETS_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ABS:24;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MTL_TXQ1_ETS_STATUS_tag;

typedef union GMAC_MTL_TXQ1_QUANTUM_WEIGHT_union_tag {
  vuint32 R;
  struct {
    vuint32 ISCQW:21;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MTL_TXQ1_QUANTUM_WEIGHT_tag;

typedef union GMAC_MTL_TXQ1_SENDSLOPECREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 SSC:14;
    vuint32 RESERVED_31_14:18;
  } B;
} GMAC_MTL_TXQ1_SENDSLOPECREDIT_tag;

typedef union GMAC_MTL_TXQ1_HICREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 HC:29;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_TXQ1_HICREDIT_tag;

typedef union GMAC_MTL_TXQ1_LOCREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 LC:29;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_TXQ1_LOCREDIT_tag;

typedef union GMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNFIS:1;
    vuint32 ABPSIS:1;
    vuint32 RESERVED_7_2:6;
    vuint32 TXUIE:1;
    vuint32 ABPSIE:1;
    vuint32 RESERVED_15_10:6;
    vuint32 RXOVFIS:1;
    vuint32 RESERVED_23_17:7;
    vuint32 RXOIE:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXQ1_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RTCf:2;
    vuint32 RESERVED_2:1;
    vuint32 FUP:1;
    vuint32 FEP:1;
    vuint32 RSF:1;
    vuint32 DIS_TCP_EF:1;
    vuint32 EHFC:1;
    vuint32 RFA:5;
    vuint32 RESERVED_13_Y:1;
    vuint32 RFD:5;
    vuint32 RESERVED_19_Y:1;
    vuint32 RQS:6;
    vuint32 RESERVED_31_Y:6;
  } B;
} GMAC_MTL_RXQ1_OPERATION_MODE_tag;

typedef union GMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 OVFPKTCNT:11;
    vuint32 OVFCNTOVF:1;
    vuint32 RESERVED_15_12:4;
    vuint32 MISPKTCNT:11;
    vuint32 MISCNTOVF:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_tag;

typedef union GMAC_MTL_RXQ1_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RWCSTS:1;
    vuint32 RRCSTS:2;
    vuint32 RESERVED_3:1;
    vuint32 RXQSTS:2;
    vuint32 RESERVED_15_6:10;
    vuint32 PRXQ:14;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MTL_RXQ1_DEBUG_tag;

typedef union GMAC_MTL_RXQ1_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ_WEGT:3;
    vuint32 RXQ_FRM_ARBIT:1;
    vuint32 RESERVED_31_4:28;
  } B;
} GMAC_MTL_RXQ1_CONTROL_tag;

typedef union GMAC_MTL_TXQ2_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FTQ:1;
    vuint32 TSF:1;
    vuint32 TXQEN:2;
    vuint32 TTC:3;
    vuint32 RESERVED_15_7:9;
    vuint32 TQS:6;
    vuint32 RESERVED_31_Y:10;
  } B;
} GMAC_MTL_TXQ2_OPERATION_MODE_tag;

typedef union GMAC_MTL_TXQ2_UNDERFLOW_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFRMCNT:11;
    vuint32 UFCNTOVF:1;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_MTL_TXQ2_UNDERFLOW_tag;

typedef union GMAC_MTL_TXQ2_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 TXQPAUSED:1;
    vuint32 TRCSTS:2;
    vuint32 TWCSTS:1;
    vuint32 TXQSTS:1;
    vuint32 TXSTSFSTS:1;
    vuint32 RESERVED_15_6:10;
    vuint32 PTXQ:3;
    vuint32 RESERVED_19:1;
    vuint32 STXSTSF:3;
    vuint32 RESERVED_31_23:9;
  } B;
} GMAC_MTL_TXQ2_DEBUG_tag;

typedef union GMAC_MTL_TXQ2_ETS_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_1_0:2;
    vuint32 AVALG:1;
    vuint32 CC:1;
    vuint32 SLC:3;
    vuint32 RESERVED_31_7:25;
  } B;
} GMAC_MTL_TXQ2_ETS_CONTROL_tag;

typedef union GMAC_MTL_TXQ2_ETS_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ABS:24;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_MTL_TXQ2_ETS_STATUS_tag;

typedef union GMAC_MTL_TXQ2_QUANTUM_WEIGHT_union_tag {
  vuint32 R;
  struct {
    vuint32 ISCQW:21;
    vuint32 RESERVED_31_21:11;
  } B;
} GMAC_MTL_TXQ2_QUANTUM_WEIGHT_tag;

typedef union GMAC_MTL_TXQ2_SENDSLOPECREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 SSC:14;
    vuint32 RESERVED_31_14:18;
  } B;
} GMAC_MTL_TXQ2_SENDSLOPECREDIT_tag;

typedef union GMAC_MTL_TXQ2_HICREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 HC:29;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_TXQ2_HICREDIT_tag;

typedef union GMAC_MTL_TXQ2_LOCREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 LC:29;
    vuint32 RESERVED_31_29:3;
  } B;
} GMAC_MTL_TXQ2_LOCREDIT_tag;

typedef union GMAC_MTL_Q2_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNFIS:1;
    vuint32 ABPSIS:1;
    vuint32 RESERVED_7_2:6;
    vuint32 TXUIE:1;
    vuint32 ABPSIE:1;
    vuint32 RESERVED_15_10:6;
    vuint32 RXOVFIS:1;
    vuint32 RESERVED_23_17:7;
    vuint32 RXOIE:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_MTL_Q2_INTERRUPT_CONTROL_STATUS_tag;

typedef union GMAC_MTL_RXQ2_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RTCf:2;
    vuint32 RESERVED_2:1;
    vuint32 FUP:1;
    vuint32 FEP:1;
    vuint32 RSF:1;
    vuint32 DIS_TCP_EF:1;
    vuint32 EHFC:1;
    vuint32 RFA:5;
    vuint32 RESERVED_13_Y:1;
    vuint32 RFD:5;
    vuint32 RESERVED_19_Y:1;
    vuint32 RQS:6;
    vuint32 RESERVED_31_Y:6;
  } B;
} GMAC_MTL_RXQ2_OPERATION_MODE_tag;

typedef union GMAC_MTL_RXQ2_MISSED_PACKET_OVERFLOW_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 OVFPKTCNT:11;
    vuint32 OVFCNTOVF:1;
    vuint32 RESERVED_15_12:4;
    vuint32 MISPKTCNT:11;
    vuint32 MISCNTOVF:1;
    vuint32 RESERVED_31_28:4;
  } B;
} GMAC_MTL_RXQ2_MISSED_PACKET_OVERFLOW_CNT_tag;

typedef union GMAC_MTL_RXQ2_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RWCSTS:1;
    vuint32 RRCSTS:2;
    vuint32 RESERVED_3:1;
    vuint32 RXQSTS:2;
    vuint32 RESERVED_15_6:10;
    vuint32 PRXQ:14;
    vuint32 RESERVED_31_30:2;
  } B;
} GMAC_MTL_RXQ2_DEBUG_tag;

typedef union GMAC_MTL_RXQ2_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ_WEGT:3;
    vuint32 RXQ_FRM_ARBIT:1;
    vuint32 RESERVED_31_4:28;
  } B;
} GMAC_MTL_RXQ2_CONTROL_tag;

typedef union GMAC_DMA_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 SWR:1;
    vuint32 DA:1;
    vuint32 TAA:3;
    vuint32 RESERVED_7_5:3;
    vuint32 RESERVED_DSPW:1;
    vuint32 ARBC:1;
    vuint32 RESERVED_SCSW:1;
    vuint32 TXPR:1;
    vuint32 PR:3;
    vuint32 RESERVED_15:1;
    vuint32 INTMf:2;
    vuint32 RESERVED_18:1;
    vuint32 RESERVED_DCHE:1;
    vuint32 RESERVED_TNDF:2;
    vuint32 RESERVED_RNDF:2;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_DMA_MODE_tag;

typedef union GMAC_DMA_SYSBUS_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FB:1;
    vuint32 RESERVED_BLEN4:1;
    vuint32 RESERVED_BLEN8:1;
    vuint32 RESERVED_BLEN16:1;
    vuint32 RESERVED_BLEN32:1;
    vuint32 RESERVED_BLEN64:1;
    vuint32 RESERVED_BLEN128:1;
    vuint32 RESERVED_BLEN256:1;
    vuint32 RESERVED_9_8:2;
    vuint32 RESERVED_AALE:1;
    vuint32 RESERVED_EAME:1;
    vuint32 AAL:1;
    vuint32 RESERVED_ONEKBBE:1;
    vuint32 MB:1;
    vuint32 RB:1;
    vuint32 RESERVED_RD_OSR_LMT:3;
    vuint32 RESERVED_23_Y:5;
    vuint32 RESERVED_WR_OSR_LMT:3;
    vuint32 RESERVED_29_Y:3;
    vuint32 RESERVED_LPI_XIT_PKT:1;
    vuint32 RESERVED_EN_LPI:1;
  } B;
} GMAC_DMA_SYSBUS_MODE_tag;

typedef union GMAC_DMA_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 DC0IS:1;
    vuint32 DC1IS:1;
    vuint32 DC2IS:1;
    vuint32 RESERVED_DC3IS:1;
    vuint32 RESERVED_DC4IS:1;
    vuint32 RESERVED_DC5IS:1;
    vuint32 RESERVED_DC6IS:1;
    vuint32 RESERVED_DC7IS:1;
    vuint32 RESERVED_15_8:8;
    vuint32 MTLIS:1;
    vuint32 MACIS:1;
    vuint32 RESERVED_31_18:14;
  } B;
} GMAC_DMA_INTERRUPT_STATUS_tag;

typedef union GMAC_DMA_DEBUG_STATUS0_union_tag {
  vuint32 R;
  struct {
    vuint32 AXWHSTS:1;
    vuint32 RESERVED_AXRHSTS:1;
    vuint32 RESERVED_7_2:6;
    vuint32 RPS0:4;
    vuint32 TPS0:4;
    vuint32 RPS1:4;
    vuint32 TPS1:4;
    vuint32 RPS2:4;
    vuint32 TPS2:4;
  } B;
} GMAC_DMA_DEBUG_STATUS0_tag;

typedef union GMAC_DMA_TBS_CTRL0_union_tag {
  vuint32 R;
  struct {
    vuint32 FTOV:1;
    vuint32 RESERVED_3_1:3;
    vuint32 FGOS:3;
    vuint32 RESERVED_7:1;
    vuint32 FTOS:24;
  } B;
} GMAC_DMA_TBS_CTRL0_tag;

typedef union GMAC_DMA_TBS_CTRL1_union_tag {
  vuint32 R;
  struct {
    vuint32 FTOV:1;
    vuint32 RESERVED_3_1:3;
    vuint32 FGOS:3;
    vuint32 RESERVED_7:1;
    vuint32 FTOS:24;
  } B;
} GMAC_DMA_TBS_CTRL1_tag;

typedef union GMAC_DMA_TBS_CTRL2_union_tag {
  vuint32 R;
  struct {
    vuint32 FTOV:1;
    vuint32 RESERVED_3_1:3;
    vuint32 FGOS:3;
    vuint32 RESERVED_7:1;
    vuint32 FTOS:24;
  } B;
} GMAC_DMA_TBS_CTRL2_tag;

typedef union GMAC_DMA_TBS_CTRL3_union_tag {
  vuint32 R;
  struct {
    vuint32 FTOV:1;
    vuint32 RESERVED_3_1:3;
    vuint32 FGOS:3;
    vuint32 RESERVED_7:1;
    vuint32 FTOS:24;
  } B;
} GMAC_DMA_TBS_CTRL3_tag;

typedef union GMAC_DMA_SAFETY_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 DECIS:1;
    vuint32 DEUIS:1;
    vuint32 RESERVED_27_2:26;
    vuint32 MSCIS:1;
    vuint32 MSUIS:1;
    vuint32 RESERVED_30:1;
    vuint32 MCSIS:1;
  } B;
} GMAC_DMA_SAFETY_INTERRUPT_STATUS_tag;

typedef union GMAC_DMA_CH0_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_MSS:14;
    vuint32 RESERVED_15_14:2;
    vuint32 PBLX8:1;
    vuint32 RESERVED_17:1;
    vuint32 DSL:3;
    vuint32 RESERVED_23_21:3;
    vuint32 SPH:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_DMA_CH0_CONTROL_tag;

typedef union GMAC_DMA_CH0_TX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 ST:1;
    vuint32 TCW:3;
    vuint32 OSF:1;
    vuint32 RESERVED_11_5:7;
    vuint32 RESERVED_TSE:1;
    vuint32 RESERVED_TSE_MODE:2;
    vuint32 RESERVED_IPBL:1;
    vuint32 TXPBL:6;
    vuint32 ETIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_TQOS:4;
    vuint32 EDSE:1;
    vuint32 TFSEL:2;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_DMA_CH0_TX_CONTROL_tag;

typedef union GMAC_DMA_CH0_RX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SR:1;
    vuint32 RBSZ_X_0:3;
    vuint32 RBSZ_13_Y:11;
    vuint32 RESERVED_15:1;
    vuint32 RXPBL:6;
    vuint32 ERIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_RQOS:4;
    vuint32 RESERVED_30_28:3;
    vuint32 RPF:1;
  } B;
} GMAC_DMA_CH0_RX_CONTROL_tag;

typedef union GMAC_DMA_CH0_TXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDESLA:29;
  } B;
} GMAC_DMA_CH0_TXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH0_RXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDESLA:29;
  } B;
} GMAC_DMA_CH0_RXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH0_TXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDTP:29;
  } B;
} GMAC_DMA_CH0_TXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH0_RXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDTP:29;
  } B;
} GMAC_DMA_CH0_RXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH0_TXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 TDRL:10;
    vuint32 RESERVED_31_10:22;
  } B;
} GMAC_DMA_CH0_TXDESC_RING_LENGTH_tag;

typedef union GMAC_DMA_CH0_RX_CONTROL2_union_tag {
  vuint32 R;
  struct {
    vuint32 RDRL:10;
    vuint32 RESERVED_X_10:7;
    vuint32 ARBS:7;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_DMA_CH0_RX_CONTROL2_tag;

typedef union GMAC_DMA_CH0_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TIE:1;
    vuint32 TXSE:1;
    vuint32 TBUE:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RIE:1;
    vuint32 RBUE:1;
    vuint32 RSE:1;
    vuint32 RWTE:1;
    vuint32 ETIE:1;
    vuint32 ERIE:1;
    vuint32 FBEE:1;
    vuint32 CDEE:1;
    vuint32 AIE:1;
    vuint32 NIE:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH0_INTERRUPT_ENABLE_tag;

typedef union GMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 RWT:8;
    vuint32 RESERVED_15_8:8;
    vuint32 RWTU:2;
    vuint32 RESERVED_31_18:14;
  } B;
} GMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_tag;

typedef union GMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ESC:1;
    vuint32 ASC:1;
    vuint32 RESERVED_3_2:2;
    vuint32 SIV:12;
    vuint32 RSN:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_tag;

typedef union GMAC_DMA_CH0_CURRENT_APP_TXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTDESAPTR:32;
  } B;
} GMAC_DMA_CH0_CURRENT_APP_TXDESC_tag;

typedef union GMAC_DMA_CH0_CURRENT_APP_RXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRDESAPTR:32;
  } B;
} GMAC_DMA_CH0_CURRENT_APP_RXDESC_tag;

typedef union GMAC_DMA_CH0_CURRENT_APP_TXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTBUFAPTR:32;
  } B;
} GMAC_DMA_CH0_CURRENT_APP_TXBUFFER_tag;

typedef union GMAC_DMA_CH0_CURRENT_APP_RXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRBUFAPTR:32;
  } B;
} GMAC_DMA_CH0_CURRENT_APP_RXBUFFER_tag;

typedef union GMAC_DMA_CH0_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TI:1;
    vuint32 TPS:1;
    vuint32 TBU:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RI:1;
    vuint32 RBU:1;
    vuint32 RPS:1;
    vuint32 RWT:1;
    vuint32 ETI:1;
    vuint32 ERI:1;
    vuint32 FBE:1;
    vuint32 CDE:1;
    vuint32 AIS:1;
    vuint32 NIS:1;
    vuint32 TEB:3;
    vuint32 REB:3;
    vuint32 RESERVED_31_22:10;
  } B;
} GMAC_DMA_CH0_STATUS_tag;

typedef union GMAC_DMA_CH0_MISS_FRAME_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 MFC:11;
    vuint32 RESERVED_14_11:4;
    vuint32 MFCO:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH0_MISS_FRAME_CNT_tag;

typedef union GMAC_DMA_CH0_RXP_ACCEPT_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAC:31;
    vuint32 RXPACOF:1;
  } B;
} GMAC_DMA_CH0_RXP_ACCEPT_CNT_tag;

typedef union GMAC_DMA_CH0_RX_ERI_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 ECNT:12;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_DMA_CH0_RX_ERI_CNT_tag;

typedef union GMAC_DMA_CH1_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_MSS:14;
    vuint32 RESERVED_15_14:2;
    vuint32 PBLX8:1;
    vuint32 RESERVED_17:1;
    vuint32 DSL:3;
    vuint32 RESERVED_23_21:3;
    vuint32 SPH:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_DMA_CH1_CONTROL_tag;

typedef union GMAC_DMA_CH1_TX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 ST:1;
    vuint32 TCW:3;
    vuint32 OSF:1;
    vuint32 RESERVED_11_5:7;
    vuint32 RESERVED_TSE:1;
    vuint32 RESERVED_TSE_MODE:2;
    vuint32 RESERVED_IPBL:1;
    vuint32 TXPBL:6;
    vuint32 ETIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_TQOS:4;
    vuint32 EDSE:1;
    vuint32 TFSEL:2;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_DMA_CH1_TX_CONTROL_tag;

typedef union GMAC_DMA_CH1_RX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SR:1;
    vuint32 RBSZ_X_0:3;
    vuint32 RBSZ_13_Y:11;
    vuint32 RESERVED_15:1;
    vuint32 RXPBL:6;
    vuint32 ERIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_RQOS:4;
    vuint32 RESERVED_30_28:3;
    vuint32 RPF:1;
  } B;
} GMAC_DMA_CH1_RX_CONTROL_tag;

typedef union GMAC_DMA_CH1_TXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDESLA:29;
  } B;
} GMAC_DMA_CH1_TXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH1_RXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDESLA:29;
  } B;
} GMAC_DMA_CH1_RXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH1_TXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDTP:29;
  } B;
} GMAC_DMA_CH1_TXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH1_RXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDTP:29;
  } B;
} GMAC_DMA_CH1_RXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH1_TXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 TDRL:10;
    vuint32 RESERVED_31_10:22;
  } B;
} GMAC_DMA_CH1_TXDESC_RING_LENGTH_tag;

typedef union GMAC_DMA_CH1_RX_CONTROL2_union_tag {
  vuint32 R;
  struct {
    vuint32 RDRL:10;
    vuint32 RESERVED_X_10:7;
    vuint32 ARBS:7;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_DMA_CH1_RX_CONTROL2_tag;

typedef union GMAC_DMA_CH1_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TIE:1;
    vuint32 TXSE:1;
    vuint32 TBUE:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RIE:1;
    vuint32 RBUE:1;
    vuint32 RSE:1;
    vuint32 RWTE:1;
    vuint32 ETIE:1;
    vuint32 ERIE:1;
    vuint32 FBEE:1;
    vuint32 CDEE:1;
    vuint32 AIE:1;
    vuint32 NIE:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH1_INTERRUPT_ENABLE_tag;

typedef union GMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 RWT:8;
    vuint32 RESERVED_15_8:8;
    vuint32 RWTU:2;
    vuint32 RESERVED_31_18:14;
  } B;
} GMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_tag;

typedef union GMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ESC:1;
    vuint32 ASC:1;
    vuint32 RESERVED_3_2:2;
    vuint32 SIV:12;
    vuint32 RSN:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_tag;

typedef union GMAC_DMA_CH1_CURRENT_APP_TXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTDESAPTR:32;
  } B;
} GMAC_DMA_CH1_CURRENT_APP_TXDESC_tag;

typedef union GMAC_DMA_CH1_CURRENT_APP_RXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRDESAPTR:32;
  } B;
} GMAC_DMA_CH1_CURRENT_APP_RXDESC_tag;

typedef union GMAC_DMA_CH1_CURRENT_APP_TXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTBUFAPTR:32;
  } B;
} GMAC_DMA_CH1_CURRENT_APP_TXBUFFER_tag;

typedef union GMAC_DMA_CH1_CURRENT_APP_RXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRBUFAPTR:32;
  } B;
} GMAC_DMA_CH1_CURRENT_APP_RXBUFFER_tag;

typedef union GMAC_DMA_CH1_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TI:1;
    vuint32 TPS:1;
    vuint32 TBU:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RI:1;
    vuint32 RBU:1;
    vuint32 RPS:1;
    vuint32 RWT:1;
    vuint32 ETI:1;
    vuint32 ERI:1;
    vuint32 FBE:1;
    vuint32 CDE:1;
    vuint32 AIS:1;
    vuint32 NIS:1;
    vuint32 TEB:3;
    vuint32 REB:3;
    vuint32 RESERVED_31_22:10;
  } B;
} GMAC_DMA_CH1_STATUS_tag;

typedef union GMAC_DMA_CH1_MISS_FRAME_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 MFC:11;
    vuint32 RESERVED_14_11:4;
    vuint32 MFCO:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH1_MISS_FRAME_CNT_tag;

typedef union GMAC_DMA_CH1_RXP_ACCEPT_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAC:31;
    vuint32 RXPACOF:1;
  } B;
} GMAC_DMA_CH1_RXP_ACCEPT_CNT_tag;

typedef union GMAC_DMA_CH1_RX_ERI_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 ECNT:12;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_DMA_CH1_RX_ERI_CNT_tag;

typedef union GMAC_DMA_CH2_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_MSS:14;
    vuint32 RESERVED_15_14:2;
    vuint32 PBLX8:1;
    vuint32 RESERVED_17:1;
    vuint32 DSL:3;
    vuint32 RESERVED_23_21:3;
    vuint32 SPH:1;
    vuint32 RESERVED_31_25:7;
  } B;
} GMAC_DMA_CH2_CONTROL_tag;

typedef union GMAC_DMA_CH2_TX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 ST:1;
    vuint32 TCW:3;
    vuint32 OSF:1;
    vuint32 RESERVED_11_5:7;
    vuint32 RESERVED_TSE:1;
    vuint32 RESERVED_TSE_MODE:2;
    vuint32 RESERVED_IPBL:1;
    vuint32 TXPBL:6;
    vuint32 ETIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_TQOS:4;
    vuint32 EDSE:1;
    vuint32 TFSEL:2;
    vuint32 RESERVED_31:1;
  } B;
} GMAC_DMA_CH2_TX_CONTROL_tag;

typedef union GMAC_DMA_CH2_RX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SR:1;
    vuint32 RBSZ_X_0:3;
    vuint32 RBSZ_13_Y:11;
    vuint32 RESERVED_15:1;
    vuint32 RXPBL:6;
    vuint32 ERIC:1;
    vuint32 RESERVED_23:1;
    vuint32 RESERVED_RQOS:4;
    vuint32 RESERVED_30_28:3;
    vuint32 RPF:1;
  } B;
} GMAC_DMA_CH2_RX_CONTROL_tag;

typedef union GMAC_DMA_CH2_TXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDESLA:29;
  } B;
} GMAC_DMA_CH2_TXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH2_RXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDESLA:29;
  } B;
} GMAC_DMA_CH2_RXDESC_LIST_ADDRESS_tag;

typedef union GMAC_DMA_CH2_TXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 TDTP:29;
  } B;
} GMAC_DMA_CH2_TXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH2_RXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 RESERVED_LSB:3;
    vuint32 RDTP:29;
  } B;
} GMAC_DMA_CH2_RXDESC_TAIL_POINTER_tag;

typedef union GMAC_DMA_CH2_TXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 TDRL:10;
    vuint32 RESERVED_31_10:22;
  } B;
} GMAC_DMA_CH2_TXDESC_RING_LENGTH_tag;

typedef union GMAC_DMA_CH2_RX_CONTROL2_union_tag {
  vuint32 R;
  struct {
    vuint32 RDRL:10;
    vuint32 RESERVED_X_10:7;
    vuint32 ARBS:7;
    vuint32 RESERVED_31_24:8;
  } B;
} GMAC_DMA_CH2_RX_CONTROL2_tag;

typedef union GMAC_DMA_CH2_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TIE:1;
    vuint32 TXSE:1;
    vuint32 TBUE:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RIE:1;
    vuint32 RBUE:1;
    vuint32 RSE:1;
    vuint32 RWTE:1;
    vuint32 ETIE:1;
    vuint32 ERIE:1;
    vuint32 FBEE:1;
    vuint32 CDEE:1;
    vuint32 AIE:1;
    vuint32 NIE:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH2_INTERRUPT_ENABLE_tag;

typedef union GMAC_DMA_CH2_RX_INTERRUPT_WATCHDOG_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 RWT:8;
    vuint32 RESERVED_15_8:8;
    vuint32 RWTU:2;
    vuint32 RESERVED_31_18:14;
  } B;
} GMAC_DMA_CH2_RX_INTERRUPT_WATCHDOG_TIMER_tag;

typedef union GMAC_DMA_CH2_SLOT_FUNCTION_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ESC:1;
    vuint32 ASC:1;
    vuint32 RESERVED_3_2:2;
    vuint32 SIV:12;
    vuint32 RSN:4;
    vuint32 RESERVED_31_20:12;
  } B;
} GMAC_DMA_CH2_SLOT_FUNCTION_CONTROL_STATUS_tag;

typedef union GMAC_DMA_CH2_CURRENT_APP_TXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTDESAPTR:32;
  } B;
} GMAC_DMA_CH2_CURRENT_APP_TXDESC_tag;

typedef union GMAC_DMA_CH2_CURRENT_APP_RXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRDESAPTR:32;
  } B;
} GMAC_DMA_CH2_CURRENT_APP_RXDESC_tag;

typedef union GMAC_DMA_CH2_CURRENT_APP_TXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTBUFAPTR:32;
  } B;
} GMAC_DMA_CH2_CURRENT_APP_TXBUFFER_tag;

typedef union GMAC_DMA_CH2_CURRENT_APP_RXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRBUFAPTR:32;
  } B;
} GMAC_DMA_CH2_CURRENT_APP_RXBUFFER_tag;

typedef union GMAC_DMA_CH2_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TI:1;
    vuint32 TPS:1;
    vuint32 TBU:1;
    vuint32 RESERVED_5_3:3;
    vuint32 RI:1;
    vuint32 RBU:1;
    vuint32 RPS:1;
    vuint32 RWT:1;
    vuint32 ETI:1;
    vuint32 ERI:1;
    vuint32 FBE:1;
    vuint32 CDE:1;
    vuint32 AIS:1;
    vuint32 NIS:1;
    vuint32 TEB:3;
    vuint32 REB:3;
    vuint32 RESERVED_31_22:10;
  } B;
} GMAC_DMA_CH2_STATUS_tag;

typedef union GMAC_DMA_CH2_MISS_FRAME_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 MFC:11;
    vuint32 RESERVED_14_11:4;
    vuint32 MFCO:1;
    vuint32 RESERVED_31_16:16;
  } B;
} GMAC_DMA_CH2_MISS_FRAME_CNT_tag;

typedef union GMAC_DMA_CH2_RXP_ACCEPT_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAC:31;
    vuint32 RXPACOF:1;
  } B;
} GMAC_DMA_CH2_RXP_ACCEPT_CNT_tag;

typedef union GMAC_DMA_CH2_RX_ERI_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 ECNT:12;
    vuint32 RESERVED_31_12:20;
  } B;
} GMAC_DMA_CH2_RX_ERI_CNT_tag;

struct GMAC_tag {
  GMAC_MAC_CONFIGURATION_tag MAC_CONFIGURATION;
  GMAC_MAC_EXT_CONFIGURATION_tag MAC_EXT_CONFIGURATION;
  GMAC_MAC_PACKET_FILTER_tag MAC_PACKET_FILTER;
  GMAC_MAC_WATCHDOG_TIMEOUT_tag MAC_WATCHDOG_TIMEOUT;
  GMAC_MAC_HASH_TABLE_REG0_tag MAC_HASH_TABLE_REG0;
  GMAC_MAC_HASH_TABLE_REG1_tag MAC_HASH_TABLE_REG1;
  GMAC_MAC_HASH_TABLE_REG2_tag MAC_HASH_TABLE_REG2;
  GMAC_MAC_HASH_TABLE_REG3_tag MAC_HASH_TABLE_REG3;
  GMAC_MAC_HASH_TABLE_REG4_tag MAC_HASH_TABLE_REG4;
  GMAC_MAC_HASH_TABLE_REG5_tag MAC_HASH_TABLE_REG5;
  GMAC_MAC_HASH_TABLE_REG6_tag MAC_HASH_TABLE_REG6;
  GMAC_MAC_HASH_TABLE_REG7_tag MAC_HASH_TABLE_REG7;
  uint8 GMAC_reserved0[32];
  GMAC_MAC_VLAN_TAG_CTRL_tag MAC_VLAN_TAG_CTRL;
  GMAC_MAC_VLAN_TAG_DATA_tag MAC_VLAN_TAG_DATA;
  GMAC_MAC_VLAN_HASH_TABLE_tag MAC_VLAN_HASH_TABLE;
  uint8 GMAC_reserved1[4];
  GMAC_MAC_VLAN_INCL_tag MAC_VLAN_INCL;
  GMAC_MAC_INNER_VLAN_INCL_tag MAC_INNER_VLAN_INCL;
  uint8 GMAC_reserved2[8];
  GMAC_MAC_Q0_TX_FLOW_CTRL_tag MAC_Q0_TX_FLOW_CTRL;
  GMAC_MAC_Q1_TX_FLOW_CTRL_tag MAC_Q1_TX_FLOW_CTRL;
  GMAC_MAC_Q2_TX_FLOW_CTRL_tag MAC_Q2_TX_FLOW_CTRL;
  uint8 GMAC_reserved3[20];
  GMAC_MAC_RX_FLOW_CTRL_tag MAC_RX_FLOW_CTRL;
  GMAC_MAC_RXQ_CTRL4_tag MAC_RXQ_CTRL4;
  GMAC_MAC_TXQ_PRTY_MAP0_tag MAC_TXQ_PRTY_MAP0;
  uint8 GMAC_reserved4[4];
  GMAC_MAC_RXQ_CTRL0_tag MAC_RXQ_CTRL0;
  GMAC_MAC_RXQ_CTRL1_tag MAC_RXQ_CTRL1;
  GMAC_MAC_RXQ_CTRL2_tag MAC_RXQ_CTRL2;
  uint8 GMAC_reserved5[4];
  GMAC_MAC_INTERRUPT_STATUS_tag MAC_INTERRUPT_STATUS;
  GMAC_MAC_INTERRUPT_ENABLE_tag MAC_INTERRUPT_ENABLE;
  GMAC_MAC_RX_TX_STATUS_tag MAC_RX_TX_STATUS;
  uint8 GMAC_reserved6[60];
  GMAC_MAC_PHYIF_CONTROL_STATUS_tag MAC_PHYIF_CONTROL_STATUS;
  uint8 GMAC_reserved7[20];
  GMAC_MAC_VERSION_tag MAC_VERSION;
  GMAC_MAC_DEBUG_tag MAC_DEBUG;
  uint8 GMAC_reserved8[4];
  GMAC_MAC_HW_FEATURE0_tag MAC_HW_FEATURE0;
  GMAC_MAC_HW_FEATURE1_tag MAC_HW_FEATURE1;
  GMAC_MAC_HW_FEATURE2_tag MAC_HW_FEATURE2;
  GMAC_MAC_HW_FEATURE3_tag MAC_HW_FEATURE3;
  uint8 GMAC_reserved9[20];
  GMAC_MAC_DPP_FSM_INTERRUPT_STATUS_tag MAC_DPP_FSM_INTERRUPT_STATUS;
  uint8 GMAC_reserved10[4];
  GMAC_MAC_FSM_CONTROL_tag MAC_FSM_CONTROL;
  GMAC_MAC_FSM_ACT_TIMER_tag MAC_FSM_ACT_TIMER;
  GMAC_SCS_REG1_tag SCS_REG1;
  uint8 GMAC_reserved11[172];
  GMAC_MAC_MDIO_ADDRESS_tag MAC_MDIO_ADDRESS;
  GMAC_MAC_MDIO_DATA_tag MAC_MDIO_DATA;
  uint8 GMAC_reserved12[8];
  GMAC_MAC_ARP_ADDRESS_tag MAC_ARP_ADDRESS;
  uint8 GMAC_reserved13[28];
  GMAC_MAC_CSR_SW_CTRL_tag MAC_CSR_SW_CTRL;
  GMAC_MAC_FPE_CTRL_STS_tag MAC_FPE_CTRL_STS;
  GMAC_MAC_EXT_CFG1_tag MAC_EXT_CFG1;
  uint8 GMAC_reserved14[4];
  GMAC_MAC_PRESN_TIME_NS_tag MAC_PRESN_TIME_NS;
  GMAC_MAC_PRESN_TIME_UPDT_tag MAC_PRESN_TIME_UPDT;
  uint8 GMAC_reserved15[184];
  GMAC_MAC_ADDRESS0_HIGH_tag MAC_ADDRESS0_HIGH;
  GMAC_MAC_ADDRESS0_LOW_tag MAC_ADDRESS0_LOW;
  GMAC_MAC_ADDRESS1_HIGH_tag MAC_ADDRESS1_HIGH;
  GMAC_MAC_ADDRESS1_LOW_tag MAC_ADDRESS1_LOW;
  GMAC_MAC_ADDRESS2_HIGH_tag MAC_ADDRESS2_HIGH;
  GMAC_MAC_ADDRESS2_LOW_tag MAC_ADDRESS2_LOW;
  uint8 GMAC_reserved16[1000];
  GMAC_MMC_CONTROL_tag MMC_CONTROL;
  GMAC_MMC_RX_INTERRUPT_tag MMC_RX_INTERRUPT;
  GMAC_MMC_TX_INTERRUPT_tag MMC_TX_INTERRUPT;
  GMAC_MMC_RX_INTERRUPT_MASK_tag MMC_RX_INTERRUPT_MASK;
  GMAC_MMC_TX_INTERRUPT_MASK_tag MMC_TX_INTERRUPT_MASK;
  GMAC_TX_OCTET_COUNT_GOOD_BAD_tag TX_OCTET_COUNT_GOOD_BAD;
  GMAC_TX_PACKET_COUNT_GOOD_BAD_tag TX_PACKET_COUNT_GOOD_BAD;
  GMAC_TX_BROADCAST_PACKETS_GOOD_tag TX_BROADCAST_PACKETS_GOOD;
  GMAC_TX_MULTICAST_PACKETS_GOOD_tag TX_MULTICAST_PACKETS_GOOD;
  GMAC_TX_64OCTETS_PACKETS_GOOD_BAD_tag TX_64OCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_tag TX_65TO127OCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_tag TX_128TO255OCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_tag TX_256TO511OCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag TX_512TO1023OCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD;
  GMAC_TX_UNICAST_PACKETS_GOOD_BAD_tag TX_UNICAST_PACKETS_GOOD_BAD;
  GMAC_TX_MULTICAST_PACKETS_GOOD_BAD_tag TX_MULTICAST_PACKETS_GOOD_BAD;
  GMAC_TX_BROADCAST_PACKETS_GOOD_BAD_tag TX_BROADCAST_PACKETS_GOOD_BAD;
  GMAC_TX_UNDERFLOW_ERROR_PACKETS_tag TX_UNDERFLOW_ERROR_PACKETS;
  GMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_tag TX_SINGLE_COLLISION_GOOD_PACKETS;
  GMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_tag TX_MULTIPLE_COLLISION_GOOD_PACKETS;
  GMAC_TX_DEFERRED_PACKETS_tag TX_DEFERRED_PACKETS;
  GMAC_TX_LATE_COLLISION_PACKETS_tag TX_LATE_COLLISION_PACKETS;
  GMAC_TX_EXCESSIVE_COLLISION_PACKETS_tag TX_EXCESSIVE_COLLISION_PACKETS;
  GMAC_TX_CARRIER_ERROR_PACKETS_tag TX_CARRIER_ERROR_PACKETS;
  GMAC_TX_OCTET_COUNT_GOOD_tag TX_OCTET_COUNT_GOOD;
  GMAC_TX_PACKET_COUNT_GOOD_tag TX_PACKET_COUNT_GOOD;
  GMAC_TX_EXCESSIVE_DEFERRAL_ERROR_tag TX_EXCESSIVE_DEFERRAL_ERROR;
  GMAC_TX_PAUSE_PACKETS_tag TX_PAUSE_PACKETS;
  GMAC_TX_VLAN_PACKETS_GOOD_tag TX_VLAN_PACKETS_GOOD;
  GMAC_TX_OSIZE_PACKETS_GOOD_tag TX_OSIZE_PACKETS_GOOD;
  uint8 GMAC_reserved17[4];
  GMAC_RX_PACKETS_COUNT_GOOD_BAD_tag RX_PACKETS_COUNT_GOOD_BAD;
  GMAC_RX_OCTET_COUNT_GOOD_BAD_tag RX_OCTET_COUNT_GOOD_BAD;
  GMAC_RX_OCTET_COUNT_GOOD_tag RX_OCTET_COUNT_GOOD;
  GMAC_RX_BROADCAST_PACKETS_GOOD_tag RX_BROADCAST_PACKETS_GOOD;
  GMAC_RX_MULTICAST_PACKETS_GOOD_tag RX_MULTICAST_PACKETS_GOOD;
  GMAC_RX_CRC_ERROR_PACKETS_tag RX_CRC_ERROR_PACKETS;
  GMAC_RX_ALIGNMENT_ERROR_PACKETS_tag RX_ALIGNMENT_ERROR_PACKETS;
  GMAC_RX_RUNT_ERROR_PACKETS_tag RX_RUNT_ERROR_PACKETS;
  GMAC_RX_JABBER_ERROR_PACKETS_tag RX_JABBER_ERROR_PACKETS;
  GMAC_RX_UNDERSIZE_PACKETS_GOOD_tag RX_UNDERSIZE_PACKETS_GOOD;
  GMAC_RX_OVERSIZE_PACKETS_GOOD_tag RX_OVERSIZE_PACKETS_GOOD;
  GMAC_RX_64OCTETS_PACKETS_GOOD_BAD_tag RX_64OCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_tag RX_65TO127OCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_tag RX_128TO255OCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_tag RX_256TO511OCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag RX_512TO1023OCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD;
  GMAC_RX_UNICAST_PACKETS_GOOD_tag RX_UNICAST_PACKETS_GOOD;
  GMAC_RX_LENGTH_ERROR_PACKETS_tag RX_LENGTH_ERROR_PACKETS;
  GMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_tag RX_OUT_OF_RANGE_TYPE_PACKETS;
  GMAC_RX_PAUSE_PACKETS_tag RX_PAUSE_PACKETS;
  GMAC_RX_FIFO_OVERFLOW_PACKETS_tag RX_FIFO_OVERFLOW_PACKETS;
  GMAC_RX_VLAN_PACKETS_GOOD_BAD_tag RX_VLAN_PACKETS_GOOD_BAD;
  GMAC_RX_WATCHDOG_ERROR_PACKETS_tag RX_WATCHDOG_ERROR_PACKETS;
  GMAC_RX_RECEIVE_ERROR_PACKETS_tag RX_RECEIVE_ERROR_PACKETS;
  GMAC_RX_CONTROL_PACKETS_GOOD_tag RX_CONTROL_PACKETS_GOOD;
  uint8 GMAC_reserved18[184];
  GMAC_MMC_FPE_TX_INTERRUPT_tag MMC_FPE_TX_INTERRUPT;
  GMAC_MMC_FPE_TX_INTERRUPT_MASK_tag MMC_FPE_TX_INTERRUPT_MASK;
  GMAC_MMC_TX_FPE_FRAGMENT_CNTR_tag MMC_TX_FPE_FRAGMENT_CNTR;
  GMAC_MMC_TX_HOLD_REQ_CNTR_tag MMC_TX_HOLD_REQ_CNTR;
  uint8 GMAC_reserved19[16];
  GMAC_MMC_FPE_RX_INTERRUPT_tag MMC_FPE_RX_INTERRUPT;
  GMAC_MMC_FPE_RX_INTERRUPT_MASK_tag MMC_FPE_RX_INTERRUPT_MASK;
  GMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_tag MMC_RX_PACKET_ASSEMBLY_ERR_CNTR;
  GMAC_MMC_RX_PACKET_SMD_ERR_CNTR_tag MMC_RX_PACKET_SMD_ERR_CNTR;
  GMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_tag MMC_RX_PACKET_ASSEMBLY_OK_CNTR;
  GMAC_MMC_RX_FPE_FRAGMENT_CNTR_tag MMC_RX_FPE_FRAGMENT_CNTR;
  uint8 GMAC_reserved20[40];
  GMAC_MAC_L3_L4_CONTROL0_tag MAC_L3_L4_CONTROL0;
  GMAC_MAC_LAYER4_ADDRESS0_tag MAC_LAYER4_ADDRESS0;
  uint8 GMAC_reserved21[8];
  GMAC_MAC_LAYER3_ADDR0_REG0_tag MAC_LAYER3_ADDR0_REG0;
  GMAC_MAC_LAYER3_ADDR1_REG0_tag MAC_LAYER3_ADDR1_REG0;
  GMAC_MAC_LAYER3_ADDR2_REG0_tag MAC_LAYER3_ADDR2_REG0;
  GMAC_MAC_LAYER3_ADDR3_REG0_tag MAC_LAYER3_ADDR3_REG0;
  uint8 GMAC_reserved22[16];
  GMAC_MAC_L3_L4_CONTROL1_tag MAC_L3_L4_CONTROL1;
  GMAC_MAC_LAYER4_ADDRESS1_tag MAC_LAYER4_ADDRESS1;
  uint8 GMAC_reserved23[8];
  GMAC_MAC_LAYER3_ADDR0_REG1_tag MAC_LAYER3_ADDR0_REG1;
  GMAC_MAC_LAYER3_ADDR1_REG1_tag MAC_LAYER3_ADDR1_REG1;
  GMAC_MAC_LAYER3_ADDR2_REG1_tag MAC_LAYER3_ADDR2_REG1;
  GMAC_MAC_LAYER3_ADDR3_REG1_tag MAC_LAYER3_ADDR3_REG1;
  uint8 GMAC_reserved24[16];
  GMAC_MAC_L3_L4_CONTROL2_tag MAC_L3_L4_CONTROL2;
  GMAC_MAC_LAYER4_ADDRESS2_tag MAC_LAYER4_ADDRESS2;
  uint8 GMAC_reserved25[8];
  GMAC_MAC_LAYER3_ADDR0_REG2_tag MAC_LAYER3_ADDR0_REG2;
  GMAC_MAC_LAYER3_ADDR1_REG2_tag MAC_LAYER3_ADDR1_REG2;
  GMAC_MAC_LAYER3_ADDR2_REG2_tag MAC_LAYER3_ADDR2_REG2;
  GMAC_MAC_LAYER3_ADDR3_REG2_tag MAC_LAYER3_ADDR3_REG2;
  uint8 GMAC_reserved26[16];
  GMAC_MAC_L3_L4_CONTROL3_tag MAC_L3_L4_CONTROL3;
  GMAC_MAC_LAYER4_ADDRESS3_tag MAC_LAYER4_ADDRESS3;
  uint8 GMAC_reserved27[8];
  GMAC_MAC_LAYER3_ADDR0_REG3_tag MAC_LAYER3_ADDR0_REG3;
  GMAC_MAC_LAYER3_ADDR1_REG3_tag MAC_LAYER3_ADDR1_REG3;
  GMAC_MAC_LAYER3_ADDR2_REG3_tag MAC_LAYER3_ADDR2_REG3;
  GMAC_MAC_LAYER3_ADDR3_REG3_tag MAC_LAYER3_ADDR3_REG3;
  uint8 GMAC_reserved28[16];
  GMAC_MAC_L3_L4_CONTROL4_tag MAC_L3_L4_CONTROL4;
  GMAC_MAC_LAYER4_ADDRESS4_tag MAC_LAYER4_ADDRESS4;
  uint8 GMAC_reserved29[8];
  GMAC_MAC_LAYER3_ADDR0_REG4_tag MAC_LAYER3_ADDR0_REG4;
  GMAC_MAC_LAYER3_ADDR1_REG4_tag MAC_LAYER3_ADDR1_REG4;
  GMAC_MAC_LAYER3_ADDR2_REG4_tag MAC_LAYER3_ADDR2_REG4;
  GMAC_MAC_LAYER3_ADDR3_REG4_tag MAC_LAYER3_ADDR3_REG4;
  uint8 GMAC_reserved30[16];
  GMAC_MAC_L3_L4_CONTROL5_tag MAC_L3_L4_CONTROL5;
  GMAC_MAC_LAYER4_ADDRESS5_tag MAC_LAYER4_ADDRESS5;
  uint8 GMAC_reserved31[8];
  GMAC_MAC_LAYER3_ADDR0_REG5_tag MAC_LAYER3_ADDR0_REG5;
  GMAC_MAC_LAYER3_ADDR1_REG5_tag MAC_LAYER3_ADDR1_REG5;
  GMAC_MAC_LAYER3_ADDR2_REG5_tag MAC_LAYER3_ADDR2_REG5;
  GMAC_MAC_LAYER3_ADDR3_REG5_tag MAC_LAYER3_ADDR3_REG5;
  uint8 GMAC_reserved32[16];
  GMAC_MAC_L3_L4_CONTROL6_tag MAC_L3_L4_CONTROL6;
  GMAC_MAC_LAYER4_ADDRESS6_tag MAC_LAYER4_ADDRESS6;
  uint8 GMAC_reserved33[8];
  GMAC_MAC_LAYER3_ADDR0_REG6_tag MAC_LAYER3_ADDR0_REG6;
  GMAC_MAC_LAYER3_ADDR1_REG6_tag MAC_LAYER3_ADDR1_REG6;
  GMAC_MAC_LAYER3_ADDR2_REG6_tag MAC_LAYER3_ADDR2_REG6;
  GMAC_MAC_LAYER3_ADDR3_REG6_tag MAC_LAYER3_ADDR3_REG6;
  uint8 GMAC_reserved34[16];
  GMAC_MAC_L3_L4_CONTROL7_tag MAC_L3_L4_CONTROL7;
  GMAC_MAC_LAYER4_ADDRESS7_tag MAC_LAYER4_ADDRESS7;
  uint8 GMAC_reserved35[8];
  GMAC_MAC_LAYER3_ADDR0_REG7_tag MAC_LAYER3_ADDR0_REG7;
  GMAC_MAC_LAYER3_ADDR1_REG7_tag MAC_LAYER3_ADDR1_REG7;
  GMAC_MAC_LAYER3_ADDR2_REG7_tag MAC_LAYER3_ADDR2_REG7;
  GMAC_MAC_LAYER3_ADDR3_REG7_tag MAC_LAYER3_ADDR3_REG7;
  GMAC_MAC_INDIR_ACCESS_CTRL_tag MAC_INDIR_ACCESS_CTRL;
  GMAC_MAC_INDIR_ACCESS_DATA_tag MAC_INDIR_ACCESS_DATA;
  uint8 GMAC_reserved36[136];
  GMAC_MAC_TIMESTAMP_CONTROL_tag MAC_TIMESTAMP_CONTROL;
  GMAC_MAC_SUB_SECOND_INCREMENT_tag MAC_SUB_SECOND_INCREMENT;
  GMAC_MAC_SYSTEM_TIME_SECONDS_tag MAC_SYSTEM_TIME_SECONDS;
  GMAC_MAC_SYSTEM_TIME_NANOSECONDS_tag MAC_SYSTEM_TIME_NANOSECONDS;
  GMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_tag MAC_SYSTEM_TIME_SECONDS_UPDATE;
  GMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_tag MAC_SYSTEM_TIME_NANOSECONDS_UPDATE;
  GMAC_MAC_TIMESTAMP_ADDEND_tag MAC_TIMESTAMP_ADDEND;
  GMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_tag MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS;
  GMAC_MAC_TIMESTAMP_STATUS_tag MAC_TIMESTAMP_STATUS;
  uint8 GMAC_reserved37[12];
  GMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_tag MAC_TX_TIMESTAMP_STATUS_NANOSECONDS;
  GMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_tag MAC_TX_TIMESTAMP_STATUS_SECONDS;
  uint8 GMAC_reserved38[24];
  GMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_tag MAC_TIMESTAMP_INGRESS_ASYM_CORR;
  GMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_tag MAC_TIMESTAMP_EGRESS_ASYM_CORR;
  GMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_tag MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND;
  GMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_tag MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND;
  GMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_tag MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC;
  GMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_tag MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC;
  GMAC_MAC_TIMESTAMP_INGRESS_LATENCY_tag MAC_TIMESTAMP_INGRESS_LATENCY;
  GMAC_MAC_TIMESTAMP_EGRESS_LATENCY_tag MAC_TIMESTAMP_EGRESS_LATENCY;
  GMAC_MAC_PPS_CONTROL_tag MAC_PPS_CONTROL;
  uint8 GMAC_reserved39[12];
  GMAC_MAC_PPS0_TARGET_TIME_SECONDS_tag MAC_PPS0_TARGET_TIME_SECONDS;
  GMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_tag MAC_PPS0_TARGET_TIME_NANOSECONDS;
  GMAC_MAC_PPS0_INTERVAL_tag MAC_PPS0_INTERVAL;
  GMAC_MAC_PPS0_WIDTH_tag MAC_PPS0_WIDTH;
  GMAC_MAC_PPS1_TARGET_TIME_SECONDS_tag MAC_PPS1_TARGET_TIME_SECONDS;
  GMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_tag MAC_PPS1_TARGET_TIME_NANOSECONDS;
  GMAC_MAC_PPS1_INTERVAL_tag MAC_PPS1_INTERVAL;
  GMAC_MAC_PPS1_WIDTH_tag MAC_PPS1_WIDTH;
  GMAC_MAC_PPS2_TARGET_TIME_SECONDS_tag MAC_PPS2_TARGET_TIME_SECONDS;
  GMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_tag MAC_PPS2_TARGET_TIME_NANOSECONDS;
  GMAC_MAC_PPS2_INTERVAL_tag MAC_PPS2_INTERVAL;
  GMAC_MAC_PPS2_WIDTH_tag MAC_PPS2_WIDTH;
  GMAC_MAC_PPS3_TARGET_TIME_SECONDS_tag MAC_PPS3_TARGET_TIME_SECONDS;
  GMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_tag MAC_PPS3_TARGET_TIME_NANOSECONDS;
  GMAC_MAC_PPS3_INTERVAL_tag MAC_PPS3_INTERVAL;
  GMAC_MAC_PPS3_WIDTH_tag MAC_PPS3_WIDTH;
  uint8 GMAC_reserved40[64];
  GMAC_MTL_OPERATION_MODE_tag MTL_OPERATION_MODE;
  uint8 GMAC_reserved41[4];
  GMAC_MTL_DBG_CTL_tag MTL_DBG_CTL;
  GMAC_MTL_DBG_STS_tag MTL_DBG_STS;
  GMAC_MTL_FIFO_DEBUG_DATA_tag MTL_FIFO_DEBUG_DATA;
  uint8 GMAC_reserved42[12];
  GMAC_MTL_INTERRUPT_STATUS_tag MTL_INTERRUPT_STATUS;
  uint8 GMAC_reserved43[12];
  GMAC_MTL_RXQ_DMA_MAP0_tag MTL_RXQ_DMA_MAP0;
  uint8 GMAC_reserved44[12];
  GMAC_MTL_TBS_CTRL_tag MTL_TBS_CTRL;
  uint8 GMAC_reserved45[12];
  GMAC_MTL_EST_CONTROL_tag MTL_EST_CONTROL;
  GMAC_MTL_EST_EXT_CONTROL_tag MTL_EST_EXT_CONTROL;
  GMAC_MTL_EST_STATUS_tag MTL_EST_STATUS;
  uint8 GMAC_reserved46[4];
  GMAC_MTL_EST_SCH_ERROR_tag MTL_EST_SCH_ERROR;
  GMAC_MTL_EST_FRM_SIZE_ERROR_tag MTL_EST_FRM_SIZE_ERROR;
  GMAC_MTL_EST_FRM_SIZE_CAPTURE_tag MTL_EST_FRM_SIZE_CAPTURE;
  uint8 GMAC_reserved47[4];
  GMAC_MTL_EST_INTR_ENABLE_tag MTL_EST_INTR_ENABLE;
  uint8 GMAC_reserved48[12];
  GMAC_MTL_EST_GCL_CONTROL_tag MTL_EST_GCL_CONTROL;
  GMAC_MTL_EST_GCL_DATA_tag MTL_EST_GCL_DATA;
  uint8 GMAC_reserved49[8];
  GMAC_MTL_FPE_CTRL_STS_tag MTL_FPE_CTRL_STS;
  GMAC_MTL_FPE_ADVANCE_tag MTL_FPE_ADVANCE;
  uint8 GMAC_reserved50[8];
  GMAC_MTL_RXP_CONTROL_STATUS_tag MTL_RXP_CONTROL_STATUS;
  GMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_tag MTL_RXP_INTERRUPT_CONTROL_STATUS;
  GMAC_MTL_RXP_DROP_CNT_tag MTL_RXP_DROP_CNT;
  GMAC_MTL_RXP_ERROR_CNT_tag MTL_RXP_ERROR_CNT;
  GMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_tag MTL_RXP_INDIRECT_ACC_CONTROL_STATUS;
  GMAC_MTL_RXP_INDIRECT_ACC_DATA_tag MTL_RXP_INDIRECT_ACC_DATA;
  GMAC_MTL_RXP_BYPASS_CNT_tag MTL_RXP_BYPASS_CNT;
  uint8 GMAC_reserved51[4];
  GMAC_MTL_ECC_CONTROL_tag MTL_ECC_CONTROL;
  GMAC_MTL_SAFETY_INTERRUPT_STATUS_tag MTL_SAFETY_INTERRUPT_STATUS;
  GMAC_MTL_ECC_INTERRUPT_ENABLE_tag MTL_ECC_INTERRUPT_ENABLE;
  GMAC_MTL_ECC_INTERRUPT_STATUS_tag MTL_ECC_INTERRUPT_STATUS;
  GMAC_MTL_ECC_ERR_STS_RCTL_tag MTL_ECC_ERR_STS_RCTL;
  GMAC_MTL_ECC_ERR_ADDR_STATUS_tag MTL_ECC_ERR_ADDR_STATUS;
  GMAC_MTL_ECC_ERR_CNTR_STATUS_tag MTL_ECC_ERR_CNTR_STATUS;
  uint8 GMAC_reserved52[4];
  GMAC_MTL_DPP_CONTROL_tag MTL_DPP_CONTROL;
  GMAC_MTL_DPP_ECC_EIC_tag MTL_DPP_ECC_EIC;
  uint8 GMAC_reserved53[24];
  GMAC_MTL_TXQ0_OPERATION_MODE_tag MTL_TXQ0_OPERATION_MODE;
  GMAC_MTL_TXQ0_UNDERFLOW_tag MTL_TXQ0_UNDERFLOW;
  GMAC_MTL_TXQ0_DEBUG_tag MTL_TXQ0_DEBUG;
  uint8 GMAC_reserved54[8];
  GMAC_MTL_TXQ0_ETS_STATUS_tag MTL_TXQ0_ETS_STATUS;
  GMAC_MTL_TXQ0_QUANTUM_WEIGHT_tag MTL_TXQ0_QUANTUM_WEIGHT;
  uint8 GMAC_reserved55[16];
  GMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_tag MTL_Q0_INTERRUPT_CONTROL_STATUS;
  GMAC_MTL_RXQ0_OPERATION_MODE_tag MTL_RXQ0_OPERATION_MODE;
  GMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_tag MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT;
  GMAC_MTL_RXQ0_DEBUG_tag MTL_RXQ0_DEBUG;
  GMAC_MTL_RXQ0_CONTROL_tag MTL_RXQ0_CONTROL;
  GMAC_MTL_TXQ1_OPERATION_MODE_tag MTL_TXQ1_OPERATION_MODE;
  GMAC_MTL_TXQ1_UNDERFLOW_tag MTL_TXQ1_UNDERFLOW;
  GMAC_MTL_TXQ1_DEBUG_tag MTL_TXQ1_DEBUG;
  uint8 GMAC_reserved56[4];
  GMAC_MTL_TXQ1_ETS_CONTROL_tag MTL_TXQ1_ETS_CONTROL;
  GMAC_MTL_TXQ1_ETS_STATUS_tag MTL_TXQ1_ETS_STATUS;
  GMAC_MTL_TXQ1_QUANTUM_WEIGHT_tag MTL_TXQ1_QUANTUM_WEIGHT;
  GMAC_MTL_TXQ1_SENDSLOPECREDIT_tag MTL_TXQ1_SENDSLOPECREDIT;
  GMAC_MTL_TXQ1_HICREDIT_tag MTL_TXQ1_HICREDIT;
  GMAC_MTL_TXQ1_LOCREDIT_tag MTL_TXQ1_LOCREDIT;
  uint8 GMAC_reserved57[4];
  GMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_tag MTL_Q1_INTERRUPT_CONTROL_STATUS;
  GMAC_MTL_RXQ1_OPERATION_MODE_tag MTL_RXQ1_OPERATION_MODE;
  GMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_tag MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT;
  GMAC_MTL_RXQ1_DEBUG_tag MTL_RXQ1_DEBUG;
  GMAC_MTL_RXQ1_CONTROL_tag MTL_RXQ1_CONTROL;
  GMAC_MTL_TXQ2_OPERATION_MODE_tag MTL_TXQ2_OPERATION_MODE;
  GMAC_MTL_TXQ2_UNDERFLOW_tag MTL_TXQ2_UNDERFLOW;
  GMAC_MTL_TXQ2_DEBUG_tag MTL_TXQ2_DEBUG;
  uint8 GMAC_reserved58[4];
  GMAC_MTL_TXQ2_ETS_CONTROL_tag MTL_TXQ2_ETS_CONTROL;
  GMAC_MTL_TXQ2_ETS_STATUS_tag MTL_TXQ2_ETS_STATUS;
  GMAC_MTL_TXQ2_QUANTUM_WEIGHT_tag MTL_TXQ2_QUANTUM_WEIGHT;
  GMAC_MTL_TXQ2_SENDSLOPECREDIT_tag MTL_TXQ2_SENDSLOPECREDIT;
  GMAC_MTL_TXQ2_HICREDIT_tag MTL_TXQ2_HICREDIT;
  GMAC_MTL_TXQ2_LOCREDIT_tag MTL_TXQ2_LOCREDIT;
  uint8 GMAC_reserved59[4];
  GMAC_MTL_Q2_INTERRUPT_CONTROL_STATUS_tag MTL_Q2_INTERRUPT_CONTROL_STATUS;
  GMAC_MTL_RXQ2_OPERATION_MODE_tag MTL_RXQ2_OPERATION_MODE;
  GMAC_MTL_RXQ2_MISSED_PACKET_OVERFLOW_CNT_tag MTL_RXQ2_MISSED_PACKET_OVERFLOW_CNT;
  GMAC_MTL_RXQ2_DEBUG_tag MTL_RXQ2_DEBUG;
  GMAC_MTL_RXQ2_CONTROL_tag MTL_RXQ2_CONTROL;
  uint8 GMAC_reserved60[576];
  GMAC_DMA_MODE_tag DMA_MODE;
  GMAC_DMA_SYSBUS_MODE_tag DMA_SYSBUS_MODE;
  GMAC_DMA_INTERRUPT_STATUS_tag DMA_INTERRUPT_STATUS;
  GMAC_DMA_DEBUG_STATUS0_tag DMA_DEBUG_STATUS0;
  uint8 GMAC_reserved61[64];
  GMAC_DMA_TBS_CTRL0_tag DMA_TBS_CTRL0;
  GMAC_DMA_TBS_CTRL1_tag DMA_TBS_CTRL1;
  GMAC_DMA_TBS_CTRL2_tag DMA_TBS_CTRL2;
  GMAC_DMA_TBS_CTRL3_tag DMA_TBS_CTRL3;
  uint8 GMAC_reserved62[32];
  GMAC_DMA_SAFETY_INTERRUPT_STATUS_tag DMA_SAFETY_INTERRUPT_STATUS;
  uint8 GMAC_reserved63[124];
  GMAC_DMA_CH0_CONTROL_tag DMA_CH0_CONTROL;
  GMAC_DMA_CH0_TX_CONTROL_tag DMA_CH0_TX_CONTROL;
  GMAC_DMA_CH0_RX_CONTROL_tag DMA_CH0_RX_CONTROL;
  uint8 GMAC_reserved64[8];
  GMAC_DMA_CH0_TXDESC_LIST_ADDRESS_tag DMA_CH0_TXDESC_LIST_ADDRESS;
  uint8 GMAC_reserved65[4];
  GMAC_DMA_CH0_RXDESC_LIST_ADDRESS_tag DMA_CH0_RXDESC_LIST_ADDRESS;
  GMAC_DMA_CH0_TXDESC_TAIL_POINTER_tag DMA_CH0_TXDESC_TAIL_POINTER;
  uint8 GMAC_reserved66[4];
  GMAC_DMA_CH0_RXDESC_TAIL_POINTER_tag DMA_CH0_RXDESC_TAIL_POINTER;
  GMAC_DMA_CH0_TXDESC_RING_LENGTH_tag DMA_CH0_TXDESC_RING_LENGTH;
  GMAC_DMA_CH0_RX_CONTROL2_tag DMA_CH0_RX_CONTROL2;
  GMAC_DMA_CH0_INTERRUPT_ENABLE_tag DMA_CH0_INTERRUPT_ENABLE;
  GMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_tag DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER;
  GMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_tag DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS;
  uint8 GMAC_reserved67[4];
  GMAC_DMA_CH0_CURRENT_APP_TXDESC_tag DMA_CH0_CURRENT_APP_TXDESC;
  uint8 GMAC_reserved68[4];
  GMAC_DMA_CH0_CURRENT_APP_RXDESC_tag DMA_CH0_CURRENT_APP_RXDESC;
  uint8 GMAC_reserved69[4];
  GMAC_DMA_CH0_CURRENT_APP_TXBUFFER_tag DMA_CH0_CURRENT_APP_TXBUFFER;
  uint8 GMAC_reserved70[4];
  GMAC_DMA_CH0_CURRENT_APP_RXBUFFER_tag DMA_CH0_CURRENT_APP_RXBUFFER;
  GMAC_DMA_CH0_STATUS_tag DMA_CH0_STATUS;
  GMAC_DMA_CH0_MISS_FRAME_CNT_tag DMA_CH0_MISS_FRAME_CNT;
  GMAC_DMA_CH0_RXP_ACCEPT_CNT_tag DMA_CH0_RXP_ACCEPT_CNT;
  GMAC_DMA_CH0_RX_ERI_CNT_tag DMA_CH0_RX_ERI_CNT;
  uint8 GMAC_reserved71[16];
  GMAC_DMA_CH1_CONTROL_tag DMA_CH1_CONTROL;
  GMAC_DMA_CH1_TX_CONTROL_tag DMA_CH1_TX_CONTROL;
  GMAC_DMA_CH1_RX_CONTROL_tag DMA_CH1_RX_CONTROL;
  uint8 GMAC_reserved72[8];
  GMAC_DMA_CH1_TXDESC_LIST_ADDRESS_tag DMA_CH1_TXDESC_LIST_ADDRESS;
  uint8 GMAC_reserved73[4];
  GMAC_DMA_CH1_RXDESC_LIST_ADDRESS_tag DMA_CH1_RXDESC_LIST_ADDRESS;
  GMAC_DMA_CH1_TXDESC_TAIL_POINTER_tag DMA_CH1_TXDESC_TAIL_POINTER;
  uint8 GMAC_reserved74[4];
  GMAC_DMA_CH1_RXDESC_TAIL_POINTER_tag DMA_CH1_RXDESC_TAIL_POINTER;
  GMAC_DMA_CH1_TXDESC_RING_LENGTH_tag DMA_CH1_TXDESC_RING_LENGTH;
  GMAC_DMA_CH1_RX_CONTROL2_tag DMA_CH1_RX_CONTROL2;
  GMAC_DMA_CH1_INTERRUPT_ENABLE_tag DMA_CH1_INTERRUPT_ENABLE;
  GMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_tag DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER;
  GMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_tag DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS;
  uint8 GMAC_reserved75[4];
  GMAC_DMA_CH1_CURRENT_APP_TXDESC_tag DMA_CH1_CURRENT_APP_TXDESC;
  uint8 GMAC_reserved76[4];
  GMAC_DMA_CH1_CURRENT_APP_RXDESC_tag DMA_CH1_CURRENT_APP_RXDESC;
  uint8 GMAC_reserved77[4];
  GMAC_DMA_CH1_CURRENT_APP_TXBUFFER_tag DMA_CH1_CURRENT_APP_TXBUFFER;
  uint8 GMAC_reserved78[4];
  GMAC_DMA_CH1_CURRENT_APP_RXBUFFER_tag DMA_CH1_CURRENT_APP_RXBUFFER;
  GMAC_DMA_CH1_STATUS_tag DMA_CH1_STATUS;
  GMAC_DMA_CH1_MISS_FRAME_CNT_tag DMA_CH1_MISS_FRAME_CNT;
  GMAC_DMA_CH1_RXP_ACCEPT_CNT_tag DMA_CH1_RXP_ACCEPT_CNT;
  GMAC_DMA_CH1_RX_ERI_CNT_tag DMA_CH1_RX_ERI_CNT;
  uint8 GMAC_reserved79[16];
  GMAC_DMA_CH2_CONTROL_tag DMA_CH2_CONTROL;
  GMAC_DMA_CH2_TX_CONTROL_tag DMA_CH2_TX_CONTROL;
  GMAC_DMA_CH2_RX_CONTROL_tag DMA_CH2_RX_CONTROL;
  uint8 GMAC_reserved80[8];
  GMAC_DMA_CH2_TXDESC_LIST_ADDRESS_tag DMA_CH2_TXDESC_LIST_ADDRESS;
  uint8 GMAC_reserved81[4];
  GMAC_DMA_CH2_RXDESC_LIST_ADDRESS_tag DMA_CH2_RXDESC_LIST_ADDRESS;
  GMAC_DMA_CH2_TXDESC_TAIL_POINTER_tag DMA_CH2_TXDESC_TAIL_POINTER;
  uint8 GMAC_reserved82[4];
  GMAC_DMA_CH2_RXDESC_TAIL_POINTER_tag DMA_CH2_RXDESC_TAIL_POINTER;
  GMAC_DMA_CH2_TXDESC_RING_LENGTH_tag DMA_CH2_TXDESC_RING_LENGTH;
  GMAC_DMA_CH2_RX_CONTROL2_tag DMA_CH2_RX_CONTROL2;
  GMAC_DMA_CH2_INTERRUPT_ENABLE_tag DMA_CH2_INTERRUPT_ENABLE;
  GMAC_DMA_CH2_RX_INTERRUPT_WATCHDOG_TIMER_tag DMA_CH2_RX_INTERRUPT_WATCHDOG_TIMER;
  GMAC_DMA_CH2_SLOT_FUNCTION_CONTROL_STATUS_tag DMA_CH2_SLOT_FUNCTION_CONTROL_STATUS;
  uint8 GMAC_reserved83[4];
  GMAC_DMA_CH2_CURRENT_APP_TXDESC_tag DMA_CH2_CURRENT_APP_TXDESC;
  uint8 GMAC_reserved84[4];
  GMAC_DMA_CH2_CURRENT_APP_RXDESC_tag DMA_CH2_CURRENT_APP_RXDESC;
  uint8 GMAC_reserved85[4];
  GMAC_DMA_CH2_CURRENT_APP_TXBUFFER_tag DMA_CH2_CURRENT_APP_TXBUFFER;
  uint8 GMAC_reserved86[4];
  GMAC_DMA_CH2_CURRENT_APP_RXBUFFER_tag DMA_CH2_CURRENT_APP_RXBUFFER;
  GMAC_DMA_CH2_STATUS_tag DMA_CH2_STATUS;
  GMAC_DMA_CH2_MISS_FRAME_CNT_tag DMA_CH2_MISS_FRAME_CNT;
  GMAC_DMA_CH2_RXP_ACCEPT_CNT_tag DMA_CH2_RXP_ACCEPT_CNT;
  GMAC_DMA_CH2_RX_ERI_CNT_tag DMA_CH2_RX_ERI_CNT;
};

/* ============================================================================
   =============================== Module: EMAC ===============================
   ============================================================================
   * @usage: sBoot
*/
typedef union EMAC_MAC_CONFIGURATION_union_tag {
  vuint32 R;
  struct {
    vuint32 RE:1;                    /* Receiver Enable */
    vuint32 TE:1;
    vuint32 PRELEN:2;
    vuint32 DC:1;
    vuint32 BL:2;
    vuint32 _unused_7:1;
    vuint32 DR:1;
    vuint32 DCRS:1;
    vuint32 DO:1;
    vuint32 ECRSFD:1;
    vuint32 LM:1;
    vuint32 DM:1;
    vuint32 FES:1;
    vuint32 PS:1;
    vuint32 JE:1;
    vuint32 JD:1;
    vuint32 _unused_18:1;
    vuint32 WD:1;
    vuint32 ACS:1;
    vuint32 CST:1;
    vuint32 S2KP:1;
    vuint32 GPSLCE:1;
    vuint32 IPG:3;
    vuint32 IPC:1;
    vuint32 SARC:3;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_CONFIGURATION_tag;

typedef union EMAC_MAC_EXT_CONFIGURATION_union_tag {
  vuint32 R;
  struct {
    vuint32 GPSL:14;
    vuint32 _unused_14:2;
    vuint32 DCRCC:1;
    vuint32 SPEN:1;                  /* Slow Protocol Detection Enable */
    vuint32 USP:1;
    vuint32 PDC:1;
    vuint32 _unused_20:3;
    vuint32 _unused_23:1;
    vuint32 EIPGEN:1;
    vuint32 EIPG:5;
    vuint32 _unused_30:1;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_EXT_CONFIGURATION_tag;

typedef union EMAC_MAC_PACKET_FILTER_union_tag {
  vuint32 R;
  struct {
    vuint32 PR:1;
    vuint32 HUC:1;
    vuint32 HMC:1;
    vuint32 DAIF:1;
    vuint32 PM:1;
    vuint32 DBF:1;
    vuint32 PCF:2;
    vuint32 SAIF:1;
    vuint32 SAF:1;
    vuint32 HPF:1;
    vuint32 _unused_11:5;
    vuint32 VTFE:1;
    vuint32 _unused_17:3;
    vuint32 IPFE:1;
    vuint32 DNTU:1;
    vuint32 _unused_22:9;
    vuint32 RA:1;
  } B;
} EMAC_MAC_PACKET_FILTER_tag;

typedef union EMAC_MAC_WATCHDOG_TIMEOUT_union_tag {
  vuint32 R;
  struct {
    vuint32 WTO:4;
    vuint32 _unused_4:4;
    vuint32 PWE:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MAC_WATCHDOG_TIMEOUT_tag;

typedef union EMAC_MAC_HASH_TABLE_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 HT31T0:32;
  } B;
} EMAC_MAC_HASH_TABLE_REG0_tag;

typedef union EMAC_MAC_HASH_TABLE_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 HT63T32:32;
  } B;
} EMAC_MAC_HASH_TABLE_REG1_tag;

typedef union EMAC_MAC_VLAN_TAG_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 OB:1;
    vuint32 CT:1;
    vuint32 OFS:2;
    vuint32 _unused_4:12;
    vuint32 ETV:1;
    vuint32 VTIM:1;
    vuint32 ESVL:1;
    vuint32 ERSVLM:1;
    vuint32 DOVLTC:1;
    vuint32 EVLS:2;
    vuint32 _unused_23:1;
    vuint32 EVLRXS:1;
    vuint32 VTHM:1;
    vuint32 EDVLP:1;
    vuint32 ERIVLT:1;                /* Enable Inner VLAN Tag Comparison */
    vuint32 EIVLS:2;
    vuint32 _unused_30:1;
    vuint32 EIVLRXS:1;
  } B;
} EMAC_MAC_VLAN_TAG_CTRL_tag;

typedef union EMAC_MAC_VLAN_TAG_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 VID:16;
    vuint32 VEN:1;
    vuint32 ETV:1;
    vuint32 DOVLTC:1;
    vuint32 ERSVLM:1;
    vuint32 ERIVLT:1;
    vuint32 _unused_21:3;
    vuint32 DMACHEN:1;
    vuint32 DMACHN:1;
    vuint32 _unused_26:6;
  } B;
} EMAC_MAC_VLAN_TAG_DATA_tag;

typedef union EMAC_MAC_VLAN_HASH_TABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 VLHT:16;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_VLAN_HASH_TABLE_tag;

typedef union EMAC_MAC_VLAN_INCL_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 VLC:2;
    vuint32 VLP:1;
    vuint32 CSVL:1;
    vuint32 VLTI:1;
    vuint32 CBTI:1;
    vuint32 _unused_22:2;
    vuint32 ADDR:1;
    vuint32 _unused_25:5;
    vuint32 RDWR:1;
    vuint32 BUSY:1;
  } B;
} EMAC_MAC_VLAN_INCL_tag;

typedef union EMAC_MAC_INNER_VLAN_INCL_union_tag {
  vuint32 R;
  struct {
    vuint32 VLT:16;
    vuint32 VLC:2;
    vuint32 VLP:1;
    vuint32 CSVL:1;                  /* C-VLAN or S-VLAN */
    vuint32 VLTI:1;
    vuint32 _unused_21:11;
  } B;
} EMAC_MAC_INNER_VLAN_INCL_tag;

typedef union EMAC_MAC_Q0_TX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 FCB_BPA:1;
    vuint32 TFE:1;
    vuint32 _unused_2:2;
    vuint32 PLT:3;
    vuint32 DZPQ:1;
    vuint32 _unused_8:8;
    vuint32 PT:16;
  } B;
} EMAC_MAC_Q0_TX_FLOW_CTRL_tag;

typedef union EMAC_MAC_RX_FLOW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 RFE:1;
    vuint32 UP:1;
    vuint32 _unused_2:6;
    vuint32 _unused_8:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MAC_RX_FLOW_CTRL_tag;

typedef union EMAC_MAC_RXQ_CTRL4_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFQE:1;
    vuint32 UFFQ:1;
    vuint32 _unused_2:6;
    vuint32 MFFQE:1;
    vuint32 MFFQ:1;
    vuint32 _unused_10:6;
    vuint32 VFFQE:1;
    vuint32 VFFQ:1;
    vuint32 _unused_18:14;
  } B;
} EMAC_MAC_RXQ_CTRL4_tag;

typedef union EMAC_MAC_RXQ_CTRL0_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ0EN:2;
    vuint32 RXQ1EN:2;
    vuint32 _unused_4:2;
    vuint32 _unused_6:2;
    vuint32 _unused_8:2;
    vuint32 _unused_10:2;
    vuint32 _unused_12:2;
    vuint32 _unused_14:2;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_RXQ_CTRL0_tag;

typedef union EMAC_MAC_RXQ_CTRL1_union_tag {
  vuint32 R;
  struct {
    vuint32 AVCPQ:3;
    vuint32 _unused_3:1;
    vuint32 PTPQ:3;
    vuint32 _unused_7:1;
    vuint32 _unused_8:3;
    vuint32 _unused_11:1;
    vuint32 UPQ:3;
    vuint32 _unused_15:1;
    vuint32 MCBCQ:3;
    vuint32 _unused_19:1;
    vuint32 MCBCQEN:1;
    vuint32 TACPQE:1;
    vuint32 TPQC:2;
    vuint32 FPRQ:3;
    vuint32 _unused_27:5;
  } B;
} EMAC_MAC_RXQ_CTRL1_tag;

typedef union EMAC_MAC_RXQ_CTRL2_union_tag {
  vuint32 R;
  struct {
    vuint32 PSRQ0:8;
    vuint32 PSRQ1:8;
    vuint32 _unused_16:8;
    vuint32 _unused_24:8;
  } B;
} EMAC_MAC_RXQ_CTRL2_tag;

typedef union EMAC_MAC_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 PHYIS:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 _unused_6:2;
    vuint32 MMCIS:1;
    vuint32 MMCRXIS:1;
    vuint32 MMCTXIS:1;
    vuint32 _unused_11:1;
    vuint32 TSIS:1;
    vuint32 TXSTSIS:1;
    vuint32 RXSTSIS:1;
    vuint32 _unused_15:1;
    vuint32 _unused_16:1;
    vuint32 FPEIS:1;
    vuint32 MDIOIS:1;
    vuint32 MFTIS:1;
    vuint32 MFRIS:1;
    vuint32 _unused_21:11;
  } B;
} EMAC_MAC_INTERRUPT_STATUS_tag;

typedef union EMAC_MAC_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 PHYIE:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 _unused_6:6;
    vuint32 TSIE:1;
    vuint32 TXSTSIE:1;
    vuint32 RXSTSIE:1;
    vuint32 _unused_15:1;
    vuint32 _unused_16:1;
    vuint32 FPEIE:1;
    vuint32 MDIOIE:1;
    vuint32 _unused_19:13;
  } B;
} EMAC_MAC_INTERRUPT_ENABLE_tag;

typedef union EMAC_MAC_RX_TX_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TJT:1;
    vuint32 NCARR:1;
    vuint32 LCARR:1;
    vuint32 EXDEF:1;
    vuint32 LCOL:1;
    vuint32 EXCOL:1;
    vuint32 _unused_6:2;
    vuint32 RWT:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MAC_RX_TX_STATUS_tag;

typedef union EMAC_MAC_VERSION_union_tag {
  vuint32 R;
  struct {
    vuint32 IPVER:8;
    vuint32 CFGVER:8;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_VERSION_tag;

typedef union EMAC_MAC_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RPESTS:1;
    vuint32 RFCFCSTS:2;
    vuint32 _unused_3:13;
    vuint32 TPESTS:1;
    vuint32 TFCSTS:2;
    vuint32 _unused_19:13;
  } B;
} EMAC_MAC_DEBUG_tag;

typedef union EMAC_MAC_HW_FEATURE0_union_tag {
  vuint32 R;
  struct {
    vuint32 MIISEL:1;
    vuint32 GMIISEL:1;
    vuint32 HDSEL:1;
    vuint32 PCSSEL:1;
    vuint32 VLHASH:1;
    vuint32 SMASEL:1;
    vuint32 RWKSEL:1;
    vuint32 MGKSEL:1;
    vuint32 MMCSEL:1;
    vuint32 ARPOFFSEL:1;
    vuint32 _unused_10:2;
    vuint32 TSSEL:1;
    vuint32 EEESEL:1;
    vuint32 TXCOESEL:1;
    vuint32 _unused_15:1;
    vuint32 RXCOESEL:1;
    vuint32 _unused_17:1;
    vuint32 ADDMACADRSEL:5;
    vuint32 MACADR32SEL:1;
    vuint32 MACADR64SEL:1;
    vuint32 TSSTSSEL:2;
    vuint32 SAVLANINS:1;
    vuint32 ACTPHYSEL:3;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_HW_FEATURE0_tag;

typedef union EMAC_MAC_HW_FEATURE1_union_tag {
  vuint32 R;
  struct {
    vuint32 RXFIFOSIZE:5;
    vuint32 SPRAM:1;
    vuint32 TXFIFOSIZE:5;
    vuint32 OSTEN:1;
    vuint32 PTOEN:1;
    vuint32 ADVTHWORD:1;
    vuint32 ADDR64:2;
    vuint32 DCBEN:1;
    vuint32 SPHEN:1;
    vuint32 TSOEN:1;
    vuint32 DBGMEMA:1;
    vuint32 AVSEL:1;
    vuint32 RAVSEL:1;
    vuint32 _unused_22:1;
    vuint32 POUOST:1;
    vuint32 HASHTBLSZ:2;
    vuint32 _unused_26:1;
    vuint32 L3L4FNUM:4;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_HW_FEATURE1_tag;

typedef union EMAC_MAC_HW_FEATURE2_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQCNT:4;
    vuint32 _unused_4:2;
    vuint32 TXQCNT:4;
    vuint32 _unused_10:2;
    vuint32 RXCHCNT:4;
    vuint32 _unused_16:2;
    vuint32 TXCHCNT:4;
    vuint32 _unused_22:2;
    vuint32 PPSOUTNUM:3;
    vuint32 _unused_27:1;
    vuint32 AUXSNAPNUM:3;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_HW_FEATURE2_tag;

typedef union EMAC_MAC_HW_FEATURE3_union_tag {
  vuint32 R;
  struct {
    vuint32 NRVF:3;
    vuint32 _unused_3:1;
    vuint32 CBTISEL:1;
    vuint32 DVLAN:1;
    vuint32 _unused_6:3;
    vuint32 PDUPSEL:1;
    vuint32 FRPSEL:1;
    vuint32 FRPBS:2;
    vuint32 FRPES:2;
    vuint32 _unused_15:1;
    vuint32 ESTSEL:1;
    vuint32 ESTDEP:3;
    vuint32 ESTWID:2;
    vuint32 _unused_22:4;
    vuint32 FPESEL:1;
    vuint32 TBSSEL:1;
    vuint32 ASP:2;
    vuint32 _unused_30:2;
  } B;
} EMAC_MAC_HW_FEATURE3_tag;

typedef union EMAC_MAC_DPP_FSM_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 _unused_1:1;
    vuint32 RDPES:1;
    vuint32 MPES:1;
    vuint32 MTSPES:1;
    vuint32 ARPES:1;                 /* Application Receive interface data path Parity Error Status */
    vuint32 _unused_6:1;
    vuint32 _unused_7:1;
    vuint32 TTES:1;
    vuint32 RTES:1;
    vuint32 _unused_10:1;
    vuint32 ATES:1;
    vuint32 PTES:1;
    vuint32 _unused_13:1;
    vuint32 _unused_14:1;
    vuint32 _unused_15:1;
    vuint32 MSTTES:1;
    vuint32 _unused_17:1;
    vuint32 _unused_18:6;
    vuint32 FSMPES:1;
    vuint32 _unused_25:7;
  } B;
} EMAC_MAC_DPP_FSM_INTERRUPT_STATUS_tag;

typedef union EMAC_MAC_FSM_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 TMOUTEN:1;
    vuint32 PRTYEN:1;
    vuint32 _unused_2:6;
    vuint32 TTEIN:1;
    vuint32 RTEIN:1;
    vuint32 _unused_10:1;
    vuint32 ATEIN:1;
    vuint32 PTEIN:1;
    vuint32 _unused_13:1;
    vuint32 _unused_14:1;
    vuint32 _unused_15:1;
    vuint32 TPEIN:1;
    vuint32 RPEIN:1;
    vuint32 _unused_18:1;
    vuint32 APEIN:1;
    vuint32 PPEIN:1;
    vuint32 _unused_21:1;
    vuint32 _unused_22:1;
    vuint32 _unused_23:1;
    vuint32 TLGRNML:1;
    vuint32 RLGRNML:1;
    vuint32 _unused_26:1;
    vuint32 ALGRNML:1;
    vuint32 PLGRNML:1;
    vuint32 _unused_29:1;
    vuint32 _unused_30:1;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_FSM_CONTROL_tag;

typedef union EMAC_MAC_FSM_ACT_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 TMR:10;
    vuint32 _unused_10:6;
    vuint32 NTMRMD:4;
    vuint32 LTMRMD:4;
    vuint32 _unused_24:8;
  } B;
} EMAC_MAC_FSM_ACT_TIMER_tag;

typedef union EMAC_SCS_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 MAC_SCS1:32;
  } B;
} EMAC_SCS_REG1_tag;

typedef union EMAC_MAC_MDIO_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 GB:1;
    vuint32 C45E:1;
    vuint32 GOC_0:1;
    vuint32 GOC_1:1;
    vuint32 SKAP:1;
    vuint32 _unused_5:3;
    vuint32 CR:4;
    vuint32 NTC:3;
    vuint32 _unused_15:1;
    vuint32 RDA:5;
    vuint32 PA:5;
    vuint32 BTB:1;
    vuint32 PSE:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MAC_MDIO_ADDRESS_tag;

typedef union EMAC_MAC_MDIO_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 GD:16;
    vuint32 RA:16;
  } B;
} EMAC_MAC_MDIO_DATA_tag;

typedef union EMAC_MAC_CSR_SW_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 RCWE:1;
    vuint32 _unused_1:7;
    vuint32 SEEN:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MAC_CSR_SW_CTRL_tag;

typedef union EMAC_MAC_FPE_CTRL_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 EFPE:1;
    vuint32 SVER:1;
    vuint32 SRSP:1;
    vuint32 S1_SET_0:1;
    vuint32 _unused_4:12;
    vuint32 RVER:1;
    vuint32 RRSP:1;
    vuint32 TVER:1;
    vuint32 TRSP:1;
    vuint32 _unused_20:12;
  } B;
} EMAC_MAC_FPE_CTRL_STS_tag;

typedef union EMAC_MAC_PRESN_TIME_NS_union_tag {
  vuint32 R;
  struct {
    vuint32 MPTN:32;
  } B;
} EMAC_MAC_PRESN_TIME_NS_tag;

typedef union EMAC_MAC_PRESN_TIME_UPDT_union_tag {
  vuint32 R;
  struct {
    vuint32 MPTU:32;
  } B;
} EMAC_MAC_PRESN_TIME_UPDT_tag;

typedef union EMAC_MAC_ADDRESS0_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:2;
    vuint32 _unused_18:13;
    vuint32 AE:1;
  } B;
} EMAC_MAC_ADDRESS0_HIGH_tag;

typedef union EMAC_MAC_ADDRESS0_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} EMAC_MAC_ADDRESS0_LOW_tag;

typedef union EMAC_MAC_ADDRESS1_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:2;
    vuint32 _unused_18:6;
    vuint32 MBC:6;
    vuint32 SA:1;
    vuint32 AE:1;
  } B;
} EMAC_MAC_ADDRESS1_HIGH_tag;

typedef union EMAC_MAC_ADDRESS1_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} EMAC_MAC_ADDRESS1_LOW_tag;

typedef union EMAC_MAC_ADDRESS2_HIGH_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRHI:16;
    vuint32 DCS:2;
    vuint32 _unused_18:6;
    vuint32 MBC:6;
    vuint32 SA:1;
    vuint32 AE:1;
  } B;
} EMAC_MAC_ADDRESS2_HIGH_tag;

typedef union EMAC_MAC_ADDRESS2_LOW_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDRLO:32;
  } B;
} EMAC_MAC_ADDRESS2_LOW_tag;

typedef union EMAC_MMC_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 CNTRST:1;
    vuint32 CNTSTOPRO:1;
    vuint32 RSTONRD:1;
    vuint32 CNTFREEZ:1;
    vuint32 CNTPRST:1;
    vuint32 CNTPRSTLVL:1;
    vuint32 _unused_6:2;
    vuint32 UCDBC:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MMC_CONTROL_tag;

typedef union EMAC_MMC_RX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXGBPKTIS:1;
    vuint32 RXGBOCTIS:1;
    vuint32 RXGOCTIS:1;
    vuint32 RXBCGPIS:1;
    vuint32 RXMCGPIS:1;
    vuint32 RXCRCERPIS:1;
    vuint32 RXALGNERPIS:1;
    vuint32 RXRUNTPIS:1;
    vuint32 RXJABERPIS:1;
    vuint32 RXUSIZEGPIS:1;
    vuint32 RXOSIZEGPIS:1;
    vuint32 RX64OCTGBPIS:1;
    vuint32 RX65T127OCTGBPIS:1;
    vuint32 RX128T255OCTGBPIS:1;
    vuint32 RX256T511OCTGBPIS:1;
    vuint32 RX512T1023OCTGBPIS:1;
    vuint32 RX1024TMAXOCTGBPIS:1;
    vuint32 RXUCGPIS:1;
    vuint32 RXLENERPIS:1;
    vuint32 RXORANGEPIS:1;
    vuint32 RXPAUSPIS:1;
    vuint32 RXFOVPIS:1;
    vuint32 RXVLANGBPIS:1;
    vuint32 RXWDOGPIS:1;
    vuint32 RXRCVERRPIS:1;
    vuint32 RXCTRLPIS:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MMC_RX_INTERRUPT_tag;

typedef union EMAC_MMC_TX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 TXGBOCTIS:1;
    vuint32 TXGBPKTIS:1;
    vuint32 TXBCGPIS:1;
    vuint32 TXMCGPIS:1;
    vuint32 TX64OCTGBPIS:1;
    vuint32 TX65T127OCTGBPIS:1;
    vuint32 TX128T255OCTGBPIS:1;
    vuint32 TX256T511OCTGBPIS:1;
    vuint32 TX512T1023OCTGBPIS:1;
    vuint32 TX1024TMAXOCTGBPIS:1;
    vuint32 TXUCGBPIS:1;
    vuint32 TXMCGBPIS:1;
    vuint32 TXBCGBPIS:1;
    vuint32 TXUFLOWERPIS:1;
    vuint32 TXSCOLGPIS:1;
    vuint32 TXMCOLGPIS:1;
    vuint32 TXDEFPIS:1;
    vuint32 TXLATCOLPIS:1;
    vuint32 TXEXCOLPIS:1;
    vuint32 TXCARERPIS:1;
    vuint32 TXGOCTIS:1;
    vuint32 TXGPKTIS:1;
    vuint32 TXEXDEFPIS:1;
    vuint32 TXPAUSPIS:1;
    vuint32 TXVLANGPIS:1;
    vuint32 TXOSIZEGPIS:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MMC_TX_INTERRUPT_tag;

typedef union EMAC_MMC_RX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 RXGBPKTIM:1;
    vuint32 RXGBOCTIM:1;
    vuint32 RXGOCTIM:1;
    vuint32 RXBCGPIM:1;
    vuint32 RXMCGPIM:1;
    vuint32 RXCRCERPIM:1;
    vuint32 RXALGNERPIM:1;
    vuint32 RXRUNTPIM:1;
    vuint32 RXJABERPIM:1;
    vuint32 RXUSIZEGPIM:1;
    vuint32 RXOSIZEGPIM:1;
    vuint32 RX64OCTGBPIM:1;
    vuint32 RX65T127OCTGBPIM:1;
    vuint32 RX128T255OCTGBPIM:1;
    vuint32 RX256T511OCTGBPIM:1;
    vuint32 RX512T1023OCTGBPIM:1;
    vuint32 RX1024TMAXOCTGBPIM:1;
    vuint32 RXUCGPIM:1;
    vuint32 RXLENERPIM:1;
    vuint32 RXORANGEPIM:1;
    vuint32 RXPAUSPIM:1;
    vuint32 RXFOVPIM:1;
    vuint32 RXVLANGBPIM:1;
    vuint32 RXWDOGPIM:1;
    vuint32 RXRCVERRPIM:1;
    vuint32 RXCTRLPIM:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MMC_RX_INTERRUPT_MASK_tag;

typedef union EMAC_MMC_TX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 TXGBOCTIM:1;
    vuint32 TXGBPKTIM:1;
    vuint32 TXBCGPIM:1;
    vuint32 TXMCGPIM:1;
    vuint32 TX64OCTGBPIM:1;
    vuint32 TX65T127OCTGBPIM:1;
    vuint32 TX128T255OCTGBPIM:1;
    vuint32 TX256T511OCTGBPIM:1;
    vuint32 TX512T1023OCTGBPIM:1;
    vuint32 TX1024TMAXOCTGBPIM:1;
    vuint32 TXUCGBPIM:1;
    vuint32 TXMCGBPIM:1;
    vuint32 TXBCGBPIM:1;
    vuint32 TXUFLOWERPIM:1;
    vuint32 TXSCOLGPIM:1;
    vuint32 TXMCOLGPIM:1;
    vuint32 TXDEFPIM:1;
    vuint32 TXLATCOLPIM:1;
    vuint32 TXEXCOLPIM:1;
    vuint32 TXCARERPIM:1;
    vuint32 TXGOCTIM:1;
    vuint32 TXGPKTIM:1;
    vuint32 TXEXDEFPIM:1;
    vuint32 TXPAUSPIM:1;
    vuint32 TXVLANGPIM:1;
    vuint32 TXOSIZEGPIM:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MMC_TX_INTERRUPT_MASK_tag;

typedef union EMAC_TX_OCTET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOCTGB:32;
  } B;
} EMAC_TX_OCTET_COUNT_GOOD_BAD_tag;

typedef union EMAC_TX_PACKET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPKTGB:32;
  } B;
} EMAC_TX_PACKET_COUNT_GOOD_BAD_tag;

typedef union EMAC_TX_BROADCAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXBCASTG:32;
  } B;
} EMAC_TX_BROADCAST_PACKETS_GOOD_tag;

typedef union EMAC_TX_MULTICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMCASTG:32;
  } B;
} EMAC_TX_MULTICAST_PACKETS_GOOD_tag;

typedef union EMAC_TX_64OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX64OCTGB:32;
  } B;
} EMAC_TX_64OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX65_127OCTGB:32;
  } B;
} EMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX128_255OCTGB:32;
  } B;
} EMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX256_511OCTGB:32;
  } B;
} EMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX512_1023OCTGB:32;
  } B;
} EMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TX1024_MAXOCTGB:32;
  } B;
} EMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_UNICAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUCASTGB:32;
  } B;
} EMAC_TX_UNICAST_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_MULTICAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMCASTGB:32;
  } B;
} EMAC_TX_MULTICAST_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_BROADCAST_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXBCASTGB:32;
  } B;
} EMAC_TX_BROADCAST_PACKETS_GOOD_BAD_tag;

typedef union EMAC_TX_UNDERFLOW_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNDRFLW:32;
  } B;
} EMAC_TX_UNDERFLOW_ERROR_PACKETS_tag;

typedef union EMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXSNGLCOLG:32;
  } B;
} EMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_tag;

typedef union EMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXMULTCOLG:32;
  } B;
} EMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_tag;

typedef union EMAC_TX_DEFERRED_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXDEFRD:32;
  } B;
} EMAC_TX_DEFERRED_PACKETS_tag;

typedef union EMAC_TX_LATE_COLLISION_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXLATECOL:32;
  } B;
} EMAC_TX_LATE_COLLISION_PACKETS_tag;

typedef union EMAC_TX_EXCESSIVE_COLLISION_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXEXSCOL:32;
  } B;
} EMAC_TX_EXCESSIVE_COLLISION_PACKETS_tag;

typedef union EMAC_TX_CARRIER_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCARR:32;
  } B;
} EMAC_TX_CARRIER_ERROR_PACKETS_tag;

typedef union EMAC_TX_OCTET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOCTG:32;
  } B;
} EMAC_TX_OCTET_COUNT_GOOD_tag;

typedef union EMAC_TX_PACKET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPKTG:32;
  } B;
} EMAC_TX_PACKET_COUNT_GOOD_tag;

typedef union EMAC_TX_EXCESSIVE_DEFERRAL_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXEXSDEF:32;
  } B;
} EMAC_TX_EXCESSIVE_DEFERRAL_ERROR_tag;

typedef union EMAC_TX_PAUSE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXPAUSE:32;
  } B;
} EMAC_TX_PAUSE_PACKETS_tag;

typedef union EMAC_TX_VLAN_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXVLANG:32;
  } B;
} EMAC_TX_VLAN_PACKETS_GOOD_tag;

typedef union EMAC_TX_OSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 TXOSIZG:32;
  } B;
} EMAC_TX_OSIZE_PACKETS_GOOD_tag;

typedef union EMAC_RX_PACKETS_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPKTGB:32;
  } B;
} EMAC_RX_PACKETS_COUNT_GOOD_BAD_tag;

typedef union EMAC_RX_OCTET_COUNT_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOCTGB:32;
  } B;
} EMAC_RX_OCTET_COUNT_GOOD_BAD_tag;

typedef union EMAC_RX_OCTET_COUNT_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOCTG:32;
  } B;
} EMAC_RX_OCTET_COUNT_GOOD_tag;

typedef union EMAC_RX_BROADCAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXBCASTG:32;
  } B;
} EMAC_RX_BROADCAST_PACKETS_GOOD_tag;

typedef union EMAC_RX_MULTICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXMCASTG:32;
  } B;
} EMAC_RX_MULTICAST_PACKETS_GOOD_tag;

typedef union EMAC_RX_CRC_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXCRCERR:32;
  } B;
} EMAC_RX_CRC_ERROR_PACKETS_tag;

typedef union EMAC_RX_ALIGNMENT_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXALGNERR:32;
  } B;
} EMAC_RX_ALIGNMENT_ERROR_PACKETS_tag;

typedef union EMAC_RX_RUNT_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXRUNTERR:32;
  } B;
} EMAC_RX_RUNT_ERROR_PACKETS_tag;

typedef union EMAC_RX_JABBER_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXJABERR:32;
  } B;
} EMAC_RX_JABBER_ERROR_PACKETS_tag;

typedef union EMAC_RX_UNDERSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXUNDERSZG:32;
  } B;
} EMAC_RX_UNDERSIZE_PACKETS_GOOD_tag;

typedef union EMAC_RX_OVERSIZE_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOVERSZG:32;
  } B;
} EMAC_RX_OVERSIZE_PACKETS_GOOD_tag;

typedef union EMAC_RX_64OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX64OCTGB:32;
  } B;
} EMAC_RX_64OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX65_127OCTGB:32;
  } B;
} EMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX128_255OCTGB:32;
  } B;
} EMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX256_511OCTGB:32;
  } B;
} EMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX512_1023OCTGB:32;
  } B;
} EMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RX1024_MAXOCTGB:32;
  } B;
} EMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_UNICAST_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXUCASTG:32;
  } B;
} EMAC_RX_UNICAST_PACKETS_GOOD_tag;

typedef union EMAC_RX_LENGTH_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXLENERR:32;
  } B;
} EMAC_RX_LENGTH_ERROR_PACKETS_tag;

typedef union EMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXOUTOFRNG:32;
  } B;
} EMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_tag;

typedef union EMAC_RX_PAUSE_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAUSEPKT:32;
  } B;
} EMAC_RX_PAUSE_PACKETS_tag;

typedef union EMAC_RX_FIFO_OVERFLOW_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXFIFOOVFL:32;
  } B;
} EMAC_RX_FIFO_OVERFLOW_PACKETS_tag;

typedef union EMAC_RX_VLAN_PACKETS_GOOD_BAD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXVLANPKTGB:32;
  } B;
} EMAC_RX_VLAN_PACKETS_GOOD_BAD_tag;

typedef union EMAC_RX_WATCHDOG_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXWDGERR:32;
  } B;
} EMAC_RX_WATCHDOG_ERROR_PACKETS_tag;

typedef union EMAC_RX_RECEIVE_ERROR_PACKETS_union_tag {
  vuint32 R;
  struct {
    vuint32 RXRCVERR:32;
  } B;
} EMAC_RX_RECEIVE_ERROR_PACKETS_tag;

typedef union EMAC_RX_CONTROL_PACKETS_GOOD_union_tag {
  vuint32 R;
  struct {
    vuint32 RXCTRLG:32;
  } B;
} EMAC_RX_CONTROL_PACKETS_GOOD_tag;

typedef union EMAC_MMC_FPE_TX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 FCIS:1;
    vuint32 HRCIS:1;
    vuint32 _unused_2:30;
  } B;
} EMAC_MMC_FPE_TX_INTERRUPT_tag;

typedef union EMAC_MMC_FPE_TX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 FCIM:1;
    vuint32 HRCIM:1;
    vuint32 _unused_2:30;
  } B;
} EMAC_MMC_FPE_TX_INTERRUPT_MASK_tag;

typedef union EMAC_MMC_TX_FPE_FRAGMENT_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXFFC:32;
  } B;
} EMAC_MMC_TX_FPE_FRAGMENT_CNTR_tag;

typedef union EMAC_MMC_TX_HOLD_REQ_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 TXHRC:32;
  } B;
} EMAC_MMC_TX_HOLD_REQ_CNTR_tag;

typedef union EMAC_MMC_FPE_RX_INTERRUPT_union_tag {
  vuint32 R;
  struct {
    vuint32 PAECIS:1;
    vuint32 PSECIS:1;
    vuint32 PAOCIS:1;
    vuint32 FCIS:1;
    vuint32 _unused_4:28;
  } B;
} EMAC_MMC_FPE_RX_INTERRUPT_tag;

typedef union EMAC_MMC_FPE_RX_INTERRUPT_MASK_union_tag {
  vuint32 R;
  struct {
    vuint32 PAECIM:1;
    vuint32 PSECIM:1;
    vuint32 PAOCIM:1;
    vuint32 FCIM:1;
    vuint32 _unused_4:28;
  } B;
} EMAC_MMC_FPE_RX_INTERRUPT_MASK_tag;

typedef union EMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PAEC:32;
  } B;
} EMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_tag;

typedef union EMAC_MMC_RX_PACKET_SMD_ERR_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PSEC:32;
  } B;
} EMAC_MMC_RX_PACKET_SMD_ERR_CNTR_tag;

typedef union EMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 PAOC:32;
  } B;
} EMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_tag;

typedef union EMAC_MMC_RX_FPE_FRAGMENT_CNTR_union_tag {
  vuint32 R;
  struct {
    vuint32 FFC:32;
  } B;
} EMAC_MMC_RX_FPE_FRAGMENT_CNTR_tag;

typedef union EMAC_MAC_L3_L4_CONTROL0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN0:1;
    vuint32 _unused_1:1;
    vuint32 L3SAM0:1;
    vuint32 L3SAIM0:1;
    vuint32 L3DAM0:1;
    vuint32 L3DAIM0:1;
    vuint32 L3HSBM0:5;
    vuint32 L3HDBM0:5;
    vuint32 L4PEN0:1;
    vuint32 _unused_17:1;
    vuint32 L4SPM0:1;
    vuint32 L4SPIM0:1;
    vuint32 L4DPM0:1;
    vuint32 L4DPIM0:1;
    vuint32 _unused_22:2;
    vuint32 DMCHN0:1;
    vuint32 _unused_25:3;
    vuint32 DMCHEN0:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MAC_L3_L4_CONTROL0_tag;

typedef union EMAC_MAC_LAYER4_ADDRESS0_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP0:16;
    vuint32 L4DP0:16;
  } B;
} EMAC_MAC_LAYER4_ADDRESS0_tag;

typedef union EMAC_MAC_LAYER3_ADDR0_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A00:32;
  } B;
} EMAC_MAC_LAYER3_ADDR0_REG0_tag;

typedef union EMAC_MAC_LAYER3_ADDR1_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A10:32;
  } B;
} EMAC_MAC_LAYER3_ADDR1_REG0_tag;

typedef union EMAC_MAC_LAYER3_ADDR2_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A20:32;
  } B;
} EMAC_MAC_LAYER3_ADDR2_REG0_tag;

typedef union EMAC_MAC_LAYER3_ADDR3_REG0_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A30:32;
  } B;
} EMAC_MAC_LAYER3_ADDR3_REG0_tag;

typedef union EMAC_MAC_L3_L4_CONTROL1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN1:1;
    vuint32 _unused_1:1;
    vuint32 L3SAM1:1;
    vuint32 L3SAIM1:1;
    vuint32 L3DAM1:1;
    vuint32 L3DAIM1:1;
    vuint32 L3HSBM1:5;
    vuint32 L3HDBM1:5;
    vuint32 L4PEN1:1;
    vuint32 _unused_17:1;
    vuint32 L4SPM1:1;
    vuint32 L4SPIM1:1;
    vuint32 L4DPM1:1;
    vuint32 L4DPIM1:1;
    vuint32 _unused_22:2;
    vuint32 DMCHN1:1;
    vuint32 _unused_25:3;
    vuint32 DMCHEN1:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MAC_L3_L4_CONTROL1_tag;

typedef union EMAC_MAC_LAYER4_ADDRESS1_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP1:16;
    vuint32 L4DP1:16;
  } B;
} EMAC_MAC_LAYER4_ADDRESS1_tag;

typedef union EMAC_MAC_LAYER3_ADDR0_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A01:32;
  } B;
} EMAC_MAC_LAYER3_ADDR0_REG1_tag;

typedef union EMAC_MAC_LAYER3_ADDR1_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A11:32;
  } B;
} EMAC_MAC_LAYER3_ADDR1_REG1_tag;

typedef union EMAC_MAC_LAYER3_ADDR2_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A21:32;
  } B;
} EMAC_MAC_LAYER3_ADDR2_REG1_tag;

typedef union EMAC_MAC_LAYER3_ADDR3_REG1_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A31:32;
  } B;
} EMAC_MAC_LAYER3_ADDR3_REG1_tag;

typedef union EMAC_MAC_L3_L4_CONTROL2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN2:1;
    vuint32 _unused_1:1;
    vuint32 L3SAM2:1;
    vuint32 L3SAIM2:1;
    vuint32 L3DAM2:1;
    vuint32 L3DAIM2:1;
    vuint32 L3HSBM2:5;
    vuint32 L3HDBM2:5;
    vuint32 L4PEN2:1;
    vuint32 _unused_17:1;
    vuint32 L4SPM2:1;
    vuint32 L4SPIM2:1;
    vuint32 L4DPM2:1;
    vuint32 L4DPIM2:1;
    vuint32 _unused_22:2;
    vuint32 DMCHN2:1;
    vuint32 _unused_25:3;
    vuint32 DMCHEN2:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MAC_L3_L4_CONTROL2_tag;

typedef union EMAC_MAC_LAYER4_ADDRESS2_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP2:16;
    vuint32 L4DP2:16;
  } B;
} EMAC_MAC_LAYER4_ADDRESS2_tag;

typedef union EMAC_MAC_LAYER3_ADDR0_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A02:32;
  } B;
} EMAC_MAC_LAYER3_ADDR0_REG2_tag;

typedef union EMAC_MAC_LAYER3_ADDR1_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A12:32;
  } B;
} EMAC_MAC_LAYER3_ADDR1_REG2_tag;

typedef union EMAC_MAC_LAYER3_ADDR2_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A22:32;
  } B;
} EMAC_MAC_LAYER3_ADDR2_REG2_tag;

typedef union EMAC_MAC_LAYER3_ADDR3_REG2_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A32:32;
  } B;
} EMAC_MAC_LAYER3_ADDR3_REG2_tag;

typedef union EMAC_MAC_L3_L4_CONTROL3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3PEN3:1;
    vuint32 _unused_1:1;
    vuint32 L3SAM3:1;
    vuint32 L3SAIM3:1;
    vuint32 L3DAM3:1;
    vuint32 L3DAIM3:1;
    vuint32 L3HSBM3:5;
    vuint32 L3HDBM3:5;
    vuint32 L4PEN3:1;
    vuint32 _unused_17:1;
    vuint32 L4SPM3:1;
    vuint32 L4SPIM3:1;
    vuint32 L4DPM3:1;
    vuint32 L4DPIM3:1;
    vuint32 _unused_22:2;
    vuint32 DMCHN3:1;
    vuint32 _unused_25:3;
    vuint32 DMCHEN3:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MAC_L3_L4_CONTROL3_tag;

typedef union EMAC_MAC_LAYER4_ADDRESS3_union_tag {
  vuint32 R;
  struct {
    vuint32 L4SP3:16;
    vuint32 L4DP3:16;
  } B;
} EMAC_MAC_LAYER4_ADDRESS3_tag;

typedef union EMAC_MAC_LAYER3_ADDR0_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A03:32;
  } B;
} EMAC_MAC_LAYER3_ADDR0_REG3_tag;

typedef union EMAC_MAC_LAYER3_ADDR1_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A13:32;
  } B;
} EMAC_MAC_LAYER3_ADDR1_REG3_tag;

typedef union EMAC_MAC_LAYER3_ADDR2_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A23:32;
  } B;
} EMAC_MAC_LAYER3_ADDR2_REG3_tag;

typedef union EMAC_MAC_LAYER3_ADDR3_REG3_union_tag {
  vuint32 R;
  struct {
    vuint32 L3A33:32;
  } B;
} EMAC_MAC_LAYER3_ADDR3_REG3_tag;

typedef union EMAC_MAC_TIMESTAMP_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 TSENA:1;
    vuint32 TSCFUPDT:1;
    vuint32 TSINIT:1;
    vuint32 TSUPDT:1;
    vuint32 _unused_4:1;
    vuint32 TSADDREG:1;
    vuint32 PTGE:1;
    vuint32 _unused_7:1;
    vuint32 TSENALL:1;
    vuint32 TSCTRLSSR:1;
    vuint32 TSVER2ENA:1;
    vuint32 TSIPENA:1;
    vuint32 TSIPV6ENA:1;
    vuint32 TSIPV4ENA:1;
    vuint32 TSEVNTENA:1;
    vuint32 TSMSTRENA:1;
    vuint32 SNAPTYPSEL:2;
    vuint32 TSENMACADDR:1;
    vuint32 _unused_19:1;
    vuint32 ESTI:1;
    vuint32 _unused_21:3;
    vuint32 TXTSSTSM:1;
    vuint32 _unused_25:3;
    vuint32 AV8021ASMEN:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MAC_TIMESTAMP_CONTROL_tag;

typedef union EMAC_MAC_SUB_SECOND_INCREMENT_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:8;
    vuint32 SNSINC:8;
    vuint32 SSINC:8;
    vuint32 _unused_24:8;
  } B;
} EMAC_MAC_SUB_SECOND_INCREMENT_tag;

typedef union EMAC_MAC_SYSTEM_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSS:32;
  } B;
} EMAC_MAC_SYSTEM_TIME_SECONDS_tag;

typedef union EMAC_MAC_SYSTEM_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSS:31;
    vuint32 _unused_31:1;
  } B;
} EMAC_MAC_SYSTEM_TIME_NANOSECONDS_tag;

typedef union EMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_union_tag {
  vuint32 R;
  struct {
    vuint32 TSS:32;
  } B;
} EMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_tag;

typedef union EMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSS:31;
    vuint32 ADDSUB:1;
  } B;
} EMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_tag;

typedef union EMAC_MAC_TIMESTAMP_ADDEND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSAR:32;
  } B;
} EMAC_MAC_TIMESTAMP_ADDEND_tag;

typedef union EMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSHWR:16;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_tag;

typedef union EMAC_MAC_TIMESTAMP_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSSOVF:1;
    vuint32 TSTARGT0:1;
    vuint32 _unused_2:1;
    vuint32 TSTRGTERR0:1;
    vuint32 TSTARGT1:1;
    vuint32 TSTRGTERR1:1;
    vuint32 TSTARGT2:1;
    vuint32 TSTRGTERR2:1;
    vuint32 TSTARGT3:1;
    vuint32 TSTRGTERR3:1;
    vuint32 _unused_10:5;
    vuint32 TXTSSIS:1;
    vuint32 _unused_16:4;
    vuint32 _unused_20:4;
    vuint32 _unused_24:1;
    vuint32 _unused_25:5;
    vuint32 _unused_30:2;
  } B;
} EMAC_MAC_TIMESTAMP_STATUS_tag;

typedef union EMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXTSSLO:31;
    vuint32 TXTSSMIS:1;
  } B;
} EMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_tag;

typedef union EMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXTSSHI:32;
  } B;
} EMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_tag;

typedef union EMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_union_tag {
  vuint32 R;
  struct {
    vuint32 OSTIAC:32;
  } B;
} EMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_tag;

typedef union EMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_union_tag {
  vuint32 R;
  struct {
    vuint32 OSTEAC:32;
  } B;
} EMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_tag;

typedef union EMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSIC:32;
  } B;
} EMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_tag;

typedef union EMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_union_tag {
  vuint32 R;
  struct {
    vuint32 TSEC:32;
  } B;
} EMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_tag;

typedef union EMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:8;
    vuint32 TSICSNS:8;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_tag;

typedef union EMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:8;
    vuint32 TSECSNS:8;
    vuint32 _unused_16:16;
  } B;
} EMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_tag;

typedef union EMAC_MAC_TIMESTAMP_INGRESS_LATENCY_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:8;
    vuint32 ITLSNS:8;
    vuint32 ITLNS:12;
    vuint32 _unused_28:4;
  } B;
} EMAC_MAC_TIMESTAMP_INGRESS_LATENCY_tag;

typedef union EMAC_MAC_TIMESTAMP_EGRESS_LATENCY_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:8;
    vuint32 ETLSNS:8;
    vuint32 ETLNS:12;
    vuint32 _unused_28:4;
  } B;
} EMAC_MAC_TIMESTAMP_EGRESS_LATENCY_tag;

typedef union EMAC_MAC_PPS_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSCTRL_PPSCMD:4;
    vuint32 PPSEN0:1;
    vuint32 TRGTMODSEL0:2;
    vuint32 MCGREN0:1;
    vuint32 PPSCMD1:4;
    vuint32 _unused_12:1;
    vuint32 TRGTMODSEL1:2;
    vuint32 MCGREN1:1;
    vuint32 PPSCMD2:4;
    vuint32 _unused_20:1;
    vuint32 TRGTMODSEL2:2;
    vuint32 MCGREN2:1;
    vuint32 PPSCMD3:4;
    vuint32 _unused_28:1;
    vuint32 TRGTMODSEL3:2;
    vuint32 MCGREN3:1;
  } B;
} EMAC_MAC_PPS_CONTROL_tag;

typedef union EMAC_MAC_PPS0_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH0:32;
  } B;
} EMAC_MAC_PPS0_TARGET_TIME_SECONDS_tag;

typedef union EMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL0:31;
    vuint32 TRGTBUSY0:1;
  } B;
} EMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_tag;

typedef union EMAC_MAC_PPS0_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT0:32;
  } B;
} EMAC_MAC_PPS0_INTERVAL_tag;

typedef union EMAC_MAC_PPS0_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH0:32;
  } B;
} EMAC_MAC_PPS0_WIDTH_tag;

typedef union EMAC_MAC_PPS1_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH1:32;
  } B;
} EMAC_MAC_PPS1_TARGET_TIME_SECONDS_tag;

typedef union EMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL1:31;
    vuint32 TRGTBUSY1:1;
  } B;
} EMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_tag;

typedef union EMAC_MAC_PPS1_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT1:32;
  } B;
} EMAC_MAC_PPS1_INTERVAL_tag;

typedef union EMAC_MAC_PPS1_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH1:32;
  } B;
} EMAC_MAC_PPS1_WIDTH_tag;

typedef union EMAC_MAC_PPS2_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH2:32;
  } B;
} EMAC_MAC_PPS2_TARGET_TIME_SECONDS_tag;

typedef union EMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL2:31;
    vuint32 TRGTBUSY2:1;
  } B;
} EMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_tag;

typedef union EMAC_MAC_PPS2_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT2:32;
  } B;
} EMAC_MAC_PPS2_INTERVAL_tag;

typedef union EMAC_MAC_PPS2_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH2:32;
  } B;
} EMAC_MAC_PPS2_WIDTH_tag;

typedef union EMAC_MAC_PPS3_TARGET_TIME_SECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TSTRH3:32;
  } B;
} EMAC_MAC_PPS3_TARGET_TIME_SECONDS_tag;

typedef union EMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_union_tag {
  vuint32 R;
  struct {
    vuint32 TTSL3:31;
    vuint32 TRGTBUSY3:1;
  } B;
} EMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_tag;

typedef union EMAC_MAC_PPS3_INTERVAL_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSINT3:32;
  } B;
} EMAC_MAC_PPS3_INTERVAL_tag;

typedef union EMAC_MAC_PPS3_WIDTH_union_tag {
  vuint32 R;
  struct {
    vuint32 PPSWIDTH3:32;
  } B;
} EMAC_MAC_PPS3_WIDTH_tag;

typedef union EMAC_MTL_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 DTXSTS:1;
    vuint32 RAA:1;
    vuint32 _unused_3:2;
    vuint32 SCHALG:2;
    vuint32 _unused_7:1;
    vuint32 CNTPRST:1;
    vuint32 CNTCLR:1;
    vuint32 _unused_10:5;
    vuint32 FRPE:1;
    vuint32 _unused_16:16;
  } B;
} EMAC_MTL_OPERATION_MODE_tag;

typedef union EMAC_MTL_DBG_CTL_union_tag {
  vuint32 R;
  struct {
    vuint32 FDBGEN:1;
    vuint32 DBGMOD:1;
    vuint32 BYTEEN:2;
    vuint32 _unused_4:1;
    vuint32 PKTSTATE:2;
    vuint32 _unused_7:1;
    vuint32 RSTALL:1;
    vuint32 RSTSEL:1;
    vuint32 FIFORDEN:1;
    vuint32 FIFOWREN:1;
    vuint32 FIFOSEL:2;
    vuint32 PKTIE:1;
    vuint32 STSIE:1;
    vuint32 EIEE:1;
    vuint32 EIEC:2;
    vuint32 _unused_19:13;
  } B;
} EMAC_MTL_DBG_CTL_tag;

typedef union EMAC_MTL_DBG_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 FIFOBUSY:1;
    vuint32 PKTSTATE:2;
    vuint32 BYTEEN:2;
    vuint32 _unused_5:3;
    vuint32 PKTI:1;
    vuint32 STSI:1;
    vuint32 _unused_10:5;
    vuint32 LOCR:17;
  } B;
} EMAC_MTL_DBG_STS_tag;

typedef union EMAC_MTL_FIFO_DEBUG_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 FDBGDATA:32;
  } B;
} EMAC_MTL_FIFO_DEBUG_DATA_tag;

typedef union EMAC_MTL_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 Q0IS:1;
    vuint32 Q1IS:1;
    vuint32 _unused_2:1;
    vuint32 _unused_3:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 _unused_6:1;
    vuint32 _unused_7:1;
    vuint32 _unused_8:8;
    vuint32 _unused_16:1;
    vuint32 DBGIS:1;
    vuint32 ESTIS:1;
    vuint32 _unused_19:4;
    vuint32 MTLPIS:1;
    vuint32 _unused_24:8;
  } B;
} EMAC_MTL_INTERRUPT_STATUS_tag;

typedef union EMAC_MTL_RXQ_DMA_MAP0_union_tag {
  vuint32 R;
  struct {
    vuint32 Q0MDMACH:1;
    vuint32 _unused_1:3;
    vuint32 Q0DDMACH:1;
    vuint32 _unused_5:3;
    vuint32 Q1MDMACH:1;
    vuint32 _unused_9:3;
    vuint32 Q1DDMACH:1;
    vuint32 _unused_13:3;
    vuint32 _unused_16:1;
    vuint32 _unused_17:3;
    vuint32 _unused_20:1;
    vuint32 _unused_21:3;
    vuint32 _unused_24:1;
    vuint32 _unused_25:3;
    vuint32 _unused_28:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MTL_RXQ_DMA_MAP0_tag;

typedef union EMAC_MTL_TBS_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 ESTM:1;
    vuint32 LEOV:1;
    vuint32 _unused_2:2;
    vuint32 LEGOS:3;
    vuint32 _unused_7:1;
    vuint32 LEOS:24;
  } B;
} EMAC_MTL_TBS_CTRL_tag;

typedef union EMAC_MTL_EST_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 EEST:1;
    vuint32 SSWL:1;
    vuint32 _unused_2:2;
    vuint32 DDBF:1;
    vuint32 DFBS:1;
    vuint32 LCSE:2;
    vuint32 TILS:3;
    vuint32 _unused_11:1;
    vuint32 CTOV:12;
    vuint32 PTOV:8;
  } B;
} EMAC_MTL_EST_CONTROL_tag;

typedef union EMAC_MTL_EST_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 SWLC:1;
    vuint32 BTRE:1;
    vuint32 HLBF:1;
    vuint32 HLBS:1;
    vuint32 CGCE:1;
    vuint32 _unused_5:2;
    vuint32 SWOL:1;
    vuint32 BTRL:4;
    vuint32 _unused_12:4;
    vuint32 CGSN:4;
    vuint32 _unused_20:12;
  } B;
} EMAC_MTL_EST_STATUS_tag;

typedef union EMAC_MTL_EST_SCH_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 SEQN:2;
    vuint32 _unused_2:30;
  } B;
} EMAC_MTL_EST_SCH_ERROR_tag;

typedef union EMAC_MTL_EST_FRM_SIZE_ERROR_union_tag {
  vuint32 R;
  struct {
    vuint32 FEQN:2;
    vuint32 _unused_2:30;
  } B;
} EMAC_MTL_EST_FRM_SIZE_ERROR_tag;

typedef union EMAC_MTL_EST_FRM_SIZE_CAPTURE_union_tag {
  vuint32 R;
  struct {
    vuint32 HBFS:15;
    vuint32 _unused_15:1;
    vuint32 HBFQ:1;
    vuint32 _unused_17:15;
  } B;
} EMAC_MTL_EST_FRM_SIZE_CAPTURE_tag;

typedef union EMAC_MTL_EST_INTR_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 IECC:1;
    vuint32 IEBE:1;
    vuint32 IEHF:1;
    vuint32 IEHS:1;
    vuint32 CGCE:1;
    vuint32 _unused_5:27;
  } B;
} EMAC_MTL_EST_INTR_ENABLE_tag;

typedef union EMAC_MTL_EST_GCL_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SRWO:1;
    vuint32 R1W0:1;
    vuint32 GCRR:1;
    vuint32 _unused_3:1;
    vuint32 DBGM:1;
    vuint32 DBGB:1;
    vuint32 _unused_6:2;
    vuint32 ADDR:8;
    vuint32 _unused_16:4;
    vuint32 ERR0:1;
    vuint32 ESTEIEE:1;
    vuint32 ESTEIEC:2;
    vuint32 _unused_24:8;
  } B;
} EMAC_MTL_EST_GCL_CONTROL_tag;

typedef union EMAC_MTL_EST_GCL_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 GCD:32;
  } B;
} EMAC_MTL_EST_GCL_DATA_tag;

typedef union EMAC_MTL_FPE_CTRL_STS_union_tag {
  vuint32 R;
  struct {
    vuint32 AFSZ:2;
    vuint32 _unused_2:6;
    vuint32 PEC:2;
    vuint32 _unused_10:6;
    vuint32 _unused_16:12;
    vuint32 HRS:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_MTL_FPE_CTRL_STS_tag;

typedef union EMAC_MTL_FPE_ADVANCE_union_tag {
  vuint32 R;
  struct {
    vuint32 HADV:16;
    vuint32 RADV:16;
  } B;
} EMAC_MTL_FPE_ADVANCE_tag;

typedef union EMAC_MTL_RXP_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 NVE:6;
    vuint32 _unused_6:9;
    vuint32 MTL_SCS1:1;
    vuint32 NPE:6;
    vuint32 _unused_22:9;
    vuint32 RXPI:1;
  } B;
} EMAC_MTL_RXP_CONTROL_STATUS_tag;

typedef union EMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 NVEOVIS:1;
    vuint32 NPEOVIS:1;
    vuint32 FOOVIS:1;
    vuint32 PDRFIS:1;
    vuint32 _unused_4:12;
    vuint32 NVEOVIE:1;
    vuint32 NPEOVIE:1;
    vuint32 FOOVIE:1;
    vuint32 PDRFIE:1;
    vuint32 _unused_20:12;
  } B;
} EMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_tag;

typedef union EMAC_MTL_RXP_DROP_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPDC:31;
    vuint32 RXPDCOVF:1;
  } B;
} EMAC_MTL_RXP_DROP_CNT_tag;

typedef union EMAC_MTL_RXP_ERROR_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPEC:31;
    vuint32 RXPECOVF:1;
  } B;
} EMAC_MTL_RXP_ERROR_CNT_tag;

typedef union EMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ADDR:8;
    vuint32 _unused_8:8;
    vuint32 WRRDN:1;
    vuint32 _unused_17:3;
    vuint32 RXPEIEE:1;
    vuint32 RXPEIEC:2;
    vuint32 _unused_23:8;
    vuint32 STARTBUSY:1;
  } B;
} EMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_tag;

typedef union EMAC_MTL_RXP_INDIRECT_ACC_DATA_union_tag {
  vuint32 R;
  struct {
    vuint32 DATA:32;
  } B;
} EMAC_MTL_RXP_INDIRECT_ACC_DATA_tag;

typedef union EMAC_MTL_ECC_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 MTXEE:1;
    vuint32 MRXEE:1;
    vuint32 MESTEE:1;
    vuint32 MRXPEE:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:3;
    vuint32 MEEAO:1;
    vuint32 _unused_9:23;
  } B;
} EMAC_MTL_ECC_CONTROL_tag;

typedef union EMAC_MTL_SAFETY_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 MECIS:1;
    vuint32 MEUIS:1;
    vuint32 _unused_2:29;
    vuint32 _unused_31:1;
  } B;
} EMAC_MTL_SAFETY_INTERRUPT_STATUS_tag;

typedef union EMAC_MTL_ECC_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCEIE:1;
    vuint32 _unused_1:3;
    vuint32 RXCEIE:1;
    vuint32 _unused_5:3;
    vuint32 ECEIE:1;
    vuint32 _unused_9:3;
    vuint32 RPCEIE:1;
    vuint32 _unused_13:19;
  } B;
} EMAC_MTL_ECC_INTERRUPT_ENABLE_tag;

typedef union EMAC_MTL_ECC_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXCES:1;
    vuint32 TXAMS:1;
    vuint32 TXUES:1;
    vuint32 _unused_3:1;
    vuint32 RXCES:1;
    vuint32 RXAMS:1;
    vuint32 RXUES:1;
    vuint32 _unused_7:1;
    vuint32 ECES:1;
    vuint32 EAMS:1;
    vuint32 EUES:1;
    vuint32 _unused_11:1;
    vuint32 RPCES:1;
    vuint32 RPAMS:1;
    vuint32 RPUES:1;
    vuint32 _unused_15:17;
  } B;
} EMAC_MTL_ECC_INTERRUPT_STATUS_tag;

typedef union EMAC_MTL_ECC_ERR_STS_RCTL_union_tag {
  vuint32 R;
  struct {
    vuint32 EESRE:1;
    vuint32 EMS:3;
    vuint32 CCES:1;
    vuint32 CUES:1;
    vuint32 _unused_6:26;
  } B;
} EMAC_MTL_ECC_ERR_STS_RCTL_tag;

typedef union EMAC_MTL_ECC_ERR_ADDR_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ECEAS:16;
    vuint32 EUEAS:16;
  } B;
} EMAC_MTL_ECC_ERR_ADDR_STATUS_tag;

typedef union EMAC_MTL_ECC_ERR_CNTR_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ECECS:8;
    vuint32 _unused_8:8;
    vuint32 EUECS:4;
    vuint32 _unused_20:12;
  } B;
} EMAC_MTL_ECC_ERR_CNTR_STATUS_tag;

typedef union EMAC_MTL_DPP_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 EDPP:1;
    vuint32 OPE:1;
    vuint32 _unused_2:1;
    vuint32 _unused_3:1;
    vuint32 IPEID:1;
    vuint32 IPEMC:1;
    vuint32 IPEMTS:1;
    vuint32 IPEMRF:1;
    vuint32 IPEDDC:1;
    vuint32 _unused_9:1;
    vuint32 IPETD:1;
    vuint32 IPERD:1;
    vuint32 _unused_12:1;
    vuint32 _unused_13:1;
    vuint32 _unused_14:18;
  } B;
} EMAC_MTL_DPP_CONTROL_tag;

typedef union EMAC_MTL_TXQ0_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FTQ:1;
    vuint32 TSF:1;
    vuint32 TXQEN:2;
    vuint32 TTC:3;
    vuint32 _unused_7:9;
    vuint32 TQS:5;
    vuint32 _unused_21:11;
  } B;
} EMAC_MTL_TXQ0_OPERATION_MODE_tag;

typedef union EMAC_MTL_TXQ0_UNDERFLOW_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFRMCNT:11;
    vuint32 UFCNTOVF:1;
    vuint32 _unused_12:20;
  } B;
} EMAC_MTL_TXQ0_UNDERFLOW_tag;

typedef union EMAC_MTL_TXQ0_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 TXQPAUSED:1;
    vuint32 TRCSTS:2;
    vuint32 TWCSTS:1;
    vuint32 TXQSTS:1;
    vuint32 TXSTSFSTS:1;
    vuint32 _unused_6:10;
    vuint32 PTXQ:3;
    vuint32 _unused_19:1;
    vuint32 STXSTSF:3;
    vuint32 _unused_23:9;
  } B;
} EMAC_MTL_TXQ0_DEBUG_tag;

typedef union EMAC_MTL_TXQ0_ETS_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ABS:24;
    vuint32 _unused_24:8;
  } B;
} EMAC_MTL_TXQ0_ETS_STATUS_tag;

typedef union EMAC_MTL_TXQ0_QUANTUM_WEIGHT_union_tag {
  vuint32 R;
  struct {
    vuint32 ISCQW:21;
    vuint32 _unused_21:11;
  } B;
} EMAC_MTL_TXQ0_QUANTUM_WEIGHT_tag;

typedef union EMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNFIS:1;
    vuint32 ABPSIS:1;
    vuint32 _unused_2:6;
    vuint32 TXUIE:1;
    vuint32 ABPSIE:1;
    vuint32 _unused_10:6;
    vuint32 RXOVFIS:1;
    vuint32 _unused_17:7;
    vuint32 RXOIE:1;
    vuint32 _unused_25:7;
  } B;
} EMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_tag;

typedef union EMAC_MTL_RXQ0_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RTCf:2;
    vuint32 _unused_2:1;
    vuint32 FUP:1;
    vuint32 FEP:1;
    vuint32 RSF:1;
    vuint32 DIS_TCP_EF:1;
    vuint32 EHFC:1;
    vuint32 RFA:4;
    vuint32 _unused_12:2;
    vuint32 RFD:4;
    vuint32 _unused_18:2;
    vuint32 RQS:5;
    vuint32 _unused_25:7;
  } B;
} EMAC_MTL_RXQ0_OPERATION_MODE_tag;

typedef union EMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 OVFPKTCNT:11;
    vuint32 OVFCNTOVF:1;
    vuint32 _unused_12:4;
    vuint32 MISPKTCNT:11;
    vuint32 MISCNTOVF:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_tag;

typedef union EMAC_MTL_RXQ0_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RWCSTS:1;
    vuint32 RRCSTS:2;
    vuint32 _unused_3:1;
    vuint32 RXQSTS:2;
    vuint32 _unused_6:10;
    vuint32 PRXQ:14;
    vuint32 _unused_30:2;
  } B;
} EMAC_MTL_RXQ0_DEBUG_tag;

typedef union EMAC_MTL_RXQ0_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ_WEGT:3;
    vuint32 RXQ_FRM_ARBIT:1;
    vuint32 _unused_4:28;
  } B;
} EMAC_MTL_RXQ0_CONTROL_tag;

typedef union EMAC_MTL_TXQ1_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FTQ:1;
    vuint32 TSF:1;
    vuint32 TXQEN:2;
    vuint32 TTC:3;
    vuint32 _unused_7:9;
    vuint32 TQS:5;
    vuint32 _unused_21:11;
  } B;
} EMAC_MTL_TXQ1_OPERATION_MODE_tag;

typedef union EMAC_MTL_TXQ1_UNDERFLOW_union_tag {
  vuint32 R;
  struct {
    vuint32 UFFRMCNT:11;
    vuint32 UFCNTOVF:1;
    vuint32 _unused_12:20;
  } B;
} EMAC_MTL_TXQ1_UNDERFLOW_tag;

typedef union EMAC_MTL_TXQ1_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 TXQPAUSED:1;
    vuint32 TRCSTS:2;
    vuint32 TWCSTS:1;
    vuint32 TXQSTS:1;
    vuint32 TXSTSFSTS:1;
    vuint32 _unused_6:10;
    vuint32 PTXQ:3;
    vuint32 _unused_19:1;
    vuint32 STXSTSF:3;
    vuint32 _unused_23:9;
  } B;
} EMAC_MTL_TXQ1_DEBUG_tag;

typedef union EMAC_MTL_TXQ1_ETS_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 AVALG:1;
    vuint32 CC:1;
    vuint32 SLC:3;
    vuint32 _unused_7:25;
  } B;
} EMAC_MTL_TXQ1_ETS_CONTROL_tag;

typedef union EMAC_MTL_TXQ1_ETS_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ABS:24;
    vuint32 _unused_24:8;
  } B;
} EMAC_MTL_TXQ1_ETS_STATUS_tag;

typedef union EMAC_MTL_TXQ1_QUANTUM_WEIGHT_union_tag {
  vuint32 R;
  struct {
    vuint32 ISCQW:21;
    vuint32 _unused_21:11;
  } B;
} EMAC_MTL_TXQ1_QUANTUM_WEIGHT_tag;

typedef union EMAC_MTL_TXQ1_SENDSLOPECREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 SSC:14;
    vuint32 _unused_14:18;
  } B;
} EMAC_MTL_TXQ1_SENDSLOPECREDIT_tag;

typedef union EMAC_MTL_TXQ1_HICREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 HC:29;
    vuint32 _unused_29:3;
  } B;
} EMAC_MTL_TXQ1_HICREDIT_tag;

typedef union EMAC_MTL_TXQ1_LOCREDIT_union_tag {
  vuint32 R;
  struct {
    vuint32 LC:29;
    vuint32 _unused_29:3;
  } B;
} EMAC_MTL_TXQ1_LOCREDIT_tag;

typedef union EMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TXUNFIS:1;
    vuint32 ABPSIS:1;
    vuint32 _unused_2:6;
    vuint32 TXUIE:1;
    vuint32 ABPSIE:1;
    vuint32 _unused_10:6;
    vuint32 RXOVFIS:1;
    vuint32 _unused_17:7;
    vuint32 RXOIE:1;
    vuint32 _unused_25:7;
  } B;
} EMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_tag;

typedef union EMAC_MTL_RXQ1_OPERATION_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 RTCf:2;
    vuint32 _unused_2:1;
    vuint32 FUP:1;
    vuint32 FEP:1;
    vuint32 RSF:1;
    vuint32 DIS_TCP_EF:1;
    vuint32 EHFC:1;
    vuint32 RFA:4;
    vuint32 _unused_12:2;
    vuint32 RFD:4;
    vuint32 _unused_18:2;
    vuint32 RQS:5;
    vuint32 _unused_25:7;
  } B;
} EMAC_MTL_RXQ1_OPERATION_MODE_tag;

typedef union EMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 OVFPKTCNT:11;
    vuint32 OVFCNTOVF:1;
    vuint32 _unused_12:4;
    vuint32 MISPKTCNT:11;
    vuint32 MISCNTOVF:1;
    vuint32 _unused_28:4;
  } B;
} EMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_tag;

typedef union EMAC_MTL_RXQ1_DEBUG_union_tag {
  vuint32 R;
  struct {
    vuint32 RWCSTS:1;
    vuint32 RRCSTS:2;
    vuint32 _unused_3:1;
    vuint32 RXQSTS:2;
    vuint32 _unused_6:10;
    vuint32 PRXQ:14;
    vuint32 _unused_30:2;
  } B;
} EMAC_MTL_RXQ1_DEBUG_tag;

typedef union EMAC_MTL_RXQ1_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 RXQ_WEGT:3;
    vuint32 RXQ_FRM_ARBIT:1;
    vuint32 _unused_4:28;
  } B;
} EMAC_MTL_RXQ1_CONTROL_tag;

typedef union EMAC_DMA_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 SWR:1;
    vuint32 DA:1;
    vuint32 TAA:3;
    vuint32 _unused_5:3;
    vuint32 _unused_8:1;
    vuint32 ARBC:1;
    vuint32 _unused_10:1;
    vuint32 TXPR:1;
    vuint32 PR:3;
    vuint32 _unused_15:1;
    vuint32 INTMf:2;
    vuint32 _unused_18:14;
  } B;
} EMAC_DMA_MODE_tag;

typedef union EMAC_DMA_SYSBUS_MODE_union_tag {
  vuint32 R;
  struct {
    vuint32 FB:1;
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 _unused_3:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 _unused_6:1;
    vuint32 _unused_7:1;
    vuint32 _unused_8:2;
    vuint32 _unused_10:1;
    vuint32 _unused_11:1;
    vuint32 AAL:1;
    vuint32 _unused_13:1;
    vuint32 MB:1;
    vuint32 RB:1;
    vuint32 _unused_16:2;
    vuint32 _unused_18:6;
    vuint32 _unused_24:2;
    vuint32 _unused_26:4;
    vuint32 _unused_30:1;
    vuint32 _unused_31:1;
  } B;
} EMAC_DMA_SYSBUS_MODE_tag;

typedef union EMAC_DMA_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 DC0IS:1;
    vuint32 DC1IS:1;
    vuint32 _unused_2:1;
    vuint32 _unused_3:1;
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 _unused_6:1;
    vuint32 _unused_7:1;
    vuint32 _unused_8:8;
    vuint32 MTLIS:1;
    vuint32 MACIS:1;
    vuint32 _unused_18:14;
  } B;
} EMAC_DMA_INTERRUPT_STATUS_tag;

typedef union EMAC_DMA_DEBUG_STATUS0_union_tag {
  vuint32 R;
  struct {
    vuint32 AXWHSTS:1;
    vuint32 _unused_1:1;
    vuint32 _unused_2:6;
    vuint32 RPS0:4;
    vuint32 TPS0:4;
    vuint32 RPS1:4;
    vuint32 TPS1:4;
    vuint32 _unused_24:4;
    vuint32 _unused_28:4;
  } B;
} EMAC_DMA_DEBUG_STATUS0_tag;

typedef union EMAC_DMA_TBS_CTRL_union_tag {
  vuint32 R;
  struct {
    vuint32 FTOV:1;
    vuint32 _unused_1:3;
    vuint32 FGOS:3;
    vuint32 _unused_7:1;
    vuint32 FTOS:24;
  } B;
} EMAC_DMA_TBS_CTRL_tag;

typedef union EMAC_DMA_SAFETY_INTERRUPT_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 DECIS:1;
    vuint32 DEUIS:1;
    vuint32 _unused_2:26;
    vuint32 MSCIS:1;
    vuint32 MSUIS:1;
    vuint32 _unused_30:1;
    vuint32 MCSIS:1;
  } B;
} EMAC_DMA_SAFETY_INTERRUPT_STATUS_tag;

typedef union EMAC_DMA_CH0_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:14;
    vuint32 _unused_14:2;
    vuint32 PBLX8:1;
    vuint32 _unused_17:1;
    vuint32 DSL:3;
    vuint32 _unused_21:3;
    vuint32 _unused_24:1;
    vuint32 _unused_25:7;
  } B;
} EMAC_DMA_CH0_CONTROL_tag;

typedef union EMAC_DMA_CH0_TX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 ST:1;
    vuint32 TCW:3;
    vuint32 OSF:1;
    vuint32 _unused_5:7;
    vuint32 _unused_12:1;
    vuint32 _unused_13:2;
    vuint32 _unused_15:1;
    vuint32 TXPBL:6;
    vuint32 ETIC:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:4;
    vuint32 EDSE:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_DMA_CH0_TX_CONTROL_tag;

typedef union EMAC_DMA_CH0_RX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SR:1;
    vuint32 RBSZ_X_0:2;
    vuint32 RBSZ_13_Y:12;
    vuint32 _unused_15:1;
    vuint32 RXPBL:6;
    vuint32 ERIC:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:4;
    vuint32 _unused_28:3;
    vuint32 RPF:1;
  } B;
} EMAC_DMA_CH0_RX_CONTROL_tag;

typedef union EMAC_DMA_CH0_TXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 TDESLA:30;
  } B;
} EMAC_DMA_CH0_TXDESC_LIST_ADDRESS_tag;

typedef union EMAC_DMA_CH0_RXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 RDESLA:30;
  } B;
} EMAC_DMA_CH0_RXDESC_LIST_ADDRESS_tag;

typedef union EMAC_DMA_CH0_TXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 TDTP:30;
  } B;
} EMAC_DMA_CH0_TXDESC_TAIL_POINTER_tag;

typedef union EMAC_DMA_CH0_RXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 RDTP:30;
  } B;
} EMAC_DMA_CH0_RXDESC_TAIL_POINTER_tag;

typedef union EMAC_DMA_CH0_TXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 TDRL:10;
    vuint32 _unused_10:22;
  } B;
} EMAC_DMA_CH0_TXDESC_RING_LENGTH_tag;

typedef union EMAC_DMA_CH0_RXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 RDRL:10;
    vuint32 _unused_10:22;
  } B;
} EMAC_DMA_CH0_RXDESC_RING_LENGTH_tag;

typedef union EMAC_DMA_CH0_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TIE:1;
    vuint32 TXSE:1;
    vuint32 TBUE:1;
    vuint32 _unused_3:3;
    vuint32 RIE:1;
    vuint32 RBUE:1;
    vuint32 RSE:1;
    vuint32 RWTE:1;
    vuint32 ETIE:1;
    vuint32 ERIE:1;
    vuint32 FBEE:1;
    vuint32 CDEE:1;
    vuint32 AIE:1;
    vuint32 NIE:1;
    vuint32 _unused_16:16;
  } B;
} EMAC_DMA_CH0_INTERRUPT_ENABLE_tag;

typedef union EMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 RWT:8;
    vuint32 _unused_8:8;
    vuint32 RWTU:2;
    vuint32 _unused_18:14;
  } B;
} EMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_tag;

typedef union EMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ESC:1;
    vuint32 ASC:1;
    vuint32 _unused_2:2;
    vuint32 SIV:12;
    vuint32 RSN:4;
    vuint32 _unused_20:12;
  } B;
} EMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_tag;

typedef union EMAC_DMA_CH0_CURRENT_APP_TXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTDESAPTR:32;
  } B;
} EMAC_DMA_CH0_CURRENT_APP_TXDESC_tag;

typedef union EMAC_DMA_CH0_CURRENT_APP_RXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRDESAPTR:32;
  } B;
} EMAC_DMA_CH0_CURRENT_APP_RXDESC_tag;

typedef union EMAC_DMA_CH0_CURRENT_APP_TXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTBUFAPTR:32;
  } B;
} EMAC_DMA_CH0_CURRENT_APP_TXBUFFER_tag;

typedef union EMAC_DMA_CH0_CURRENT_APP_RXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRBUFAPTR:32;
  } B;
} EMAC_DMA_CH0_CURRENT_APP_RXBUFFER_tag;

typedef union EMAC_DMA_CH0_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TI:1;
    vuint32 TPS:1;
    vuint32 TBU:1;
    vuint32 _unused_3:3;
    vuint32 RI:1;
    vuint32 RBU:1;
    vuint32 RPS:1;
    vuint32 RWT:1;
    vuint32 ETI:1;
    vuint32 ERI:1;
    vuint32 FBE:1;
    vuint32 CDE:1;
    vuint32 AIS:1;
    vuint32 NIS:1;
    vuint32 TEB:3;
    vuint32 REB:3;
    vuint32 _unused_22:10;
  } B;
} EMAC_DMA_CH0_STATUS_tag;

typedef union EMAC_DMA_CH0_MISS_FRAME_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 MFC:11;
    vuint32 _unused_11:4;
    vuint32 MFCO:1;
    vuint32 _unused_16:16;
  } B;
} EMAC_DMA_CH0_MISS_FRAME_CNT_tag;

typedef union EMAC_DMA_CH0_RXP_ACCEPT_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAC:31;
    vuint32 RXPACOF:1;
  } B;
} EMAC_DMA_CH0_RXP_ACCEPT_CNT_tag;

typedef union EMAC_DMA_CH0_RX_ERI_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 ECNT:12;
    vuint32 _unused_12:20;
  } B;
} EMAC_DMA_CH0_RX_ERI_CNT_tag;

typedef union EMAC_DMA_CH1_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:14;
    vuint32 _unused_14:2;
    vuint32 PBLX8:1;
    vuint32 _unused_17:1;
    vuint32 DSL:3;
    vuint32 _unused_21:3;
    vuint32 _unused_24:1;
    vuint32 _unused_25:7;
  } B;
} EMAC_DMA_CH1_CONTROL_tag;

typedef union EMAC_DMA_CH1_TX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 ST:1;
    vuint32 TCW:3;
    vuint32 OSF:1;
    vuint32 _unused_5:7;
    vuint32 _unused_12:1;
    vuint32 _unused_13:2;
    vuint32 _unused_15:1;
    vuint32 TXPBL:6;
    vuint32 ETIC:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:4;
    vuint32 EDSE:1;
    vuint32 _unused_29:3;
  } B;
} EMAC_DMA_CH1_TX_CONTROL_tag;

typedef union EMAC_DMA_CH1_RX_CONTROL_union_tag {
  vuint32 R;
  struct {
    vuint32 SR:1;
    vuint32 RBSZ_X_0:2;
    vuint32 RBSZ_13_Y:12;
    vuint32 _unused_15:1;
    vuint32 RXPBL:6;
    vuint32 ERIC:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:4;
    vuint32 _unused_28:3;
    vuint32 RPF:1;
  } B;
} EMAC_DMA_CH1_RX_CONTROL_tag;

typedef union EMAC_DMA_CH1_TXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 TDESLA:30;
  } B;
} EMAC_DMA_CH1_TXDESC_LIST_ADDRESS_tag;

typedef union EMAC_DMA_CH1_RXDESC_LIST_ADDRESS_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 RDESLA:30;
  } B;
} EMAC_DMA_CH1_RXDESC_LIST_ADDRESS_tag;

typedef union EMAC_DMA_CH1_TXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 TDTP:30;
  } B;
} EMAC_DMA_CH1_TXDESC_TAIL_POINTER_tag;

typedef union EMAC_DMA_CH1_RXDESC_TAIL_POINTER_union_tag {
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 RDTP:30;
  } B;
} EMAC_DMA_CH1_RXDESC_TAIL_POINTER_tag;

typedef union EMAC_DMA_CH1_TXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 TDRL:10;
    vuint32 _unused_10:22;
  } B;
} EMAC_DMA_CH1_TXDESC_RING_LENGTH_tag;

typedef union EMAC_DMA_CH1_RXDESC_RING_LENGTH_union_tag {
  vuint32 R;
  struct {
    vuint32 RDRL:10;
    vuint32 _unused_10:22;
  } B;
} EMAC_DMA_CH1_RXDESC_RING_LENGTH_tag;

typedef union EMAC_DMA_CH1_INTERRUPT_ENABLE_union_tag {
  vuint32 R;
  struct {
    vuint32 TIE:1;
    vuint32 TXSE:1;
    vuint32 TBUE:1;
    vuint32 _unused_3:3;
    vuint32 RIE:1;
    vuint32 RBUE:1;
    vuint32 RSE:1;
    vuint32 RWTE:1;
    vuint32 ETIE:1;
    vuint32 ERIE:1;
    vuint32 FBEE:1;
    vuint32 CDEE:1;
    vuint32 AIE:1;
    vuint32 NIE:1;
    vuint32 _unused_16:16;
  } B;
} EMAC_DMA_CH1_INTERRUPT_ENABLE_tag;

typedef union EMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_union_tag {
  vuint32 R;
  struct {
    vuint32 RWT:8;
    vuint32 _unused_8:8;
    vuint32 RWTU:2;
    vuint32 _unused_18:14;
  } B;
} EMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_tag;

typedef union EMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 ESC:1;
    vuint32 ASC:1;
    vuint32 _unused_2:2;
    vuint32 SIV:12;
    vuint32 RSN:4;
    vuint32 _unused_20:12;
  } B;
} EMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_tag;

typedef union EMAC_DMA_CH1_CURRENT_APP_TXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTDESAPTR:32;
  } B;
} EMAC_DMA_CH1_CURRENT_APP_TXDESC_tag;

typedef union EMAC_DMA_CH1_CURRENT_APP_RXDESC_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRDESAPTR:32;
  } B;
} EMAC_DMA_CH1_CURRENT_APP_RXDESC_tag;

typedef union EMAC_DMA_CH1_CURRENT_APP_TXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURTBUFAPTR:32;
  } B;
} EMAC_DMA_CH1_CURRENT_APP_TXBUFFER_tag;

typedef union EMAC_DMA_CH1_CURRENT_APP_RXBUFFER_union_tag {
  vuint32 R;
  struct {
    vuint32 CURRBUFAPTR:32;
  } B;
} EMAC_DMA_CH1_CURRENT_APP_RXBUFFER_tag;

typedef union EMAC_DMA_CH1_STATUS_union_tag {
  vuint32 R;
  struct {
    vuint32 TI:1;
    vuint32 TPS:1;
    vuint32 TBU:1;
    vuint32 _unused_3:3;
    vuint32 RI:1;
    vuint32 RBU:1;
    vuint32 RPS:1;
    vuint32 RWT:1;
    vuint32 ETI:1;
    vuint32 ERI:1;
    vuint32 FBE:1;
    vuint32 CDE:1;
    vuint32 AIS:1;
    vuint32 NIS:1;
    vuint32 TEB:3;
    vuint32 REB:3;
    vuint32 _unused_22:10;
  } B;
} EMAC_DMA_CH1_STATUS_tag;

typedef union EMAC_DMA_CH1_MISS_FRAME_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 MFC:11;
    vuint32 _unused_11:4;
    vuint32 MFCO:1;
    vuint32 _unused_16:16;
  } B;
} EMAC_DMA_CH1_MISS_FRAME_CNT_tag;

typedef union EMAC_DMA_CH1_RXP_ACCEPT_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 RXPAC:31;
    vuint32 RXPACOF:1;
  } B;
} EMAC_DMA_CH1_RXP_ACCEPT_CNT_tag;

typedef union EMAC_DMA_CH1_RX_ERI_CNT_union_tag {
  vuint32 R;
  struct {
    vuint32 ECNT:12;
    vuint32 _unused_12:20;
  } B;
} EMAC_DMA_CH1_RX_ERI_CNT_tag;

struct EMAC_tag {
  EMAC_MAC_CONFIGURATION_tag MAC_CONFIGURATION;
  EMAC_MAC_EXT_CONFIGURATION_tag MAC_EXT_CONFIGURATION;
  EMAC_MAC_PACKET_FILTER_tag MAC_PACKET_FILTER;
  EMAC_MAC_WATCHDOG_TIMEOUT_tag MAC_WATCHDOG_TIMEOUT;
  EMAC_MAC_HASH_TABLE_REG0_tag MAC_HASH_TABLE_REG0;
  EMAC_MAC_HASH_TABLE_REG1_tag MAC_HASH_TABLE_REG1;
  uint8 EMAC_reserved0[56];
  EMAC_MAC_VLAN_TAG_CTRL_tag MAC_VLAN_TAG_CTRL;
  EMAC_MAC_VLAN_TAG_DATA_tag MAC_VLAN_TAG_DATA;
  EMAC_MAC_VLAN_HASH_TABLE_tag MAC_VLAN_HASH_TABLE;
  uint8 EMAC_reserved1[4];
  EMAC_MAC_VLAN_INCL_tag MAC_VLAN_INCL;
  EMAC_MAC_INNER_VLAN_INCL_tag MAC_INNER_VLAN_INCL;
  uint8 EMAC_reserved2[8];
  EMAC_MAC_Q0_TX_FLOW_CTRL_tag MAC_Q0_TX_FLOW_CTRL;
  uint8 EMAC_reserved3[28];
  EMAC_MAC_RX_FLOW_CTRL_tag MAC_RX_FLOW_CTRL;
  EMAC_MAC_RXQ_CTRL4_tag MAC_RXQ_CTRL4;
  uint8 EMAC_reserved4[8];
  EMAC_MAC_RXQ_CTRL0_tag MAC_RXQ_CTRL0;
  EMAC_MAC_RXQ_CTRL1_tag MAC_RXQ_CTRL1;
  EMAC_MAC_RXQ_CTRL2_tag MAC_RXQ_CTRL2;
  uint8 EMAC_reserved5[4];
  EMAC_MAC_INTERRUPT_STATUS_tag MAC_INTERRUPT_STATUS;
  EMAC_MAC_INTERRUPT_ENABLE_tag MAC_INTERRUPT_ENABLE;
  EMAC_MAC_RX_TX_STATUS_tag MAC_RX_TX_STATUS;
  uint8 EMAC_reserved6[84];
  EMAC_MAC_VERSION_tag MAC_VERSION;
  EMAC_MAC_DEBUG_tag MAC_DEBUG;
  uint8 EMAC_reserved7[4];
  EMAC_MAC_HW_FEATURE0_tag MAC_HW_FEATURE0;
  EMAC_MAC_HW_FEATURE1_tag MAC_HW_FEATURE1;
  EMAC_MAC_HW_FEATURE2_tag MAC_HW_FEATURE2;
  EMAC_MAC_HW_FEATURE3_tag MAC_HW_FEATURE3;
  uint8 EMAC_reserved8[20];
  EMAC_MAC_DPP_FSM_INTERRUPT_STATUS_tag MAC_DPP_FSM_INTERRUPT_STATUS;
  uint8 EMAC_reserved9[4];
  EMAC_MAC_FSM_CONTROL_tag MAC_FSM_CONTROL;
  EMAC_MAC_FSM_ACT_TIMER_tag MAC_FSM_ACT_TIMER;
  EMAC_SCS_REG1_tag SCS_REG1;
  uint8 EMAC_reserved10[172];
  EMAC_MAC_MDIO_ADDRESS_tag MAC_MDIO_ADDRESS;
  EMAC_MAC_MDIO_DATA_tag MAC_MDIO_DATA;
  uint8 EMAC_reserved11[40];
  EMAC_MAC_CSR_SW_CTRL_tag MAC_CSR_SW_CTRL;
  EMAC_MAC_FPE_CTRL_STS_tag MAC_FPE_CTRL_STS;
  uint8 EMAC_reserved12[8];
  EMAC_MAC_PRESN_TIME_NS_tag MAC_PRESN_TIME_NS;
  EMAC_MAC_PRESN_TIME_UPDT_tag MAC_PRESN_TIME_UPDT;
  uint8 EMAC_reserved13[184];
  EMAC_MAC_ADDRESS0_HIGH_tag MAC_ADDRESS0_HIGH;
  EMAC_MAC_ADDRESS0_LOW_tag MAC_ADDRESS0_LOW;
  EMAC_MAC_ADDRESS1_HIGH_tag MAC_ADDRESS1_HIGH;
  EMAC_MAC_ADDRESS1_LOW_tag MAC_ADDRESS1_LOW;
  EMAC_MAC_ADDRESS2_HIGH_tag MAC_ADDRESS2_HIGH;
  EMAC_MAC_ADDRESS2_LOW_tag MAC_ADDRESS2_LOW;
  uint8 EMAC_reserved14[1000];
  EMAC_MMC_CONTROL_tag MMC_CONTROL;
  EMAC_MMC_RX_INTERRUPT_tag MMC_RX_INTERRUPT;
  EMAC_MMC_TX_INTERRUPT_tag MMC_TX_INTERRUPT;
  EMAC_MMC_RX_INTERRUPT_MASK_tag MMC_RX_INTERRUPT_MASK;
  EMAC_MMC_TX_INTERRUPT_MASK_tag MMC_TX_INTERRUPT_MASK;
  EMAC_TX_OCTET_COUNT_GOOD_BAD_tag TX_OCTET_COUNT_GOOD_BAD;
  EMAC_TX_PACKET_COUNT_GOOD_BAD_tag TX_PACKET_COUNT_GOOD_BAD;
  EMAC_TX_BROADCAST_PACKETS_GOOD_tag TX_BROADCAST_PACKETS_GOOD;
  EMAC_TX_MULTICAST_PACKETS_GOOD_tag TX_MULTICAST_PACKETS_GOOD;
  EMAC_TX_64OCTETS_PACKETS_GOOD_BAD_tag TX_64OCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_65TO127OCTETS_PACKETS_GOOD_BAD_tag TX_65TO127OCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_128TO255OCTETS_PACKETS_GOOD_BAD_tag TX_128TO255OCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_256TO511OCTETS_PACKETS_GOOD_BAD_tag TX_256TO511OCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag TX_512TO1023OCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag TX_1024TOMAXOCTETS_PACKETS_GOOD_BAD;
  EMAC_TX_UNICAST_PACKETS_GOOD_BAD_tag TX_UNICAST_PACKETS_GOOD_BAD;
  EMAC_TX_MULTICAST_PACKETS_GOOD_BAD_tag TX_MULTICAST_PACKETS_GOOD_BAD;
  EMAC_TX_BROADCAST_PACKETS_GOOD_BAD_tag TX_BROADCAST_PACKETS_GOOD_BAD;
  EMAC_TX_UNDERFLOW_ERROR_PACKETS_tag TX_UNDERFLOW_ERROR_PACKETS;
  EMAC_TX_SINGLE_COLLISION_GOOD_PACKETS_tag TX_SINGLE_COLLISION_GOOD_PACKETS;
  EMAC_TX_MULTIPLE_COLLISION_GOOD_PACKETS_tag TX_MULTIPLE_COLLISION_GOOD_PACKETS;
  EMAC_TX_DEFERRED_PACKETS_tag TX_DEFERRED_PACKETS;
  EMAC_TX_LATE_COLLISION_PACKETS_tag TX_LATE_COLLISION_PACKETS;
  EMAC_TX_EXCESSIVE_COLLISION_PACKETS_tag TX_EXCESSIVE_COLLISION_PACKETS;
  EMAC_TX_CARRIER_ERROR_PACKETS_tag TX_CARRIER_ERROR_PACKETS;
  EMAC_TX_OCTET_COUNT_GOOD_tag TX_OCTET_COUNT_GOOD;
  EMAC_TX_PACKET_COUNT_GOOD_tag TX_PACKET_COUNT_GOOD;
  EMAC_TX_EXCESSIVE_DEFERRAL_ERROR_tag TX_EXCESSIVE_DEFERRAL_ERROR;
  EMAC_TX_PAUSE_PACKETS_tag TX_PAUSE_PACKETS;
  EMAC_TX_VLAN_PACKETS_GOOD_tag TX_VLAN_PACKETS_GOOD;
  EMAC_TX_OSIZE_PACKETS_GOOD_tag TX_OSIZE_PACKETS_GOOD;
  uint8 EMAC_reserved15[4];
  EMAC_RX_PACKETS_COUNT_GOOD_BAD_tag RX_PACKETS_COUNT_GOOD_BAD;
  EMAC_RX_OCTET_COUNT_GOOD_BAD_tag RX_OCTET_COUNT_GOOD_BAD;
  EMAC_RX_OCTET_COUNT_GOOD_tag RX_OCTET_COUNT_GOOD;
  EMAC_RX_BROADCAST_PACKETS_GOOD_tag RX_BROADCAST_PACKETS_GOOD;
  EMAC_RX_MULTICAST_PACKETS_GOOD_tag RX_MULTICAST_PACKETS_GOOD;
  EMAC_RX_CRC_ERROR_PACKETS_tag RX_CRC_ERROR_PACKETS;
  EMAC_RX_ALIGNMENT_ERROR_PACKETS_tag RX_ALIGNMENT_ERROR_PACKETS;
  EMAC_RX_RUNT_ERROR_PACKETS_tag RX_RUNT_ERROR_PACKETS;
  EMAC_RX_JABBER_ERROR_PACKETS_tag RX_JABBER_ERROR_PACKETS;
  EMAC_RX_UNDERSIZE_PACKETS_GOOD_tag RX_UNDERSIZE_PACKETS_GOOD;
  EMAC_RX_OVERSIZE_PACKETS_GOOD_tag RX_OVERSIZE_PACKETS_GOOD;
  EMAC_RX_64OCTETS_PACKETS_GOOD_BAD_tag RX_64OCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_65TO127OCTETS_PACKETS_GOOD_BAD_tag RX_65TO127OCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_128TO255OCTETS_PACKETS_GOOD_BAD_tag RX_128TO255OCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_256TO511OCTETS_PACKETS_GOOD_BAD_tag RX_256TO511OCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_512TO1023OCTETS_PACKETS_GOOD_BAD_tag RX_512TO1023OCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD_tag RX_1024TOMAXOCTETS_PACKETS_GOOD_BAD;
  EMAC_RX_UNICAST_PACKETS_GOOD_tag RX_UNICAST_PACKETS_GOOD;
  EMAC_RX_LENGTH_ERROR_PACKETS_tag RX_LENGTH_ERROR_PACKETS;
  EMAC_RX_OUT_OF_RANGE_TYPE_PACKETS_tag RX_OUT_OF_RANGE_TYPE_PACKETS;
  EMAC_RX_PAUSE_PACKETS_tag RX_PAUSE_PACKETS;
  EMAC_RX_FIFO_OVERFLOW_PACKETS_tag RX_FIFO_OVERFLOW_PACKETS;
  EMAC_RX_VLAN_PACKETS_GOOD_BAD_tag RX_VLAN_PACKETS_GOOD_BAD;
  EMAC_RX_WATCHDOG_ERROR_PACKETS_tag RX_WATCHDOG_ERROR_PACKETS;
  EMAC_RX_RECEIVE_ERROR_PACKETS_tag RX_RECEIVE_ERROR_PACKETS;
  EMAC_RX_CONTROL_PACKETS_GOOD_tag RX_CONTROL_PACKETS_GOOD;
  uint8 EMAC_reserved16[184];
  EMAC_MMC_FPE_TX_INTERRUPT_tag MMC_FPE_TX_INTERRUPT;
  EMAC_MMC_FPE_TX_INTERRUPT_MASK_tag MMC_FPE_TX_INTERRUPT_MASK;
  EMAC_MMC_TX_FPE_FRAGMENT_CNTR_tag MMC_TX_FPE_FRAGMENT_CNTR;
  EMAC_MMC_TX_HOLD_REQ_CNTR_tag MMC_TX_HOLD_REQ_CNTR;
  uint8 EMAC_reserved17[16];
  EMAC_MMC_FPE_RX_INTERRUPT_tag MMC_FPE_RX_INTERRUPT;
  EMAC_MMC_FPE_RX_INTERRUPT_MASK_tag MMC_FPE_RX_INTERRUPT_MASK;
  EMAC_MMC_RX_PACKET_ASSEMBLY_ERR_CNTR_tag MMC_RX_PACKET_ASSEMBLY_ERR_CNTR;
  EMAC_MMC_RX_PACKET_SMD_ERR_CNTR_tag MMC_RX_PACKET_SMD_ERR_CNTR;
  EMAC_MMC_RX_PACKET_ASSEMBLY_OK_CNTR_tag MMC_RX_PACKET_ASSEMBLY_OK_CNTR;
  EMAC_MMC_RX_FPE_FRAGMENT_CNTR_tag MMC_RX_FPE_FRAGMENT_CNTR;
  uint8 EMAC_reserved18[40];
  EMAC_MAC_L3_L4_CONTROL0_tag MAC_L3_L4_CONTROL0;
  EMAC_MAC_LAYER4_ADDRESS0_tag MAC_LAYER4_ADDRESS0;
  uint8 EMAC_reserved19[8];
  EMAC_MAC_LAYER3_ADDR0_REG0_tag MAC_LAYER3_ADDR0_REG0;
  EMAC_MAC_LAYER3_ADDR1_REG0_tag MAC_LAYER3_ADDR1_REG0;
  EMAC_MAC_LAYER3_ADDR2_REG0_tag MAC_LAYER3_ADDR2_REG0;
  EMAC_MAC_LAYER3_ADDR3_REG0_tag MAC_LAYER3_ADDR3_REG0;
  uint8 EMAC_reserved20[16];
  EMAC_MAC_L3_L4_CONTROL1_tag MAC_L3_L4_CONTROL1;
  EMAC_MAC_LAYER4_ADDRESS1_tag MAC_LAYER4_ADDRESS1;
  uint8 EMAC_reserved21[8];
  EMAC_MAC_LAYER3_ADDR0_REG1_tag MAC_LAYER3_ADDR0_REG1;
  EMAC_MAC_LAYER3_ADDR1_REG1_tag MAC_LAYER3_ADDR1_REG1;
  EMAC_MAC_LAYER3_ADDR2_REG1_tag MAC_LAYER3_ADDR2_REG1;
  EMAC_MAC_LAYER3_ADDR3_REG1_tag MAC_LAYER3_ADDR3_REG1;
  uint8 EMAC_reserved22[16];
  EMAC_MAC_L3_L4_CONTROL2_tag MAC_L3_L4_CONTROL2;
  EMAC_MAC_LAYER4_ADDRESS2_tag MAC_LAYER4_ADDRESS2;
  uint8 EMAC_reserved23[8];
  EMAC_MAC_LAYER3_ADDR0_REG2_tag MAC_LAYER3_ADDR0_REG2;
  EMAC_MAC_LAYER3_ADDR1_REG2_tag MAC_LAYER3_ADDR1_REG2;
  EMAC_MAC_LAYER3_ADDR2_REG2_tag MAC_LAYER3_ADDR2_REG2;
  EMAC_MAC_LAYER3_ADDR3_REG2_tag MAC_LAYER3_ADDR3_REG2;
  uint8 EMAC_reserved24[16];
  EMAC_MAC_L3_L4_CONTROL3_tag MAC_L3_L4_CONTROL3;
  EMAC_MAC_LAYER4_ADDRESS3_tag MAC_LAYER4_ADDRESS3;
  uint8 EMAC_reserved25[8];
  EMAC_MAC_LAYER3_ADDR0_REG3_tag MAC_LAYER3_ADDR0_REG3;
  EMAC_MAC_LAYER3_ADDR1_REG3_tag MAC_LAYER3_ADDR1_REG3;
  EMAC_MAC_LAYER3_ADDR2_REG3_tag MAC_LAYER3_ADDR2_REG3;
  EMAC_MAC_LAYER3_ADDR3_REG3_tag MAC_LAYER3_ADDR3_REG3;
  uint8 EMAC_reserved26[336];
  EMAC_MAC_TIMESTAMP_CONTROL_tag MAC_TIMESTAMP_CONTROL;
  EMAC_MAC_SUB_SECOND_INCREMENT_tag MAC_SUB_SECOND_INCREMENT;
  EMAC_MAC_SYSTEM_TIME_SECONDS_tag MAC_SYSTEM_TIME_SECONDS;
  EMAC_MAC_SYSTEM_TIME_NANOSECONDS_tag MAC_SYSTEM_TIME_NANOSECONDS;
  EMAC_MAC_SYSTEM_TIME_SECONDS_UPDATE_tag MAC_SYSTEM_TIME_SECONDS_UPDATE;
  EMAC_MAC_SYSTEM_TIME_NANOSECONDS_UPDATE_tag MAC_SYSTEM_TIME_NANOSECONDS_UPDATE;
  EMAC_MAC_TIMESTAMP_ADDEND_tag MAC_TIMESTAMP_ADDEND;
  EMAC_MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS_tag MAC_SYSTEM_TIME_HIGHER_WORD_SECONDS;
  EMAC_MAC_TIMESTAMP_STATUS_tag MAC_TIMESTAMP_STATUS;
  uint8 EMAC_reserved27[12];
  EMAC_MAC_TX_TIMESTAMP_STATUS_NANOSECONDS_tag MAC_TX_TIMESTAMP_STATUS_NANOSECONDS;
  EMAC_MAC_TX_TIMESTAMP_STATUS_SECONDS_tag MAC_TX_TIMESTAMP_STATUS_SECONDS;
  uint8 EMAC_reserved28[24];
  EMAC_MAC_TIMESTAMP_INGRESS_ASYM_CORR_tag MAC_TIMESTAMP_INGRESS_ASYM_CORR;
  EMAC_MAC_TIMESTAMP_EGRESS_ASYM_CORR_tag MAC_TIMESTAMP_EGRESS_ASYM_CORR;
  EMAC_MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND_tag MAC_TIMESTAMP_INGRESS_CORR_NANOSECOND;
  EMAC_MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND_tag MAC_TIMESTAMP_EGRESS_CORR_NANOSECOND;
  EMAC_MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC_tag MAC_TIMESTAMP_INGRESS_CORR_SUBNANOSEC;
  EMAC_MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC_tag MAC_TIMESTAMP_EGRESS_CORR_SUBNANOSEC;
  EMAC_MAC_TIMESTAMP_INGRESS_LATENCY_tag MAC_TIMESTAMP_INGRESS_LATENCY;
  EMAC_MAC_TIMESTAMP_EGRESS_LATENCY_tag MAC_TIMESTAMP_EGRESS_LATENCY;
  EMAC_MAC_PPS_CONTROL_tag MAC_PPS_CONTROL;
  uint8 EMAC_reserved29[12];
  EMAC_MAC_PPS0_TARGET_TIME_SECONDS_tag MAC_PPS0_TARGET_TIME_SECONDS;
  EMAC_MAC_PPS0_TARGET_TIME_NANOSECONDS_tag MAC_PPS0_TARGET_TIME_NANOSECONDS;
  EMAC_MAC_PPS0_INTERVAL_tag MAC_PPS0_INTERVAL;
  EMAC_MAC_PPS0_WIDTH_tag MAC_PPS0_WIDTH;
  EMAC_MAC_PPS1_TARGET_TIME_SECONDS_tag MAC_PPS1_TARGET_TIME_SECONDS;
  EMAC_MAC_PPS1_TARGET_TIME_NANOSECONDS_tag MAC_PPS1_TARGET_TIME_NANOSECONDS;
  EMAC_MAC_PPS1_INTERVAL_tag MAC_PPS1_INTERVAL;
  EMAC_MAC_PPS1_WIDTH_tag MAC_PPS1_WIDTH;
  EMAC_MAC_PPS2_TARGET_TIME_SECONDS_tag MAC_PPS2_TARGET_TIME_SECONDS;
  EMAC_MAC_PPS2_TARGET_TIME_NANOSECONDS_tag MAC_PPS2_TARGET_TIME_NANOSECONDS;
  EMAC_MAC_PPS2_INTERVAL_tag MAC_PPS2_INTERVAL;
  EMAC_MAC_PPS2_WIDTH_tag MAC_PPS2_WIDTH;
  EMAC_MAC_PPS3_TARGET_TIME_SECONDS_tag MAC_PPS3_TARGET_TIME_SECONDS;
  EMAC_MAC_PPS3_TARGET_TIME_NANOSECONDS_tag MAC_PPS3_TARGET_TIME_NANOSECONDS;
  EMAC_MAC_PPS3_INTERVAL_tag MAC_PPS3_INTERVAL;
  EMAC_MAC_PPS3_WIDTH_tag MAC_PPS3_WIDTH;
  uint8 EMAC_reserved30[64];
  EMAC_MTL_OPERATION_MODE_tag MTL_OPERATION_MODE;
  uint8 EMAC_reserved31[4];
  EMAC_MTL_DBG_CTL_tag MTL_DBG_CTL;
  EMAC_MTL_DBG_STS_tag MTL_DBG_STS;
  EMAC_MTL_FIFO_DEBUG_DATA_tag MTL_FIFO_DEBUG_DATA;
  uint8 EMAC_reserved32[12];
  EMAC_MTL_INTERRUPT_STATUS_tag MTL_INTERRUPT_STATUS;
  uint8 EMAC_reserved33[12];
  EMAC_MTL_RXQ_DMA_MAP0_tag MTL_RXQ_DMA_MAP0;
  uint8 EMAC_reserved34[12];
  EMAC_MTL_TBS_CTRL_tag MTL_TBS_CTRL;
  uint8 EMAC_reserved35[12];
  EMAC_MTL_EST_CONTROL_tag MTL_EST_CONTROL;
  uint8 EMAC_reserved36[4];
  EMAC_MTL_EST_STATUS_tag MTL_EST_STATUS;
  uint8 EMAC_reserved37[4];
  EMAC_MTL_EST_SCH_ERROR_tag MTL_EST_SCH_ERROR;
  EMAC_MTL_EST_FRM_SIZE_ERROR_tag MTL_EST_FRM_SIZE_ERROR;
  EMAC_MTL_EST_FRM_SIZE_CAPTURE_tag MTL_EST_FRM_SIZE_CAPTURE;
  uint8 EMAC_reserved38[4];
  EMAC_MTL_EST_INTR_ENABLE_tag MTL_EST_INTR_ENABLE;
  uint8 EMAC_reserved39[12];
  EMAC_MTL_EST_GCL_CONTROL_tag MTL_EST_GCL_CONTROL;
  EMAC_MTL_EST_GCL_DATA_tag MTL_EST_GCL_DATA;
  uint8 EMAC_reserved40[8];
  EMAC_MTL_FPE_CTRL_STS_tag MTL_FPE_CTRL_STS;
  EMAC_MTL_FPE_ADVANCE_tag MTL_FPE_ADVANCE;
  uint8 EMAC_reserved41[8];
  EMAC_MTL_RXP_CONTROL_STATUS_tag MTL_RXP_CONTROL_STATUS;
  EMAC_MTL_RXP_INTERRUPT_CONTROL_STATUS_tag MTL_RXP_INTERRUPT_CONTROL_STATUS;
  EMAC_MTL_RXP_DROP_CNT_tag MTL_RXP_DROP_CNT;
  EMAC_MTL_RXP_ERROR_CNT_tag MTL_RXP_ERROR_CNT;
  EMAC_MTL_RXP_INDIRECT_ACC_CONTROL_STATUS_tag MTL_RXP_INDIRECT_ACC_CONTROL_STATUS;
  EMAC_MTL_RXP_INDIRECT_ACC_DATA_tag MTL_RXP_INDIRECT_ACC_DATA;
  uint8 EMAC_reserved42[8];
  EMAC_MTL_ECC_CONTROL_tag MTL_ECC_CONTROL;
  EMAC_MTL_SAFETY_INTERRUPT_STATUS_tag MTL_SAFETY_INTERRUPT_STATUS;
  EMAC_MTL_ECC_INTERRUPT_ENABLE_tag MTL_ECC_INTERRUPT_ENABLE;
  EMAC_MTL_ECC_INTERRUPT_STATUS_tag MTL_ECC_INTERRUPT_STATUS;
  EMAC_MTL_ECC_ERR_STS_RCTL_tag MTL_ECC_ERR_STS_RCTL;
  EMAC_MTL_ECC_ERR_ADDR_STATUS_tag MTL_ECC_ERR_ADDR_STATUS;
  EMAC_MTL_ECC_ERR_CNTR_STATUS_tag MTL_ECC_ERR_CNTR_STATUS;
  uint8 EMAC_reserved43[4];
  EMAC_MTL_DPP_CONTROL_tag MTL_DPP_CONTROL;
  uint8 EMAC_reserved44[28];
  EMAC_MTL_TXQ0_OPERATION_MODE_tag MTL_TXQ0_OPERATION_MODE;
  EMAC_MTL_TXQ0_UNDERFLOW_tag MTL_TXQ0_UNDERFLOW;
  EMAC_MTL_TXQ0_DEBUG_tag MTL_TXQ0_DEBUG;
  uint8 EMAC_reserved45[8];
  EMAC_MTL_TXQ0_ETS_STATUS_tag MTL_TXQ0_ETS_STATUS;
  EMAC_MTL_TXQ0_QUANTUM_WEIGHT_tag MTL_TXQ0_QUANTUM_WEIGHT;
  uint8 EMAC_reserved46[16];
  EMAC_MTL_Q0_INTERRUPT_CONTROL_STATUS_tag MTL_Q0_INTERRUPT_CONTROL_STATUS;
  EMAC_MTL_RXQ0_OPERATION_MODE_tag MTL_RXQ0_OPERATION_MODE;
  EMAC_MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT_tag MTL_RXQ0_MISSED_PACKET_OVERFLOW_CNT;
  EMAC_MTL_RXQ0_DEBUG_tag MTL_RXQ0_DEBUG;
  EMAC_MTL_RXQ0_CONTROL_tag MTL_RXQ0_CONTROL;
  EMAC_MTL_TXQ1_OPERATION_MODE_tag MTL_TXQ1_OPERATION_MODE;
  EMAC_MTL_TXQ1_UNDERFLOW_tag MTL_TXQ1_UNDERFLOW;
  EMAC_MTL_TXQ1_DEBUG_tag MTL_TXQ1_DEBUG;
  uint8 EMAC_reserved47[4];
  EMAC_MTL_TXQ1_ETS_CONTROL_tag MTL_TXQ1_ETS_CONTROL;
  EMAC_MTL_TXQ1_ETS_STATUS_tag MTL_TXQ1_ETS_STATUS;
  EMAC_MTL_TXQ1_QUANTUM_WEIGHT_tag MTL_TXQ1_QUANTUM_WEIGHT;
  EMAC_MTL_TXQ1_SENDSLOPECREDIT_tag MTL_TXQ1_SENDSLOPECREDIT;
  EMAC_MTL_TXQ1_HICREDIT_tag MTL_TXQ1_HICREDIT;
  EMAC_MTL_TXQ1_LOCREDIT_tag MTL_TXQ1_LOCREDIT;
  uint8 EMAC_reserved48[4];
  EMAC_MTL_Q1_INTERRUPT_CONTROL_STATUS_tag MTL_Q1_INTERRUPT_CONTROL_STATUS;
  EMAC_MTL_RXQ1_OPERATION_MODE_tag MTL_RXQ1_OPERATION_MODE;
  EMAC_MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT_tag MTL_RXQ1_MISSED_PACKET_OVERFLOW_CNT;
  EMAC_MTL_RXQ1_DEBUG_tag MTL_RXQ1_DEBUG;
  EMAC_MTL_RXQ1_CONTROL_tag MTL_RXQ1_CONTROL;
  uint8 EMAC_reserved49[640];
  EMAC_DMA_MODE_tag DMA_MODE;
  EMAC_DMA_SYSBUS_MODE_tag DMA_SYSBUS_MODE;
  EMAC_DMA_INTERRUPT_STATUS_tag DMA_INTERRUPT_STATUS;
  EMAC_DMA_DEBUG_STATUS0_tag DMA_DEBUG_STATUS0;
  uint8 EMAC_reserved50[64];
  EMAC_DMA_TBS_CTRL_tag DMA_TBS_CTRL;
  uint8 EMAC_reserved51[44];
  EMAC_DMA_SAFETY_INTERRUPT_STATUS_tag DMA_SAFETY_INTERRUPT_STATUS;
  uint8 EMAC_reserved52[124];
  EMAC_DMA_CH0_CONTROL_tag DMA_CH0_CONTROL;
  EMAC_DMA_CH0_TX_CONTROL_tag DMA_CH0_TX_CONTROL;
  EMAC_DMA_CH0_RX_CONTROL_tag DMA_CH0_RX_CONTROL;
  uint8 EMAC_reserved53[8];
  EMAC_DMA_CH0_TXDESC_LIST_ADDRESS_tag DMA_CH0_TXDESC_LIST_ADDRESS;
  uint8 EMAC_reserved54[4];
  EMAC_DMA_CH0_RXDESC_LIST_ADDRESS_tag DMA_CH0_RXDESC_LIST_ADDRESS;
  EMAC_DMA_CH0_TXDESC_TAIL_POINTER_tag DMA_CH0_TXDESC_TAIL_POINTER;
  uint8 EMAC_reserved55[4];
  EMAC_DMA_CH0_RXDESC_TAIL_POINTER_tag DMA_CH0_RXDESC_TAIL_POINTER;
  EMAC_DMA_CH0_TXDESC_RING_LENGTH_tag DMA_CH0_TXDESC_RING_LENGTH;
  EMAC_DMA_CH0_RXDESC_RING_LENGTH_tag DMA_CH0_RXDESC_RING_LENGTH;
  EMAC_DMA_CH0_INTERRUPT_ENABLE_tag DMA_CH0_INTERRUPT_ENABLE;
  EMAC_DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER_tag DMA_CH0_RX_INTERRUPT_WATCHDOG_TIMER;
  EMAC_DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS_tag DMA_CH0_SLOT_FUNCTION_CONTROL_STATUS;
  uint8 EMAC_reserved56[4];
  EMAC_DMA_CH0_CURRENT_APP_TXDESC_tag DMA_CH0_CURRENT_APP_TXDESC;
  uint8 EMAC_reserved57[4];
  EMAC_DMA_CH0_CURRENT_APP_RXDESC_tag DMA_CH0_CURRENT_APP_RXDESC;
  uint8 EMAC_reserved58[4];
  EMAC_DMA_CH0_CURRENT_APP_TXBUFFER_tag DMA_CH0_CURRENT_APP_TXBUFFER;
  uint8 EMAC_reserved59[4];
  EMAC_DMA_CH0_CURRENT_APP_RXBUFFER_tag DMA_CH0_CURRENT_APP_RXBUFFER;
  EMAC_DMA_CH0_STATUS_tag DMA_CH0_STATUS;
  EMAC_DMA_CH0_MISS_FRAME_CNT_tag DMA_CH0_MISS_FRAME_CNT;
  EMAC_DMA_CH0_RXP_ACCEPT_CNT_tag DMA_CH0_RXP_ACCEPT_CNT;
  EMAC_DMA_CH0_RX_ERI_CNT_tag DMA_CH0_RX_ERI_CNT;
  uint8 EMAC_reserved60[16];
  EMAC_DMA_CH1_CONTROL_tag DMA_CH1_CONTROL;
  EMAC_DMA_CH1_TX_CONTROL_tag DMA_CH1_TX_CONTROL;
  EMAC_DMA_CH1_RX_CONTROL_tag DMA_CH1_RX_CONTROL;
  uint8 EMAC_reserved61[8];
  EMAC_DMA_CH1_TXDESC_LIST_ADDRESS_tag DMA_CH1_TXDESC_LIST_ADDRESS;
  uint8 EMAC_reserved62[4];
  EMAC_DMA_CH1_RXDESC_LIST_ADDRESS_tag DMA_CH1_RXDESC_LIST_ADDRESS;
  EMAC_DMA_CH1_TXDESC_TAIL_POINTER_tag DMA_CH1_TXDESC_TAIL_POINTER;
  uint8 EMAC_reserved63[4];
  EMAC_DMA_CH1_RXDESC_TAIL_POINTER_tag DMA_CH1_RXDESC_TAIL_POINTER;
  EMAC_DMA_CH1_TXDESC_RING_LENGTH_tag DMA_CH1_TXDESC_RING_LENGTH;
  EMAC_DMA_CH1_RXDESC_RING_LENGTH_tag DMA_CH1_RXDESC_RING_LENGTH;
  EMAC_DMA_CH1_INTERRUPT_ENABLE_tag DMA_CH1_INTERRUPT_ENABLE;
  EMAC_DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER_tag DMA_CH1_RX_INTERRUPT_WATCHDOG_TIMER;
  EMAC_DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS_tag DMA_CH1_SLOT_FUNCTION_CONTROL_STATUS;
  uint8 EMAC_reserved64[4];
  EMAC_DMA_CH1_CURRENT_APP_TXDESC_tag DMA_CH1_CURRENT_APP_TXDESC;
  uint8 EMAC_reserved65[4];
  EMAC_DMA_CH1_CURRENT_APP_RXDESC_tag DMA_CH1_CURRENT_APP_RXDESC;
  uint8 EMAC_reserved66[4];
  EMAC_DMA_CH1_CURRENT_APP_TXBUFFER_tag DMA_CH1_CURRENT_APP_TXBUFFER;
  uint8 EMAC_reserved67[4];
  EMAC_DMA_CH1_CURRENT_APP_RXBUFFER_tag DMA_CH1_CURRENT_APP_RXBUFFER;
  EMAC_DMA_CH1_STATUS_tag DMA_CH1_STATUS;
  EMAC_DMA_CH1_MISS_FRAME_CNT_tag DMA_CH1_MISS_FRAME_CNT;
  EMAC_DMA_CH1_RXP_ACCEPT_CNT_tag DMA_CH1_RXP_ACCEPT_CNT;
  EMAC_DMA_CH1_RX_ERI_CNT_tag DMA_CH1_RX_ERI_CNT;
};

/* ============================================================================
   =============================== Module: SWT ================================
   ============================================================================
   * @usage: sBoot
*/
typedef union SWT_CR_union_tag {       /* Control */
  vuint32 R;
  struct {
    vuint32 WEN:1;                   /* Watchdog Enable */
    vuint32 FRZ:1;                   /* Debug Mode Control */
    vuint32 STP:1;                   /* Stop Mode Control */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 SLK:1;                   /* Soft Lock */
    vuint32 HLK:1;                   /* Hard Lock */
    vuint32 ITR:1;                   /* Interrupt Then Reset Request */
    vuint32 WND:1;                   /* Window Mode */
    vuint32 RIA:1;                   /* Reset on Invalid Access */
    vuint32 SMD:2;                   /* Service Mode */
    vuint32 _unused_11:13;           /* Reserved */
    vuint32 MAP7:1;                  /* Master Access Protection 7 */
    vuint32 MAP6:1;                  /* Master Access Protection 6 */
    vuint32 MAP5:1;                  /* Master Access Protection 5 */
    vuint32 MAP4:1;                  /* Master Access Protection 4 */
    vuint32 MAP3:1;                  /* Master Access Protection 3 */
    vuint32 MAP2:1;                  /* Master Access Protection 2 */
    vuint32 MAP1:1;                  /* Master Access Protection 1 */
    vuint32 MAP0:1;                  /* Master Access Protection 0 */
  } B;
} SWT_CR_tag;

typedef union SWT_IR_union_tag {       /* Interrupt */
  vuint32 R;
  struct {
    vuint32 TIF:1;                   /* Timeout Interrupt Flag */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} SWT_IR_tag;

typedef union SWT_TO_union_tag {       /* Timeout */
  vuint32 R;
  struct {
    vuint32 WTO:32;                  /* Watchdog Timeout */
  } B;
} SWT_TO_tag;

typedef union SWT_WN_union_tag {       /* Window */
  vuint32 R;
  struct {
    vuint32 WST:32;                  /* Window Start Value */
  } B;
} SWT_WN_tag;

typedef union SWT_SR_union_tag {       /* Service */
  vuint32 R;
  struct {
    vuint32 WSC:16;                  /* Watchdog Service Code */
    vuint32 _unused_16:16;           /* Reserved */
  } B;
} SWT_SR_tag;

typedef union SWT_CO_union_tag {       /* Counter Output */
  vuint32 R;
  struct {
    vuint32 CNT:32;                  /* Watchdog Count */
  } B;
} SWT_CO_tag;

typedef union SWT_SK_union_tag {       /* Service Key */
  vuint32 R;
  struct {
    vuint32 SK:16;                   /* Service Key */
    vuint32 _unused_16:16;           /* Reserved */
  } B;
} SWT_SK_tag;

typedef union SWT_RRR_union_tag {      /* Reset Request */
  vuint32 R;
  struct {
    vuint32 RRF:1;                   /* Reset Request Flag */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} SWT_RRR_tag;

struct SWT_tag {
  SWT_CR_tag CR;                       /* Control */
  SWT_IR_tag IR;                       /* Interrupt */
  SWT_TO_tag TO;                       /* Timeout */
  SWT_WN_tag WN;                       /* Window */
  SWT_SR_tag SR;                       /* Service */
  SWT_CO_tag CO;                       /* Counter Output */
  SWT_SK_tag SK;                       /* Service Key */
  SWT_RRR_tag RRR;                     /* Reset Request */
};

/* ============================================================================
   =============================== Module: STM ================================
   ============================================================================
   * @usage: sBoot
*/
typedef union STM_CR_union_tag {       /* Control */
  vuint32 R;
  struct {
    vuint32 TEN:1;                   /* Timer Enable */
    vuint32 FRZ:1;                   /* Freeze */
    vuint32 _unused_2:6;             /* Reserved */
    vuint32 CPS:8;                   /* Counter Prescaler */
    vuint32 _unused_16:16;           /* Reserved */
  } B;
} STM_CR_tag;

typedef union STM_CNT_union_tag {      /* Count */
  vuint32 R;
  struct {
    vuint32 CNT:32;                  /* Timer Count */
  } B;
} STM_CNT_tag;

typedef union STM_CHANNEL_CCR_union_tag { /* Channel Control */
  vuint32 R;
  struct {
    vuint32 CEN:1;                   /* Channel Enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} STM_CHANNEL_CCR_tag;

typedef union STM_CHANNEL_CIR_union_tag { /* Channel Interrupt */
  vuint32 R;
  struct {
    vuint32 CIF:1;                   /* Channel Interrupt Flag */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} STM_CHANNEL_CIR_tag;

typedef union STM_CHANNEL_CMP_union_tag { /* Channel Compare */
  vuint32 R;
  struct {
    vuint32 CMP:32;                  /* Channel Compare */
  } B;
} STM_CHANNEL_CMP_tag;

typedef struct STM_CHANNEL_struct_tag {
  STM_CHANNEL_CCR_tag CCR;             /* Channel Control */
  STM_CHANNEL_CIR_tag CIR;             /* Channel Interrupt */
  STM_CHANNEL_CMP_tag CMP;             /* Channel Compare */
  uint8 CHANNEL_reserved0[4];
} STM_CHANNEL_tag;

struct STM_tag {
  STM_CR_tag CR;                       /* Control */
  STM_CNT_tag CNT;                     /* Count */
  uint8 STM_reserved0[8];
  STM_CHANNEL_tag CHANNEL[4];
};

/* ============================================================================
   =============================== Module: MUB ================================
   ============================================================================ */

typedef union MUB_VER_union_tag {      /* Version ID Register */
  vuint32 R;
  struct {
    vuint32 FEATURE:16;              /* Feature Set Number */
    vuint32 MINOR:8;                 /* Minor Version Number */
    vuint32 MAJOR:8;                 /* Major Version Number */
  } B;
} MUB_VER_tag;

typedef union MUB_PAR_union_tag {      /* Parameter Register */
  vuint32 R;
  struct {
    vuint32 TR_NUM:8;                /* Transmit Register Number */
    vuint32 RR_NUM:8;                /* RR Number */
    vuint32 GIR_NUM:8;               /* General Interrupt Request Number */
    vuint32 FLAG_WIDTH:8;            /* Flag Width */
  } B;
} MUB_PAR_tag;

typedef union MUB_CR_union_tag {       /* Control Register */
  vuint32 R;
  struct {
    vuint32 MUR:1;                   /* MU Reset */
    vuint32 MURIE:1;                 /* MUB Reset Interrupt Enable */
    vuint32 _unused_2:30;            /* Reserved */
  } B;
} MUB_CR_tag;

typedef union MUB_SR_union_tag {       /* Status Register */
  vuint32 R;
  struct {
    vuint32 MURS:1;                  /* MUA and MUB Reset State */
    vuint32 MURIP:1;                 /* MU Reset Interrupt Pending */
    vuint32 EP:1;                    /* MUB Side Event Pending */
    vuint32 FUP:1;                   /* MUB Flags Update Pending */
    vuint32 GIRP:1;                  /* MUB General Interrupt Pending */
    vuint32 TEP:1;                   /* MUB Transmit Empty Pending */
    vuint32 RFP:1;                   /* MUB Receive Full Pending Flag */
    vuint32 _unused_7:1;             /* Reserved */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} MUB_SR_tag;

typedef union MUB_CCR0_union_tag {     /* Core Control Register 0 */
  vuint32 R;
  struct {
    vuint32 NMI:1;                   /* MUA Non-maskable Interrupt Request */
    vuint32 _unused_1:1;             /* Reserved */
    vuint32 _unused_2:1;             /* Reserved */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 _unused_4:1;             /* Reserved */
    vuint32 _unused_5:2;             /* Reserved */
    vuint32 _unused_7:25;            /* Reserved */
  } B;
} MUB_CCR0_tag;

typedef union MUB_CSSR0_union_tag {    /* Core Sticky Status Register 0 */
  vuint32 R;
  struct {
    vuint32 NMIC:1;                  /* Processor B Non-Maskable-Interrupt Clear */
    vuint32 _unused_1:1;             /* Reserved */
    vuint32 _unused_2:1;             /* Reserved */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 _unused_4:1;             /* Reserved */
    vuint32 _unused_5:1;             /* Reserved */
    vuint32 _unused_6:1;             /* Reserved */
    vuint32 _unused_7:1;             /* Reserved */
    vuint32 _unused_8:24;            /* Reserved */
  } B;
} MUB_CSSR0_tag;

typedef union MUB_FCR_union_tag {      /* Flag Control Register */
  vuint32 R;
  struct {
    vuint32 F0:1;                    /* MUB to MUA Flag n */
    vuint32 F1:1;                    /* MUB to MUA Flag n */
    vuint32 F2:1;                    /* MUB to MUA Flag n */
    vuint32 F3:1;                    /* MUB to MUA Flag n */
    vuint32 F4:1;                    /* MUB to MUA Flag n */
    vuint32 F5:1;                    /* MUB to MUA Flag n */
    vuint32 F6:1;                    /* MUB to MUA Flag n */
    vuint32 F7:1;                    /* MUB to MUA Flag n */
    vuint32 F8:1;                    /* MUB to MUA Flag n */
    vuint32 F9:1;                    /* MUB to MUA Flag n */
    vuint32 F10:1;                   /* MUB to MUA Flag n */
    vuint32 F11:1;                   /* MUB to MUA Flag n */
    vuint32 F12:1;                   /* MUB to MUA Flag n */
    vuint32 F13:1;                   /* MUB to MUA Flag n */
    vuint32 F14:1;                   /* MUB to MUA Flag n */
    vuint32 F15:1;                   /* MUB to MUA Flag n */
    vuint32 F16:1;                   /* MUB to MUA Flag n */
    vuint32 F17:1;                   /* MUB to MUA Flag n */
    vuint32 F18:1;                   /* MUB to MUA Flag n */
    vuint32 F19:1;                   /* MUB to MUA Flag n */
    vuint32 F20:1;                   /* MUB to MUA Flag n */
    vuint32 F21:1;                   /* MUB to MUA Flag n */
    vuint32 F22:1;                   /* MUB to MUA Flag n */
    vuint32 F23:1;                   /* MUB to MUA Flag n */
    vuint32 F24:1;                   /* MUB to MUA Flag n */
    vuint32 F25:1;                   /* MUB to MUA Flag n */
    vuint32 F26:1;                   /* MUB to MUA Flag n */
    vuint32 F27:1;                   /* MUB to MUA Flag n */
    vuint32 F28:1;                   /* MUB to MUA Flag n */
    vuint32 F29:1;                   /* MUB to MUA Flag n */
    vuint32 F30:1;                   /* MUB to MUA Flag n */
    vuint32 F31:1;                   /* MUB to MUA Flag n */
  } B;
} MUB_FCR_tag;

typedef union MUB_FSR_union_tag {      /* Flag Status Register */
  vuint32 R;
  struct {
    vuint32 F0:1;                    /* MUA to MUB Side Flag n */
    vuint32 F1:1;                    /* MUA to MUB Side Flag n */
    vuint32 F2:1;                    /* MUA to MUB Side Flag n */
    vuint32 F3:1;                    /* MUA to MUB Side Flag n */
    vuint32 F4:1;                    /* MUA to MUB Side Flag n */
    vuint32 F5:1;                    /* MUA to MUB Side Flag n */
    vuint32 F6:1;                    /* MUA to MUB Side Flag n */
    vuint32 F7:1;                    /* MUA to MUB Side Flag n */
    vuint32 F8:1;                    /* MUA to MUB Side Flag n */
    vuint32 F9:1;                    /* MUA to MUB Side Flag n */
    vuint32 F10:1;                   /* MUA to MUB Side Flag n */
    vuint32 F11:1;                   /* MUA to MUB Side Flag n */
    vuint32 F12:1;                   /* MUA to MUB Side Flag n */
    vuint32 F13:1;                   /* MUA to MUB Side Flag n */
    vuint32 F14:1;                   /* MUA to MUB Side Flag n */
    vuint32 F15:1;                   /* MUA to MUB Side Flag n */
    vuint32 F16:1;                   /* MUA to MUB Side Flag n */
    vuint32 F17:1;                   /* MUA to MUB Side Flag n */
    vuint32 F18:1;                   /* MUA to MUB Side Flag n */
    vuint32 F19:1;                   /* MUA to MUB Side Flag n */
    vuint32 F20:1;                   /* MUA to MUB Side Flag n */
    vuint32 F21:1;                   /* MUA to MUB Side Flag n */
    vuint32 F22:1;                   /* MUA to MUB Side Flag n */
    vuint32 F23:1;                   /* MUA to MUB Side Flag n */
    vuint32 F24:1;                   /* MUA to MUB Side Flag n */
    vuint32 F25:1;                   /* MUA to MUB Side Flag n */
    vuint32 F26:1;                   /* MUA to MUB Side Flag n */
    vuint32 F27:1;                   /* MUA to MUB Side Flag n */
    vuint32 F28:1;                   /* MUA to MUB Side Flag n */
    vuint32 F29:1;                   /* MUA to MUB Side Flag n */
    vuint32 F30:1;                   /* MUA to MUB Side Flag n */
    vuint32 F31:1;                   /* MUA to MUB Side Flag n */
  } B;
} MUB_FSR_tag;

typedef union MUB_GIER_union_tag {     /* General Interrupt Enable Register */
  vuint32 R;
  struct {
    vuint32 GIE0:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE1:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE2:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE3:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE4:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE5:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE6:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE7:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE8:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE9:1;                  /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE10:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE11:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE12:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE13:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE14:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE15:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE16:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE17:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE18:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE19:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE20:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE21:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE22:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE23:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE24:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE25:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE26:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE27:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE28:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE29:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE30:1;                 /* MUB General Purpose Interrupt Enable n */
    vuint32 GIE31:1;                 /* MUB General Purpose Interrupt Enable n */
  } B;
} MUB_GIER_tag;

typedef union MUB_GCR_union_tag {      /* General Control Register */
  vuint32 R;
  struct {
    vuint32 GIR0:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR1:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR2:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR3:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR4:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR5:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR6:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR7:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR8:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR9:1;                  /* MUB General Purpose Interrupt Request n */
    vuint32 GIR10:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR11:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR12:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR13:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR14:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR15:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR16:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR17:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR18:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR19:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR20:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR21:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR22:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR23:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR24:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR25:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR26:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR27:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR28:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR29:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR30:1;                 /* MUB General Purpose Interrupt Request n */
    vuint32 GIR31:1;                 /* MUB General Purpose Interrupt Request n */
  } B;
} MUB_GCR_tag;

typedef union MUB_GSR_union_tag {      /* General Status Register */
  vuint32 R;
  struct {
    vuint32 GIP0:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP1:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP2:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP3:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP4:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP5:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP6:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP7:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP8:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP9:1;                  /* MUB General Interrupt Request Pending n */
    vuint32 GIP10:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP11:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP12:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP13:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP14:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP15:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP16:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP17:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP18:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP19:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP20:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP21:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP22:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP23:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP24:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP25:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP26:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP27:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP28:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP29:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP30:1;                 /* MUB General Interrupt Request Pending n */
    vuint32 GIP31:1;                 /* MUB General Interrupt Request Pending n */
  } B;
} MUB_GSR_tag;

typedef union MUB_TCR_union_tag {      /* Transmit Control Register */
  vuint32 R;
  struct {
    vuint32 TIE0:1;                  /* MUB Transmit Interrupt Enable n */
    vuint32 TIE1:1;                  /* MUB Transmit Interrupt Enable n */
    vuint32 TIE2:1;                  /* MUB Transmit Interrupt Enable n */
    vuint32 TIE3:1;                  /* MUB Transmit Interrupt Enable n */
    vuint32 _unused_4:28;            /* Reserved */
  } B;
} MUB_TCR_tag;

typedef union MUB_TSR_union_tag {      /* Transmit Status Register */
  vuint32 R;
  struct {
    vuint32 TE0:1;                   /* MUB Transmit Register n Empty */
    vuint32 TE1:1;                   /* MUB Transmit Register n Empty */
    vuint32 TE2:1;                   /* MUB Transmit Register n Empty */
    vuint32 TE3:1;                   /* MUB Transmit Register n Empty */
    vuint32 _unused_4:28;            /* Reserved */
  } B;
} MUB_TSR_tag;

typedef union MUB_RCR_union_tag {      /* Receive Control Register */
  vuint32 R;
  struct {
    vuint32 RIE0:1;                  /* MUB Receive Interrupt Enable n */
    vuint32 RIE1:1;                  /* MUB Receive Interrupt Enable n */
    vuint32 RIE2:1;                  /* MUB Receive Interrupt Enable n */
    vuint32 RIE3:1;                  /* MUB Receive Interrupt Enable n */
    vuint32 _unused_4:28;            /* Reserved */
  } B;
} MUB_RCR_tag;

typedef union MUB_RSR_union_tag {      /* Receive Status Register */
  vuint32 R;
  struct {
    vuint32 RF0:1;                   /* MUB Receive Register n Full */
    vuint32 RF1:1;                   /* MUB Receive Register n Full */
    vuint32 RF2:1;                   /* MUB Receive Register n Full */
    vuint32 RF3:1;                   /* MUB Receive Register n Full */
    vuint32 _unused_4:28;            /* Reserved */
  } B;
} MUB_RSR_tag;

typedef union MUB_TR_union_tag {       /* Transmit Register */
  vuint32 R;
  struct {
    vuint32 TR_DATA:32;              /* MUB Transmit Data */
  } B;
} MUB_TR_tag;

typedef union MUB_RR_union_tag {       /* Receive Register */
  vuint32 R;
  struct {
    vuint32 RR_DATA:32;              /* MUB Receive Data */
  } B;
} MUB_RR_tag;

struct MUB_tag {
  MUB_VER_tag VER;                     /* Version ID Register */
  MUB_PAR_tag PAR;                     /* Parameter Register */
  MUB_CR_tag CR;                       /* Control Register */
  MUB_SR_tag SR;                       /* Status Register */
  MUB_CCR0_tag CCR0;                   /* Core Control Register 0 */
  uint8 MUB_reserved0[4];
  MUB_CSSR0_tag CSSR0;                 /* Core Sticky Status Register 0 */
  uint8 MUB_reserved1[228];
  MUB_FCR_tag FCR;                     /* Flag Control Register */
  MUB_FSR_tag FSR;                     /* Flag Status Register */
  uint8 MUB_reserved2[8];
  MUB_GIER_tag GIER;                   /* General Interrupt Enable Register */
  MUB_GCR_tag GCR;                     /* General Control Register */
  MUB_GSR_tag GSR;                     /* General Status Register */
  uint8 MUB_reserved3[4];
  MUB_TCR_tag TCR;                     /* Transmit Control Register */
  MUB_TSR_tag TSR;                     /* Transmit Status Register */
  MUB_RCR_tag RCR;                     /* Receive Control Register */
  MUB_RSR_tag RSR;                     /* Receive Status Register */
  uint8 MUB_reserved4[208];
  MUB_TR_tag TR[4];                    /* Transmit Register */
  uint8 MUB_reserved5[112];
  MUB_RR_tag RR[4];                    /* Receive Register */
};

/* ============================================================================
   =============================== Module: MC_CGM =============================
   ============================================================================
   * @usage: sBoot
*/
typedef union MC_CGM_PCFS_SDUR_union_tag { /* PCFS Step Duration */
  vuint32 R;
  struct {
    vuint32 SDUR:16;                 /* Step duration */
    vuint32 _unused_16:16;
  } B;
} MC_CGM_PCFS_SDUR_tag;

typedef union MC_CGM_MUX_0_CSC_union_tag { /* Clock Mux 0 Select Control Register */
  vuint32 R;
  struct {
    vuint32 RAMPUP:1;                /* PCFS ramp-up */
    vuint32 RAMPDOWN:1;              /* PCFS ramp-down */
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:4;                /* Clock source selection control */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_0_CSC_tag;

typedef union MC_CGM_MUX_0_CSS_union_tag { /* Clock Mux 0 Select Status Register */
  vuint32 R;
  struct {
    vuint32 RAMPUP:1;                /* PCFS ramp-up */
    vuint32 RAMPDOWN:1;              /* PCFS ramp-down */
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:4;               /* Clock source selection status */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_0_CSS_tag;

typedef union MC_CGM_MUX_0_DC_0_union_tag { /* Clock Mux 0 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_0_tag;

typedef union MC_CGM_MUX_0_DC_1_union_tag { /* Clock Mux 0 Divider 1 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_1_tag;

typedef union MC_CGM_MUX_0_DC_2_union_tag { /* Clock Mux 0 Divider 2 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:4;                   /* Division value */
    vuint32 _unused_20:11;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_2_tag;

typedef union MC_CGM_MUX_0_DC_3_union_tag { /* Clock Mux 0 Divider 3 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_3_tag;

typedef union MC_CGM_MUX_0_DC_4_union_tag { /* Clock Mux 0 Divider 4 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_4_tag;

typedef union MC_CGM_MUX_0_DC_5_union_tag { /* Clock Mux 0 Divider 5 Control Register */
  vuint32 R;
  struct {
    vuint32 PHASE:8;                 /* Phase */
    vuint32 _unused_8:8;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_5_tag;

typedef union MC_CGM_MUX_0_DC_6_union_tag { /* Clock Mux 0 Divider 6 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_0_DC_6_tag;

typedef union MC_CGM_MUX_0_DIV_TRIG_CTRL_union_tag { /* Clock Mux 0 Divider Trigger Control Register */
  vuint32 R;
  struct {
    vuint32 TCTL:1;                  /* Trigger control */
    vuint32 _unused_1:30;
    vuint32 HHEN:1;                  /* Halt handshake enable */
  } B;
} MC_CGM_MUX_0_DIV_TRIG_CTRL_tag;

typedef union MC_CGM_MUX_0_DIV_TRIG_union_tag { /* Clock Mux 0 Divider Trigger Register */
  vuint32 R;
  struct {
    vuint32 TRIGGER:32;
  } B;
} MC_CGM_MUX_0_DIV_TRIG_tag;

typedef union MC_CGM_MUX_0_DIV_UPD_STAT_union_tag { /* Clock Mux 0 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 0 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_0_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_1_CSC_union_tag { /* Clock Mux 1 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_1_CSC_tag;

typedef union MC_CGM_MUX_1_CSS_union_tag { /* Clock Mux 1 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_1_CSS_tag;

typedef union MC_CGM_MUX_1_DC_0_union_tag { /* Clock Mux 1 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:1;                   /* Division value */
    vuint32 _unused_17:14;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_1_DC_0_tag;

typedef union MC_CGM_MUX_1_DIV_UPD_STAT_union_tag { /* Clock Mux 1 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 1 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_1_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_2_CSC_union_tag { /* Clock Mux 2 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_2_CSC_tag;

typedef union MC_CGM_MUX_2_CSS_union_tag { /* Clock Mux 2 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_2_CSS_tag;

typedef union MC_CGM_MUX_2_DC_0_union_tag { /* Clock Mux 2 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:1;                   /* Division value */
    vuint32 _unused_17:14;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_2_DC_0_tag;

typedef union MC_CGM_MUX_2_DIV_UPD_STAT_union_tag { /* Clock Mux 2 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 2 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_2_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_3_CSC_union_tag { /* Clock Mux 3 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_3_CSC_tag;

typedef union MC_CGM_MUX_3_CSS_union_tag { /* Clock Mux 3 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_3_CSS_tag;

typedef union MC_CGM_MUX_3_DC_0_union_tag { /* Clock Mux 3 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:2;                   /* Division value */
    vuint32 _unused_18:13;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_3_DC_0_tag;

typedef union MC_CGM_MUX_3_DIV_UPD_STAT_union_tag { /* Clock Mux 3 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 3 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_3_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_4_CSC_union_tag { /* Clock Mux 4 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_4_CSC_tag;

typedef union MC_CGM_MUX_4_CSS_union_tag { /* Clock Mux 4 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_4_CSS_tag;

typedef union MC_CGM_MUX_4_DC_0_union_tag { /* Clock Mux 4 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:2;                   /* Division value */
    vuint32 _unused_18:13;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_4_DC_0_tag;

typedef union MC_CGM_MUX_4_DIV_UPD_STAT_union_tag { /* Clock Mux 4 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 4 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_4_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_5_CSC_union_tag { /* Clock Mux 5 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CG:1;                    /* Clock gate */
    vuint32 FCG:1;                   /* Force clock gate */
    vuint32 _unused_4:20;
    vuint32 SELCTL:6;                /* Clock source selection control */
    vuint32 _unused_30:2;
  } B;
} MC_CGM_MUX_5_CSC_tag;

typedef union MC_CGM_MUX_5_CSS_union_tag { /* Clock Mux 5 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 GRIP:1;                  /* Gating request is in progress. */
    vuint32 CS:1;                    /* Clock status */
    vuint32 _unused_18:2;
    vuint32 _unused_20:4;
    vuint32 SELSTAT:6;               /* Clock source selection status */
    vuint32 _unused_30:2;
  } B;
} MC_CGM_MUX_5_CSS_tag;

typedef union MC_CGM_MUX_5_DC_0_union_tag { /* Clock Mux 5 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_5_DC_0_tag;

typedef union MC_CGM_MUX_5_DIV_UPD_STAT_union_tag { /* Clock Mux 5 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 5 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_5_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_6_CSC_union_tag { /* Clock Mux 6 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CG:1;                    /* Clock gate */
    vuint32 FCG:1;                   /* Force clock gate */
    vuint32 _unused_4:20;
    vuint32 SELCTL:6;                /* Clock source selection control */
    vuint32 _unused_30:2;
  } B;
} MC_CGM_MUX_6_CSC_tag;

typedef union MC_CGM_MUX_6_CSS_union_tag { /* Clock Mux 6 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 GRIP:1;                  /* Gating request is in progress. */
    vuint32 CS:1;                    /* Clock status */
    vuint32 _unused_18:2;
    vuint32 _unused_20:4;
    vuint32 SELSTAT:6;               /* Clock source selection status */
    vuint32 _unused_30:2;
  } B;
} MC_CGM_MUX_6_CSS_tag;

typedef union MC_CGM_MUX_6_DC_0_union_tag { /* Clock Mux 6 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:6;                   /* Division value */
    vuint32 _unused_22:9;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_6_DC_0_tag;

typedef union MC_CGM_MUX_6_DIV_UPD_STAT_union_tag { /* Clock Mux 6 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 6 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_6_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_7_CSC_union_tag { /* Clock Mux 7 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_7_CSC_tag;

typedef union MC_CGM_MUX_7_CSS_union_tag { /* Clock Mux 7 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_7_CSS_tag;

typedef union MC_CGM_MUX_7_DC_0_union_tag { /* Clock Mux 7 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:6;                   /* Division value */
    vuint32 _unused_22:9;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_7_DC_0_tag;

typedef union MC_CGM_MUX_7_DIV_UPD_STAT_union_tag { /* Clock Mux 7 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 7 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_7_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_8_CSC_union_tag { /* Clock Mux 8 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_8_CSC_tag;

typedef union MC_CGM_MUX_8_CSS_union_tag { /* Clock Mux 8 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_8_CSS_tag;

typedef union MC_CGM_MUX_8_DC_0_union_tag { /* Clock Mux 8 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:6;                   /* Division value */
    vuint32 _unused_22:9;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_8_DC_0_tag;

typedef union MC_CGM_MUX_8_DIV_UPD_STAT_union_tag { /* Clock Mux 8 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 8 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_8_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_9_CSC_union_tag { /* Clock Mux 9 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:5;                /* Clock source selection control */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_9_CSC_tag;

typedef union MC_CGM_MUX_9_CSS_union_tag { /* Clock Mux 9 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:5;               /* Clock source selection status */
    vuint32 _unused_29:3;
  } B;
} MC_CGM_MUX_9_CSS_tag;

typedef union MC_CGM_MUX_9_DC_0_union_tag { /* Clock Mux 9 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:6;                   /* Division value */
    vuint32 _unused_22:9;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_9_DC_0_tag;

typedef union MC_CGM_MUX_9_DIV_UPD_STAT_union_tag { /* Clock Mux 9 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 9 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_9_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_10_CSC_union_tag { /* Clock Mux 10 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:20;
    vuint32 SELCTL:4;                /* Clock source selection control */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_10_CSC_tag;

typedef union MC_CGM_MUX_10_CSS_union_tag { /* Clock Mux 10 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CLK_SW:1;                /* Clock switch */
    vuint32 SAFE_SW:1;               /* Safe clock request */
    vuint32 _unused_4:12;
    vuint32 SWIP:1;                  /* Switch in progress */
    vuint32 SWTRG:3;                 /* Switch trigger cause */
    vuint32 _unused_20:4;
    vuint32 SELSTAT:4;               /* Clock source selection status */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_10_CSS_tag;

typedef union MC_CGM_MUX_10_DC_0_union_tag { /* Clock Mux 10 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_10_DC_0_tag;

typedef union MC_CGM_MUX_10_DIV_UPD_STAT_union_tag { /* Clock Mux 10 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 10 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_10_DIV_UPD_STAT_tag;

typedef union MC_CGM_MUX_11_CSC_union_tag { /* Clock Mux 11 Select Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:2;
    vuint32 CG:1;                    /* Clock gate */
    vuint32 FCG:1;                   /* Force clock gate */
    vuint32 _unused_4:20;
    vuint32 SELCTL:4;                /* Clock source selection control */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_11_CSC_tag;

typedef union MC_CGM_MUX_11_CSS_union_tag { /* Clock Mux 11 Select Status Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 GRIP:1;                  /* Gating request is in progress. */
    vuint32 CS:1;                    /* Clock status */
    vuint32 _unused_18:2;
    vuint32 _unused_20:4;
    vuint32 SELSTAT:4;               /* Clock source selection status */
    vuint32 _unused_28:4;
  } B;
} MC_CGM_MUX_11_CSS_tag;

typedef union MC_CGM_MUX_11_DC_0_union_tag { /* Clock Mux 11 Divider 0 Control Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:16;
    vuint32 DIV:3;                   /* Division value */
    vuint32 _unused_19:12;
    vuint32 DE:1;
  } B;
} MC_CGM_MUX_11_DC_0_tag;

typedef union MC_CGM_MUX_11_DIV_UPD_STAT_union_tag { /* Clock Mux 11 Divider Update Status Register */
  vuint32 R;
  struct {
    vuint32 DIV_STAT:1;              /* Divider status for clock mux 11 */
    vuint32 _unused_1:31;
  } B;
} MC_CGM_MUX_11_DIV_UPD_STAT_tag;

struct MC_CGM_tag {
  MC_CGM_PCFS_SDUR_tag PCFS_SDUR;      /* PCFS Step Duration */
  uint8 MC_CGM_reserved0[764];
  MC_CGM_MUX_0_CSC_tag MUX_0_CSC;      /* Clock Mux 0 Select Control Register */
  MC_CGM_MUX_0_CSS_tag MUX_0_CSS;      /* Clock Mux 0 Select Status Register */
  MC_CGM_MUX_0_DC_0_tag MUX_0_DC_0;    /* Clock Mux 0 Divider 0 Control Register */
  MC_CGM_MUX_0_DC_1_tag MUX_0_DC_1;    /* Clock Mux 0 Divider 1 Control Register */
  MC_CGM_MUX_0_DC_2_tag MUX_0_DC_2;    /* Clock Mux 0 Divider 2 Control Register */
  MC_CGM_MUX_0_DC_3_tag MUX_0_DC_3;    /* Clock Mux 0 Divider 3 Control Register */
  MC_CGM_MUX_0_DC_4_tag MUX_0_DC_4;    /* Clock Mux 0 Divider 4 Control Register */
  MC_CGM_MUX_0_DC_5_tag MUX_0_DC_5;    /* Clock Mux 0 Divider 5 Control Register */
  MC_CGM_MUX_0_DC_6_tag MUX_0_DC_6;    /* Clock Mux 0 Divider 6 Control Register */
  uint8 MC_CGM_reserved1[16];
  MC_CGM_MUX_0_DIV_TRIG_CTRL_tag MUX_0_DIV_TRIG_CTRL; /* Clock Mux 0 Divider Trigger Control Register */
  MC_CGM_MUX_0_DIV_TRIG_tag MUX_0_DIV_TRIG; /* Clock Mux 0 Divider Trigger Register */
  MC_CGM_MUX_0_DIV_UPD_STAT_tag MUX_0_DIV_UPD_STAT; /* Clock Mux 0 Divider Update Status Register */
  MC_CGM_MUX_1_CSC_tag MUX_1_CSC;      /* Clock Mux 1 Select Control Register */
  MC_CGM_MUX_1_CSS_tag MUX_1_CSS;      /* Clock Mux 1 Select Status Register */
  MC_CGM_MUX_1_DC_0_tag MUX_1_DC_0;    /* Clock Mux 1 Divider 0 Control Register */
  uint8 MC_CGM_reserved2[48];
  MC_CGM_MUX_1_DIV_UPD_STAT_tag MUX_1_DIV_UPD_STAT; /* Clock Mux 1 Divider Update Status Register */
  MC_CGM_MUX_2_CSC_tag MUX_2_CSC;      /* Clock Mux 2 Select Control Register */
  MC_CGM_MUX_2_CSS_tag MUX_2_CSS;      /* Clock Mux 2 Select Status Register */
  MC_CGM_MUX_2_DC_0_tag MUX_2_DC_0;    /* Clock Mux 2 Divider 0 Control Register */
  uint8 MC_CGM_reserved3[48];
  MC_CGM_MUX_2_DIV_UPD_STAT_tag MUX_2_DIV_UPD_STAT; /* Clock Mux 2 Divider Update Status Register */
  MC_CGM_MUX_3_CSC_tag MUX_3_CSC;      /* Clock Mux 3 Select Control Register */
  MC_CGM_MUX_3_CSS_tag MUX_3_CSS;      /* Clock Mux 3 Select Status Register */
  MC_CGM_MUX_3_DC_0_tag MUX_3_DC_0;    /* Clock Mux 3 Divider 0 Control Register */
  uint8 MC_CGM_reserved4[48];
  MC_CGM_MUX_3_DIV_UPD_STAT_tag MUX_3_DIV_UPD_STAT; /* Clock Mux 3 Divider Update Status Register */
  MC_CGM_MUX_4_CSC_tag MUX_4_CSC;      /* Clock Mux 4 Select Control Register */
  MC_CGM_MUX_4_CSS_tag MUX_4_CSS;      /* Clock Mux 4 Select Status Register */
  MC_CGM_MUX_4_DC_0_tag MUX_4_DC_0;    /* Clock Mux 4 Divider 0 Control Register */
  uint8 MC_CGM_reserved5[48];
  MC_CGM_MUX_4_DIV_UPD_STAT_tag MUX_4_DIV_UPD_STAT; /* Clock Mux 4 Divider Update Status Register */
  MC_CGM_MUX_5_CSC_tag MUX_5_CSC;      /* Clock Mux 5 Select Control Register */
  MC_CGM_MUX_5_CSS_tag MUX_5_CSS;      /* Clock Mux 5 Select Status Register */
  MC_CGM_MUX_5_DC_0_tag MUX_5_DC_0;    /* Clock Mux 5 Divider 0 Control Register */
  uint8 MC_CGM_reserved6[48];
  MC_CGM_MUX_5_DIV_UPD_STAT_tag MUX_5_DIV_UPD_STAT; /* Clock Mux 5 Divider Update Status Register */
  MC_CGM_MUX_6_CSC_tag MUX_6_CSC;      /* Clock Mux 6 Select Control Register */
  MC_CGM_MUX_6_CSS_tag MUX_6_CSS;      /* Clock Mux 6 Select Status Register */
  MC_CGM_MUX_6_DC_0_tag MUX_6_DC_0;    /* Clock Mux 6 Divider 0 Control Register */
  uint8 MC_CGM_reserved7[48];
  MC_CGM_MUX_6_DIV_UPD_STAT_tag MUX_6_DIV_UPD_STAT; /* Clock Mux 6 Divider Update Status Register */
  MC_CGM_MUX_7_CSC_tag MUX_7_CSC;      /* Clock Mux 7 Select Control Register */
  MC_CGM_MUX_7_CSS_tag MUX_7_CSS;      /* Clock Mux 7 Select Status Register */
  MC_CGM_MUX_7_DC_0_tag MUX_7_DC_0;    /* Clock Mux 7 Divider 0 Control Register */
  uint8 MC_CGM_reserved8[48];
  MC_CGM_MUX_7_DIV_UPD_STAT_tag MUX_7_DIV_UPD_STAT; /* Clock Mux 7 Divider Update Status Register */
  MC_CGM_MUX_8_CSC_tag MUX_8_CSC;      /* Clock Mux 8 Select Control Register */
  MC_CGM_MUX_8_CSS_tag MUX_8_CSS;      /* Clock Mux 8 Select Status Register */
  MC_CGM_MUX_8_DC_0_tag MUX_8_DC_0;    /* Clock Mux 8 Divider 0 Control Register */
  uint8 MC_CGM_reserved9[48];
  MC_CGM_MUX_8_DIV_UPD_STAT_tag MUX_8_DIV_UPD_STAT; /* Clock Mux 8 Divider Update Status Register */
  MC_CGM_MUX_9_CSC_tag MUX_9_CSC;      /* Clock Mux 9 Select Control Register */
  MC_CGM_MUX_9_CSS_tag MUX_9_CSS;      /* Clock Mux 9 Select Status Register */
  MC_CGM_MUX_9_DC_0_tag MUX_9_DC_0;    /* Clock Mux 9 Divider 0 Control Register */
  uint8 MC_CGM_reserved10[48];
  MC_CGM_MUX_9_DIV_UPD_STAT_tag MUX_9_DIV_UPD_STAT; /* Clock Mux 9 Divider Update Status Register */
  MC_CGM_MUX_10_CSC_tag MUX_10_CSC;    /* Clock Mux 10 Select Control Register */
  MC_CGM_MUX_10_CSS_tag MUX_10_CSS;    /* Clock Mux 10 Select Status Register */
  MC_CGM_MUX_10_DC_0_tag MUX_10_DC_0;  /* Clock Mux 10 Divider 0 Control Register */
  uint8 MC_CGM_reserved11[48];
  MC_CGM_MUX_10_DIV_UPD_STAT_tag MUX_10_DIV_UPD_STAT; /* Clock Mux 10 Divider Update Status Register */
  MC_CGM_MUX_11_CSC_tag MUX_11_CSC;    /* Clock Mux 11 Select Control Register */
  MC_CGM_MUX_11_CSS_tag MUX_11_CSS;    /* Clock Mux 11 Select Status Register */
  MC_CGM_MUX_11_DC_0_tag MUX_11_DC_0;  /* Clock Mux 11 Divider 0 Control Register */
  uint8 MC_CGM_reserved12[48];
  MC_CGM_MUX_11_DIV_UPD_STAT_tag MUX_11_DIV_UPD_STAT; /* Clock Mux 11 Divider Update Status Register */
};



/* ============================================================================
   =============================== Module: MC_RGM =============================
   ============================================================================
   * @usage: sBoot
*/
typedef union MC_RGM_DES_union_tag {   /* Destructive Event Status Register */
  vuint32 R;
  struct {
    vuint32 F_POR:1;                 /* Flag for power-on reset */
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 FCCU_FTR:1;              /* Flag for 'Destructive' Reset FCCU_FTR */
    vuint32 STCU_URF:1;              /* Flag for 'Destructive' Reset STCU_URF */
    vuint32 _unused_5:1;
    vuint32 MC_RGM_FRE:1;            /* Flag for 'Destructive' Reset MC_RGM_FRE */
    vuint32 _unused_7:1;
    vuint32 FXOSC_FAIL:1;            /* Flag for 'Destructive' Reset FXOSC_FAIL */
    vuint32 PLL_LOL:1;               /* Flag for 'Destructive' Reset PLL_LOL */
    vuint32 CORE_CLK_FAIL:1;         /* Flag for 'Destructive' Reset CORE_CLK_FAIL */
    vuint32 _unused_11:1;
    vuint32 AIPS_PLAT_CLK_FAIL:1;    /* Flag for 'Destructive' Reset AIPS_PLAT_CLK_FAIL */
    vuint32 _unused_13:1;
    vuint32 HSE_CLK_FAIL:1;          /* Flag for 'Destructive' Reset HSE_CLK_FAIL */
    vuint32 SYS_DIV_FAIL:1;          /* Flag for 'Destructive' Reset SYS_DIV_FAIL */
    vuint32 _unused_16:1;
    vuint32 HSE_TMPR_RST:1;          /* Flag for 'Destructive' Reset HSE_TMPR_RST */
    vuint32 HSE_SNVS_RST:1;          /* Flag for 'Destructive' Reset HSE_SNVS_RST */
    vuint32 _unused_19:1;
    vuint32 _unused_20:1;
    vuint32 _unused_21:1;
    vuint32 _unused_22:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:1;
    vuint32 _unused_25:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:1;
    vuint32 SW_DEST:1;               /* Flag for 'Destructive' Reset SW_DEST */
    vuint32 DEBUG_DEST:1;            /* Flag for 'Destructive' Reset DEBUG_DEST */
    vuint32 _unused_31:1;
  } B;
} MC_RGM_DES_tag;

typedef union MC_RGM_FES_union_tag {   /* Functional /External Reset Status Register */
  vuint32 R;
  struct {
    vuint32 F_EXR:1;                 /* Flag for External Reset */
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 FCCU_RST:1;              /* Flag for 'Functional' Reset FCCU_RST */
    vuint32 ST_DONE:1;               /* Flag for 'Functional' Reset ST_DONE */
    vuint32 _unused_5:1;
    vuint32 SWT0_RST:1;              /* Flag for 'Functional' Reset SWT0_RST */
    vuint32 SWT1_RST:1;              /* Flag for 'Functional' Reset SWT1_RST */
    vuint32 _unused_8:1;
    vuint32 JTAG_RST:1;              /* Flag for 'Functional' Reset JTAG_RST */
    vuint32 _unused_10:1;
    vuint32 _unused_11:1;
    vuint32 _unused_12:1;
    vuint32 _unused_13:1;
    vuint32 _unused_14:1;
    vuint32 _unused_15:1;
    vuint32 HSE_SWT_RST:1;           /* Flag for 'Functional' Reset HSE_SWT_RST */
    vuint32 _unused_17:1;
    vuint32 _unused_18:1;
    vuint32 _unused_19:1;
    vuint32 HSE_BOOT_RST:1;          /* Flag for 'Functional' Reset HSE_BOOT_RST */
    vuint32 _unused_21:1;
    vuint32 _unused_22:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:1;
    vuint32 _unused_25:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:1;
    vuint32 SW_FUNC:1;               /* Flag for 'Functional' Reset SW_FUNC */
    vuint32 DEBUG_FUNC:1;            /* Flag for 'Functional' Reset DEBUG_FUNC */
    vuint32 _unused_31:1;
  } B;
} MC_RGM_FES_tag;

typedef union MC_RGM_FERD_union_tag {  /* Functional Event Reset Disable Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:1;
    vuint32 _unused_1:1;
    vuint32 _unused_2:1;
    vuint32 D_FCCU_RST:1;            /* FCCU_RST Disable Control */
    vuint32 _unused_4:1;
    vuint32 _unused_5:1;
    vuint32 D_SWT0_RST:1;            /* SWT0_RST Disable Control */
    vuint32 D_SWT1_RST:1;            /* SWT1_RST Disable Control */
    vuint32 _unused_8:1;
    vuint32 D_JTAG_RST:1;            /* JTAG_RST Disable Control */
    vuint32 _unused_10:1;
    vuint32 _unused_11:1;
    vuint32 _unused_12:1;
    vuint32 _unused_13:1;
    vuint32 _unused_14:1;
    vuint32 _unused_15:1;
    vuint32 _unused_16:1;
    vuint32 _unused_17:1;
    vuint32 _unused_18:1;
    vuint32 _unused_19:1;
    vuint32 _unused_20:1;
    vuint32 _unused_21:1;
    vuint32 _unused_22:1;
    vuint32 _unused_23:1;
    vuint32 _unused_24:1;
    vuint32 _unused_25:1;
    vuint32 _unused_26:1;
    vuint32 _unused_27:1;
    vuint32 _unused_28:1;
    vuint32 _unused_29:1;
    vuint32 D_DEBUG_FUNC:1;          /* DEBUG_FUNC Disable Control */
    vuint32 _unused_31:1;
  } B;
} MC_RGM_FERD_tag;

typedef union MC_RGM_FREC_union_tag {  /* Functional Reset Escalation Counter Register */
  vuint32 R;
  struct {
    vuint32 FREC:4;                  /* Functional' Reset Escalation Counter */
    vuint32 _unused_4:28;
  } B;
} MC_RGM_FREC_tag;

typedef union MC_RGM_FRET_union_tag {  /* Functional Reset Escalation Threshold Register */
  vuint32 R;
  struct {
    vuint32 FRET:4;                  /* 'Functional' Reset Escalation Threshold */
    vuint32 _unused_4:28;
  } B;
} MC_RGM_FRET_tag;

typedef union MC_RGM_DRET_union_tag {  /* Destructive Reset Escalation Threshold Register */
  vuint32 R;
  struct {
    vuint32 DRET:4;                  /* 'Destructive' Reset Escalation Threshold */
    vuint32 _unused_4:28;
  } B;
} MC_RGM_DRET_tag;

typedef union MC_RGM_ERCTRL_union_tag { /* External Reset Control Register */
  vuint32 R;
  struct {
    vuint32 ERASSERT:1;              /* ERASSERT */
    vuint32 _unused_1:31;
  } B;
} MC_RGM_ERCTRL_tag;

typedef union MC_RGM_RDSS_union_tag {  /* Reset During Standby Status Register */
  vuint32 R;
  struct {
    vuint32 DES_RES:1;               /* DES_RES */
    vuint32 FES_RES:1;               /* FES_RES */
    vuint32 _unused_2:30;
  } B;
} MC_RGM_RDSS_tag;

typedef union MC_RGM_LPDEBUG_union_tag { /* Low Power Debug Control Register */
  vuint32 R;
  struct {
    vuint32 LP_DBG_EN:1;             /* Low-Power Debug Enable/Disable Control */
    vuint32 _unused_1:31;
  } B;
} MC_RGM_LPDEBUG_tag;

struct MC_RGM_tag {
  MC_RGM_DES_tag DES;                  /* Destructive Event Status Register */
  uint8 MC_RGM_reserved0[4];
  MC_RGM_FES_tag FES;                  /* Functional /External Reset Status Register */
  MC_RGM_FERD_tag FERD;                /* Functional Event Reset Disable Register */
  uint8 MC_RGM_reserved1[4];
  MC_RGM_FREC_tag FREC;                /* Functional Reset Escalation Counter Register */
  MC_RGM_FRET_tag FRET;                /* Functional Reset Escalation Threshold Register */
  MC_RGM_DRET_tag DRET;                /* Destructive Reset Escalation Threshold Register */
  MC_RGM_ERCTRL_tag ERCTRL;            /* External Reset Control Register */
  MC_RGM_RDSS_tag RDSS;                /* Reset During Standby Status Register */
  uint8 MC_RGM_reserved2[4];
  MC_RGM_LPDEBUG_tag LPDEBUG;          /* Low Power Debug Control Register */
};


/* ============================================================================
   =============================== Module: CONFIGURATION_GPR ==================
   ============================================================================ */

typedef union CONFIGURATION_GPR_CONFIG_REG0_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:6;             /* Reserved */
    vuint32 EDB:1;                   /* Hardware debugger attached */
    vuint32 _unused_7:25;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG0_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG1_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG1_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG2_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG2_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG3_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG3_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG4_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG4_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG5_union_tag { /* General Purpose Configuration Register 0 */
  vuint32 R;
  struct {
    vuint32 _unused_0:32;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_REG5_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG6_union_tag { /* General Purpose Configuration Register 6 */
  vuint32 R;
  struct {
    vuint32 QUADSPI_SDID_PCTL:1;     /* QuadSPI Clock Gating */
    vuint32 _unused_1:1;             /* Reserved */
    vuint32 ENET_CLOCK_GATE:1;       /* Ethernet Clock Gating */
    vuint32 _unused_3:1;             /* Reserved */
    vuint32 FLEXIO_CLOCK_GATE:1;     /* FlexIO Clock Gating */
    vuint32 SAI_SDID_PCTL:1;         /* SAI0 and SAI1 clock gating */
    vuint32 _unused_6:1;             /* Reserved */
    vuint32 _unused_7:24;            /* Reserved */
    vuint32 HL:1;                    /* Hard Lock */
  } B;
} CONFIGURATION_GPR_CONFIG_REG6_tag;

typedef union CONFIGURATION_GPR_CONFIG_RAMPR_union_tag { /* Configuration RAMPR Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:5;             /* Reserved */
    vuint32 SECURE_SIZE:16;          /* Secure Size */
    vuint32 _unused_21:9;            /* Reserved */
    vuint32 SOFT_LOCK:1;             /* Soft Lock */
    vuint32 HARD_LOCK:1;             /* Hard Lock */
  } B;
} CONFIGURATION_GPR_CONFIG_RAMPR_tag;

typedef union CONFIGURATION_GPR_CONFIG_CFPRL_union_tag { /* Configuration CFPRL Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:13;            /* Reserved */
    vuint32 SECURE_SIZE:8;           /* Secure Size */
    vuint32 _unused_21:9;            /* Reserved */
    vuint32 SOFT_LOCK:1;             /* Soft Lock */
    vuint32 HARD_LOCK:1;             /* Hard Lock */
  } B;
} CONFIGURATION_GPR_CONFIG_CFPRL_tag;

typedef union CONFIGURATION_GPR_CONFIG_CFPRH_union_tag { /* Configuration CFPRH Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:13;            /* Reserved */
    vuint32 SECURE_SIZE:8;           /* Secure Size */
    vuint32 _unused_21:9;            /* Reserved */
    vuint32 SOFT_LOCK:1;             /* Soft Lock */
    vuint32 HARD_LOCK:1;             /* Hard Lock */
  } B;
} CONFIGURATION_GPR_CONFIG_CFPRH_tag;

typedef union CONFIGURATION_GPR_CONFIG_DFPR_union_tag { /* Configuration DFPR Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:13;            /* Reserved */
    vuint32 SECURE_SIZE:8;           /* Secure Size */
    vuint32 _unused_21:9;            /* Reserved */
    vuint32 SOFT_LOCK:1;             /* Soft Lock */
    vuint32 HARD_LOCK:1;             /* Hard Lock */
  } B;
} CONFIGURATION_GPR_CONFIG_DFPR_tag;

typedef union CONFIGURATION_GPR_CONFIG_NVM_TESTMODE_union_tag { /* Configuration NVM Testmode Register */
  vuint32 R;
  struct {
    vuint32 NVM_TESTMODE:1;          /* NVM Testmode Enable */
    vuint32 _unused_1:31;            /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_NVM_TESTMODE_tag;

typedef union CONFIGURATION_GPR_CONFIG_PE_LOCK_union_tag { /* Configuration PE Lock Register */
  vuint32 R;
  struct {
    vuint32 _unused_0:12;            /* Reserved */
    vuint32 PE_LOCK_BLOCK_0:1;       /* PE Lock for Block 0 */
    vuint32 PE_LOCK_BLOCK_1:1;       /* PE Lock for Block 1 */
    vuint32 PE_LOCK_BLOCK_2:1;       /* PE Lock for Block 2 */
    vuint32 PE_LOCK_BLOCK_3:1;       /* PE Lock for Block 0 */
    vuint32 PE_LOCK_BLOCK_4:1;       /* PE Lock for Block 4 */
    vuint32 PE_LOCK_BLOCK_5:1;       /* PE Lock for Block 5 */
    vuint32 PE_LOCK_UTEST:1;         /* PE Lock for UTEST */
    vuint32 _unused_19:13;           /* Reserved */
  } B;
} CONFIGURATION_GPR_CONFIG_PE_LOCK_tag;

typedef union CONFIGURATION_GPR_CONFIG_RAMPR_ALT_union_tag { /* Configuration RAMPR_ALT Register */
  vuint32 R;
  struct {
    vuint32 INVERT_VALUE_RAMPR:32;   /* Invert Value RAMPR */
  } B;
} CONFIGURATION_GPR_CONFIG_RAMPR_ALT_tag;

typedef union CONFIGURATION_GPR_CONFIG_CFPRL_ALT_union_tag { /* Configuration CFPRL_ALT Register */
  vuint32 R;
  struct {
    vuint32 INVERT_VALUE_CFPRAB:32;  /* Invert Value CFPRAB */
  } B;
} CONFIGURATION_GPR_CONFIG_CFPRL_ALT_tag;

typedef union CONFIGURATION_GPR_CONFIG_CFPRH_ALT_union_tag { /* Configuration CFPRH_ALT Register */
  vuint32 R;
  struct {
    vuint32 INVERT_VALUE_CFPRP:32;   /* Invert Value CFPRP */
  } B;
} CONFIGURATION_GPR_CONFIG_CFPRH_ALT_tag;

typedef union CONFIGURATION_GPR_CONFIG_DFPR_ALT_union_tag { /* Configuration DFPR_ALT Register */
  vuint32 R;
  struct {
    vuint32 INVERT_VALUE_DFPR:32;    /* Invert Value CFPRP */
  } B;
} CONFIGURATION_GPR_CONFIG_DFPR_ALT_tag;

typedef union CONFIGURATION_GPR_CONFIG_REG_GPR_union_tag { /* Configuration REG_GPR Register */
  vuint32 R;
  struct {
    vuint32 FIRC_DIV_SEL:2;          /* FIRC Divider */
    vuint32 _unused_2:27;            /* Reserved */
    vuint32 APP_CORE_ACC:3;          /* FIRC Divider */
  } B;
} CONFIGURATION_GPR_CONFIG_REG_GPR_tag;

struct CONFIGURATION_GPR_tag {
  uint8 CONFIGURATION_GPR_reserved0[28];
  CONFIGURATION_GPR_CONFIG_REG0_tag CONFIG_REG0; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG1_tag CONFIG_REG1; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG2_tag CONFIG_REG2; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG3_tag CONFIG_REG3; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG4_tag CONFIG_REG4; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG5_tag CONFIG_REG5; /* General Purpose Configuration Register 0 */
  CONFIGURATION_GPR_CONFIG_REG6_tag CONFIG_REG6; /* General Purpose Configuration Register 6 */
  CONFIGURATION_GPR_CONFIG_RAMPR_tag CONFIG_RAMPR; /* Configuration RAMPR Register */
  CONFIGURATION_GPR_CONFIG_CFPRL_tag CONFIG_CFPRL; /* Configuration CFPRL Register */
  CONFIGURATION_GPR_CONFIG_CFPRH_tag CONFIG_CFPRH; /* Configuration CFPRH Register */
  CONFIGURATION_GPR_CONFIG_DFPR_tag CONFIG_DFPR; /* Configuration DFPR Register */
  CONFIGURATION_GPR_CONFIG_NVM_TESTMODE_tag CONFIG_NVM_TESTMODE; /* Configuration NVM Testmode Register */
  uint8 CONFIGURATION_GPR_reserved1[4];
  CONFIGURATION_GPR_CONFIG_PE_LOCK_tag CONFIG_PE_LOCK; /* Configuration PE Lock Register */
  CONFIGURATION_GPR_CONFIG_RAMPR_ALT_tag CONFIG_RAMPR_ALT; /* Configuration RAMPR_ALT Register */
  CONFIGURATION_GPR_CONFIG_CFPRL_ALT_tag CONFIG_CFPRL_ALT; /* Configuration CFPRL_ALT Register */
  CONFIGURATION_GPR_CONFIG_CFPRH_ALT_tag CONFIG_CFPRH_ALT; /* Configuration CFPRH_ALT Register */
  CONFIGURATION_GPR_CONFIG_DFPR_ALT_tag CONFIG_DFPR_ALT; /* Configuration DFPR_ALT Register */
  CONFIGURATION_GPR_CONFIG_REG_GPR_tag CONFIG_REG_GPR; /* Configuration REG_GPR Register */
};

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/


/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

#endif /* (SAFETY_BASE_S32K3XX == 1) */

#ifdef __cplusplus
}
#endif

#endif /* SAFETY_BASE_S32K3XX_SAF_H */

/** @} */
