/**
*   @file    eMcem_ErmChannels_S32K3XX.c
*   @version 1.0.6
*
*   @brief   S32_SPD eMcem - Specific ERM channels source.
*   @details Contains specific ERM error channels data for eMcem module.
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
*   Copyright 2018-2025 NXP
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
#include "eMcem_ErmChannels_Ext.h"

/*==================================================================================================
*                              SOURCE FILE VERSION INFORMATION
==================================================================================================*/
#define EMCEM_ERMCHANNELS_S32K3XX_SW_MAJOR_VERSION_C               1
#define EMCEM_ERMCHANNELS_S32K3XX_SW_MINOR_VERSION_C               0
#define EMCEM_ERMCHANNELS_S32K3XX_SW_PATCH_VERSION_C               6

/*==================================================================================================
*                                     FILE VERSION CHECKS
==================================================================================================*/
/* Check if current file and S32_SPD version header file are of the same software version */
#if ((EMCEM_ERMCHANNELS_S32K3XX_SW_MAJOR_VERSION_C != S32_SAF_SW_MAJOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3XX_SW_MINOR_VERSION_C != S32_SAF_SW_MINOR_VERSION) || \
     (EMCEM_ERMCHANNELS_S32K3XX_SW_PATCH_VERSION_C != S32_SAF_SW_PATCH_VERSION))
    #error "Software Version Numbers of eMcem_ErmChannels_S32K3XX.c and S32_SPD version are different"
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

#define EMCEM_START_SEC_CONST_8
#include "eMcem_MemMap.h"

/* Channel count per each instance */
const uint8 au8ChannelsPerInstance[EMCEM_ERM_INSTANCE_COUNT] =
{
#if( SAFETY_BASE_S32K389 == 1 )
    22U,
#else
    20U,
#endif
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
     )
    20U
#endif
};

#define EMCEM_STOP_SEC_CONST_8
#include "eMcem_MemMap.h"

#define EMCEM_START_SEC_CONST_32
#include "eMcem_MemMap.h"

/* Array of ERM instance base addresses */
const uint32 au32InstanceBaseAddr[EMCEM_ERM_INSTANCE_COUNT] =
{
    0x4025C000UL, /* EMCEM_ERM_0_BASE */
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) || ( SAFETY_BASE_S32K389 == 1 ) \
    )
    0x4000C000UL  /* EMCEM_ERM_1_BASE */
#endif
};

/* Arrays of provided info per channel */
const uint32 au32SCStatusProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
    )
    0xC3DFFFFFUL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K388 == 1 )
    0xFFDFFFFFUL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K389 == 1 )
    0xFF7FFFFFUL,
    0x0000033FUL
#elif( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    0x00071C3DUL
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
    0x000FFFFDUL
#else /* S32K314, S32K324, S32K344 */
    0x000FFFFFUL
#endif
};

const uint32 au32NCStatusProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) \
    )
    0xC3DFFFFFUL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K388 == 1 )
    0xFFDFFFFFUL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K389 == 1 )
    0xFF7FFFFFUL,
    0x0000033FUL
#elif( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    0x00071C3DUL
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
    0x000FFFFDUL
#else /* S32K314, S32K324, S32K344 */
    0x000FFFFFUL
#endif
};

const uint32 au32AddrProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) \
   )
    0xC01FFC03UL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K389 == 1 )
    0x007FFC03UL,
    0x0000033FUL
#elif( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    0x00071C01UL
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
    0x000FFC01UL
#else /* S32K314, S32K324, S32K344 */
    0x000FFC03UL
#endif
};

const uint32 au32SynProvidedMask[EMCEM_ERM_MASK_SIZE] =
{
#if( ( SAFETY_BASE_S32K328 == 1 ) || ( SAFETY_BASE_S32K338 == 1 ) || ( SAFETY_BASE_S32K348 == 1 ) || ( SAFETY_BASE_S32K356 == 1 ) || \
     ( SAFETY_BASE_S32K358 == 1 ) || ( SAFETY_BASE_S32K388 == 1 ) \
   )
    0xC011FC03UL,
    0x000000EFUL
