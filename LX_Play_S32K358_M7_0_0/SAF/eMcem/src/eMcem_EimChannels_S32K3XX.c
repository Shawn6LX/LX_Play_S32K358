/**
*   @file    eMcem_EimChannels_S32K3XX.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific EIM channels source.
*   @details Contains specific EIM error channels data for eMcem module.
*
*   @addtogroup EMCEM_COMPONENT
*   @{
*/
/*==================================================================================================
*   Project              : S32_SPD
*   Platform             : CORTEXM
*
*   SW Version           : 1.0.6
*   Build Version        : S32_SAF_1_0_6_20250818
*
*   Copyright 2020-2025 NXP
*   NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be
*   used strictly in accordance with the applicable license terms. By expressly accepting
*   such terms or by downloading, installing, activating and/or otherwise using
*   the software, you are agreeing that you have read, and that you agree to
*   comply with and are bound by, such license terms. If you do not agree to
*   be bound by the applicable license terms, then you may not retain,
*   install, activate or otherwise use the software.
==================================================================================================*/

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
* 1) system and project includes
* 2) needed interfaces from external units
* 3) internal and external interfaces from this unit
==================================================================================================*/
#include "eMcem_EimChannels_S32K3XX.h"
#include "eMcem_Eim_Types.h"
#include "SafetyBase.h"
#include "SchM_eMcem.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_EIMCHANNELS_S32K3XX_SW_MAJOR_VERSION_C               1
#define EMCEM_EIMCHANNELS_S32K3XX_SW_MINOR_VERSION_C               0
#define EMCEM_EIMCHANNELS_S32K3XX_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_EIMCHANNELS_S32K3XX_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3XX_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_EIMCHANNELS_S32K3XX_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_EimChannels_S32K3XX.c and S32_SPD version are different"
#endif

/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/


/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
#if( ( SAFETY_BASE_S32K364 == 0 ) && ( SAFETY_BASE_S32K366 == 0 ) && ( SAFETY_BASE_S32K374 == 0 ) && ( SAFETY_BASE_S32K376 == 0 ) && \
     ( SAFETY_BASE_S32K394 == 0 ) && ( SAFETY_BASE_S32K396 == 0 ) \
   )

#define EMCEM_START_SEC_CONST_UNSPECIFIED
#include "eMcem_MemMap.h"

/* EIM channels descriptors. Contains EIM instance address and CHKBIT, DATA bit widths */
const eMcem_Eim_DescriptorType eMcem_Eim_arrDescriptors[EMCEM_EIM_INSTANCE_COUNT] =
{
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
   )
    {
        &EIM_0,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        {
           44U, 128U, 104U, 128U, 128U,  44U, 128U, 104U,
          128U, 128U,  64U,  32U,  32U,  64U,  32U,  32U,
           30U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,  14U,  16U,  28U,
           28U,  28U,   8U,   8U,   8U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_1,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        {
           44U, 128U, 104U, 128U, 128U,   0U,   0U,   0U,
            0U,   0U,  64U,  32U,  32U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,   0U,   0U,   0U,
            0U,   0U,   8U,   8U,   8U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_2,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        {
#if( ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K358 == 1 ) )
           64U,  64U,  64U,  64U,   0U,  60U,   0U,  60U,
#else
           64U,  64U,  64U,  64U,   0U,  60U, 188U,  60U,
#endif
           60U,  60U,  60U,  60U, 188U, 188U, 188U,  60U,
            0U,  60U,  60U,  60U,  60U,  60U,   0U, 188U,
            0U,   0U,   6U,   4U,   6U,  28U,  18U,  18U
        },
        {
            8U,   8U,   8U,   8U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    }
#elif( ( SAFETY_BASE_S32K388 == 1 ) )
    {
        &EIM_0,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        {
           44U, 128U, 104U, 128U, 128U,  44U, 128U, 104U,
          128U, 128U,  64U,  32U,  32U,  64U,  32U,  32U,
           30U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,  14U,  16U,  28U,
           28U,  28U,   8U,   8U,   8U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_1,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        {
           44U, 128U, 104U, 128U, 128U,  44U, 128U, 104U,
          128U, 128U,  64U,  32U,  32U,  64U,  32U,  32U,
           30U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,  14U,  16U,  28U,
           28U,  28U,   8U,   8U,   8U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_2,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        {
           64U,  64U,  64U,  64U,  60U,  60U,   0U,  60U,
           60U,  60U,  60U,  60U,  60U,  60U,  60U,  60U,
           60U,  60U,  60U,  60U,  60U,  60U, 188U, 188U,
          188U, 188U,   8U,   6U,  14U,  28U,  18U,  16U
        },
        {
            8U,   8U,   8U,   8U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_3,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_03,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_03,
        {
           60U,  60U,  64U,  64U,  60U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
            0U,   0U,   8U,   8U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    }
#elif( SAFETY_BASE_S32K389 == 1 )
    {
        &EIM_0,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        {
           44U, 128U, 104U, 128U, 128U,  44U, 128U, 104U,
          128U, 128U,  64U,  32U,  32U,  64U,  32U,  32U,
           30U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,  14U,  16U,  28U,
           28U,  28U,   8U,   8U,   8U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_1,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_01,
        {
           44U, 128U, 104U, 128U, 128U,  44U, 128U, 104U,
          128U, 128U,  64U,  32U,  32U,  64U,  32U,  32U,
           30U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
           14U,  16U,  28U,  28U,  28U,  14U,  16U,  28U,
           28U,  28U,   8U,   8U,   8U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_2,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_02,
        {
           64U,  64U,  64U,  64U,  60U,  60U,  0U,   60U,
           60U,  60U,  60U,  60U,  60U,  60U,  60U,  60U,
           60U,  60U,  60U,  60U,  60U,  60U, 188U, 188U,
          188U, 188U,  14U,   8U,  14U,  28U,  18U,  16U
        },
        {
            8U,   8U,   8U,   8U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    },
    {
        &EIM_3,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_03,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_03,
        {
           60U,  60U,  64U,  64U,  60U,  60U,  64U,  32U,
           32U,  32U,  32U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        },
        {
            0U,   0U,   8U,   8U,   0U,   0U,   8U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
    }
#else /* S32K310, S32K311, S32K312, S32K314, S32K322, S32K324, S32K341, S32K342, S32K344 */
    {
        &EIM,
        &SchM_Enter_eMcem_EMCEM_EXCLUSIVE_AREA_00,
        &SchM_Exit_eMcem_EMCEM_EXCLUSIVE_AREA_00,
#if( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
        {
           64U,   0U,  64U,  44U, 128U, 104U, 128U, 128U,
            0U,   0U,   0U,   0U,   0U,  64U,  32U,  32U,
            0U,   0U,   0U,   0U, 188U,  60U,  60U,  60U,
            0U,  60U,   0U,   0U,  24U,  18U,  18U,   0U
        },
        {
            8U,   0U,   8U,  14U,  16U,  28U,  28U,  28U,
            0U,   0U,   0U,   0U,   0U,   8U,   8U,   8U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
        {
           64U,   0U,  64U,  44U, 128U, 104U, 128U, 128U,
           44U, 128U, 104U, 128U, 128U,  64U,  32U,  32U,
           64U,  32U,  32U, 188U, 188U,  60U,  60U,  60U,
           60U,  60U,  60U,  30U,  24U,  18U,  18U,   0U
        },
        {
            8U,   0U,   8U,  14U,  16U,  28U,  28U,  28U,
           14U,  16U,  28U,  28U,  28U,   8U,   8U,   8U,
            8U,   8U,   8U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
#else /* S32K314, S32K324, S32K344 */
        {
           64U,  64U,  64U,  44U, 128U, 104U, 128U, 128U,
           44U, 128U, 104U, 128U, 128U,  64U,  32U,  32U,
           64U,  32U,  32U, 188U, 188U,  60U,  60U,  60U,
           60U,  60U,  60U,  30U,  24U,  18U,  18U,   0U
        },
        {
            8U,   8U,   8U,  14U,  16U,  28U,  28U,  28U,
           14U,  16U,  28U,  28U,  28U,   8U,   8U,   8U,
            8U,   8U,   8U,   0U,   0U,   0U,   0U,   0U,
            0U,   0U,   0U,   0U,   0U,   0U,   0U,   0U
        }
#endif
    }
#endif
};

#define EMCEM_STOP_SEC_CONST_UNSPECIFIED
#include "eMcem_MemMap.h"

#endif /* ( S32K364, S32K366, S32K374, S32K376, S32K394, S32K396 ) == 0 */

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/


/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/


/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/


/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#ifdef __cplusplus
}
#endif

/** @} */