#elif( SAFETY_BASE_S32K389 == 1 )
    0x0061FC03UL,
    0x0000033FUL
#elif( ( SAFETY_BASE_S32K310 == 1 ) || ( SAFETY_BASE_S32K311 == 1 ) || ( SAFETY_BASE_S32K312 == 1 ) )
    0x00011C01UL
#elif( ( SAFETY_BASE_S32K322 == 1 ) || ( SAFETY_BASE_S32K341 == 1 ) || ( SAFETY_BASE_S32K342 == 1 ) )
    0x0001FC01UL
#else /* S32K314, S32K324, S32K344 */
    0x0001FC03UL
#endif
};

#if ( SAFETY_BASE_S32K389 == 1 )
/**
 * @brief Variable for address translation for S32K389 ERM_0 channels 17-20.
 *
 * @note  Used to translate reported Physical Address (reported by ERM) into
 *        System Logical Address.
 *
 * @note For more information please see:
 *       S32K3xx Reference Manual, Rev. 10 RC, 2025-03-08
 *       Table 295. ECC error address remapping (S32K389)
 */
const uint32 au32AddrTransOffsetPfc0[16U] =
{
                    /* Physical addr -> System logical addr */
    0x00000000UL,   /* 0x000x_xxxx   -> N/A */
    0x00000000UL,   /* 0x001x_xxxx   -> N/A */
    0x00000000UL,   /* 0x002x_xxxx   -> N/A */
    0x00000000UL,   /* 0x003x_xxxx   -> N/A */
    0x00200000UL,   /* 0x004x_xxxx   -> 0x006x_xxxx */
    0x00200000UL,   /* 0x005x_xxxx   -> 0x007x_xxxx */
    0x00200000UL,   /* 0x006x_xxxx   -> 0x008x_xxxx */
    0x00200000UL,   /* 0x007x_xxxx   -> 0x009x_xxxx */
    0x00400000UL,   /* 0x008x_xxxx   -> 0x00Cx_xxxx */
    0x00400000UL,   /* 0x009x_xxxx   -> 0x00Dx_xxxx */
    0x00400000UL,   /* 0x00Ax_xxxx   -> 0x00Ex_xxxx */
    0x00400000UL,   /* 0x00Bx_xxxx   -> 0x00Fx_xxxx */
    0x00000000UL,   /* 0x00Cx_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Dx_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Ex_xxxx   -> N/A */
    0x00000000UL    /* 0x00Fx_xxxx   -> N/A */
};

const uint32 au32AddrTransOffsetPfc1[16U] =
{
                    /* Physical addr -> System logical addr */
    0x00000000UL,   /* 0x000x_xxxx   -> N/A */
    0x00000000UL,   /* 0x001x_xxxx   -> N/A */
    0x00000000UL,   /* 0x002x_xxxx   -> N/A */
    0x00000000UL,   /* 0x003x_xxxx   -> N/A */
    0x00000000UL,   /* 0x004x_xxxx   -> 0x006x_xxxx */
    0x00000000UL,   /* 0x005x_xxxx   -> 0x007x_xxxx */
    0x00400000UL,   /* 0x006x_xxxx   -> 0x008x_xxxx */
    0x00400000UL,   /* 0x007x_xxxx   -> 0x009x_xxxx */
    0x00000000UL,   /* 0x008x_xxxx   -> N/A */
    0x00000000UL,   /* 0x009x_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Ax_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Bx_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Cx_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Dx_xxxx   -> N/A */
    0x00000000UL,   /* 0x00Ex_xxxx   -> N/A */
    0x00000000UL    /* 0x00Fx_xxxx   -> N/A */

};
#endif

#define EMCEM_STOP_SEC_CONST_32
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
