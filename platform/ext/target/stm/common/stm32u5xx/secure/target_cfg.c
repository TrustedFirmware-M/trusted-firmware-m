/*
 * Copyright (c) 2018-2024, Arm Limited
 * Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon
 * company) or an affiliate of Cypress Semiconductor Corporation. All rights
 * reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "tfm_hal_device_header.h"
#include "target_cfg.h"
#ifdef FLOW_CONTROL
#include "target_flowcontrol.h"
#else
/* dummy definitions */
extern volatile uint32_t uFlowStage;
#define FLOW_CONTROL_STEP(C,B,A) ((void)0)
#define FLOW_CONTROL_CHECK(B,A) ((void)0)
#define FLOW_STAGE_CFG          (0x0)
#define FLOW_STAGE_CHK          (0x1)
#endif /* FLOW_CONTROL */
#include "Driver_MPC.h"
#include "region_defs.h"
#include "tfm_plat_defs.h"
/*  fix me to move to a CMSIS driver */
#include "stm32u5xx_hal.h"
#include <stdio.h>
#include "region.h"

#define SCB_AIRCR_WRITE_MASK    (0x5FAUL << SCB_AIRCR_VECTKEY_Pos)
#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof(arr[0]))

volatile uint32_t uFlowStage;
/* The section names come from the scatter file */
REGION_DECLARE(Load$$LR$$, LR_NS_PARTITION, $$Base);
REGION_DECLARE(Load$$LR$$, LR_VENEER, $$Base);
REGION_DECLARE(Load$$LR$$, LR_VENEER, $$Limit);
REGION_DECLARE(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_APP_RW_STACK_END, $$Base);

#define NON_SECURE_BASE (uint32_t) &REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base)
#define NON_SECURE_LIMIT (uint32_t)(FLASH_BASE_NS + FLASH_TOTAL_SIZE - 1)
#define VENEER_BASE (uint32_t) &REGION_NAME(Load$$LR$$, LR_VENEER, $$Base)
#define VENEER_LIMIT (uint32_t) &REGION_NAME(Load$$LR$$, LR_VENEER, $$Limit)

const struct memory_region_limits memory_regions =
{
  .non_secure_code_start =
  (uint32_t) &REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base),

  .non_secure_partition_base =
  NON_SECURE_BASE,

  .non_secure_partition_limit =
  NON_SECURE_LIMIT,

  .veneer_base =
  VENEER_BASE,

  .veneer_limit =
  VENEER_LIMIT,
};

#define TFM_NS_REGION_CODE      0
#define TFM_NS_REGION_DATA_1    1
#define TFM_NS_REGION_DATA_2    2
#define TFM_NS_REGION_VENEER    3
#define TFM_NS_REGION_PERIPH_1  4
#define TFM_NS_REGION_PERIPH_2  5
#define TFM_NS_REGION_OSPI2     6 /* allow non secure access to memory mapped external Flash memory */

/* Define Peripherals NS address range for the platform */
#define PERIPHERALS_BASE_NS_START (PERIPH_BASE_NS)
#define PERIPHERALS_BASE_NS_END   (0x4FFFFFFF)

const struct sau_cfg_t sau_init_cfg[] = {
    /* Configures SAU regions to be non-secure */
    {
        TFM_NS_REGION_CODE,
        NON_SECURE_BASE,
        NON_SECURE_LIMIT,
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R0,
        FLOW_CTRL_SAU_EN_R0,
        FLOW_STEP_SAU_CH_R0,
        FLOW_CTRL_SAU_CH_R0,
#endif /* FLOW_CONTROL */
    },
    {
        TFM_NS_REGION_DATA_1,
        NS_DATA_START,
        NS_DATA_LIMIT,
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R1,
        FLOW_CTRL_SAU_EN_R1,
        FLOW_STEP_SAU_CH_R1,
        FLOW_CTRL_SAU_CH_R1,
#endif /* FLOW_CONTROL */
    },
    {
        TFM_NS_REGION_DATA_2,
        SRAM3_BASE_NS,
        (SRAM4_BASE_NS + _SRAM4_SIZE_MAX - 1),
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R2,
        FLOW_CTRL_SAU_EN_R2,
        FLOW_STEP_SAU_CH_R2,
        FLOW_CTRL_SAU_CH_R2,
#endif /* FLOW_CONTROL */
    },
    /* Configures veneers region to be non-secure callable */
    {
        TFM_NS_REGION_VENEER,
        VENEER_BASE,
        VENEER_LIMIT,
        TFM_TRUE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R3,
        FLOW_CTRL_SAU_EN_R3,
        FLOW_STEP_SAU_CH_R3,
        FLOW_CTRL_SAU_CH_R3,
#endif /* FLOW_CONTROL */
    },
    /* Configure the peripherals space */
    {
        TFM_NS_REGION_PERIPH_1,
        PERIPHERALS_BASE_NS_START,
        PERIPHERALS_BASE_NS_END,
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R4,
        FLOW_CTRL_SAU_EN_R4,
        FLOW_STEP_SAU_CH_R4,
        FLOW_CTRL_SAU_CH_R4,
#endif /* FLOW_CONTROL */
    },
    /* Configure the peripherals space 2 to access package information */
    {
        TFM_NS_REGION_PERIPH_2,
        PACKAGE_BASE,
        (PACKAGE_BASE + 0xfff),
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R5,
        FLOW_CTRL_SAU_EN_R5,
        FLOW_STEP_SAU_CH_R5,
        FLOW_CTRL_SAU_CH_R5,
#endif /* FLOW_CONTROL */
    },
#ifdef EXTERNAL_FLASH
    {
        TFM_NS_REGION_OSPI2,
        OSPI_FLASH_BASE_ADDRESS,
        OSPI_FLASH_BASE_ADDRESS + OSPI_FLASH_TOTAL_SIZE - 1,
        TFM_FALSE,
#ifdef FLOW_CONTROL
        FLOW_STEP_SAU_EN_R6,
        FLOW_CTRL_SAU_EN_R6,
        FLOW_STEP_SAU_CH_R6,
        FLOW_CTRL_SAU_CH_R6,
#endif /* FLOW_CONTROL */
    },
#endif  /* EXTERNAL_FLASH */
};
#ifdef TFM_DEV_MODE
static __IO int once=0;
void Error_Handler(void)
{
	/* Reset the system */
    while(once==0);
}
#else
void Error_Handler(void)
{
	/* Reset the system */
    NVIC_SystemReset();
}
#endif

enum tfm_plat_err_t enable_fault_handlers(void)
{
  NVIC_SetPriority(SecureFault_IRQn, 0);
  /* Enables BUS, MEM, USG and Secure faults */
  SCB->SHCSR |= SCB_SHCSR_USGFAULTENA_Msk
                | SCB_SHCSR_BUSFAULTENA_Msk
                | SCB_SHCSR_MEMFAULTENA_Msk
                | SCB_SHCSR_SECUREFAULTENA_Msk;
  return TFM_PLAT_ERR_SUCCESS;

}

/*----------------- NVIC interrupt target state to NS configuration ----------*/
enum tfm_plat_err_t nvic_interrupt_target_state_cfg(void)
{
  /* Target every interrupt to NS; unimplemented interrupts will be WI */
  for (uint8_t i = 0; i < sizeof(NVIC->ITNS) / sizeof(NVIC->ITNS[0]); i++)
  {
    NVIC->ITNS[i] = 0xFFFFFFFF;
  }
  return TFM_PLAT_ERR_SUCCESS;
}
/*----------------- Configures the system reset request properties ----------*/
enum tfm_plat_err_t system_reset_cfg(void)
{
  uint32_t reg_value = SCB->AIRCR;

  /* Clear VECTKEY field before writing the key value */
  reg_value &= ~(uint32_t)SCB_AIRCR_VECTKEY_Msk;

  /* Allow system reset request from secure state only */
  reg_value |= (uint32_t)(SCB_AIRCR_WRITE_MASK | SCB_AIRCR_SYSRESETREQS_Msk);

  SCB->AIRCR = reg_value;

  return TFM_PLAT_ERR_SUCCESS;
}

/*----------------- NVIC interrupt enabling for S peripherals ----------------*/
enum tfm_plat_err_t nvic_interrupt_enable(void)
{
  /* Check TAMP_IRQn has highest prio (0) and is enabled  */
  if ((NVIC_GetPriority(TAMP_IRQn) > 0) || !(NVIC_GetEnableIRQ(TAMP_IRQn)))
       return TFM_PLAT_ERR_SYSTEM_ERR;
  /* Fix Priority and Enable interruption handled, other interrupt prio must be above 0 */
  NVIC_SetPriority(GTZC_IRQn, 1);
  NVIC_EnableIRQ(GTZC_IRQn);
  return TFM_PLAT_ERR_SUCCESS;
}
/*----------------- GPIO Pin mux configuration for non secure --------------- */
/*  set all pin mux to un-secure */
void pinmux_init_cfg(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  GPIOA_S->SECCFGR = 0x0;
  GPIOB_S->SECCFGR = 0x0;
  GPIOC_S->SECCFGR = 0x0;
  GPIOD_S->SECCFGR = 0x0;
  GPIOE_S->SECCFGR = 0x0;
  GPIOF_S->SECCFGR = 0x0;
  GPIOG_S->SECCFGR = 0x0;
  GPIOH_S->SECCFGR = 0x0;
  GPIOI_S->SECCFGR = 0x0;

}
/*------------------- SAU/IDAU configuration functions -----------------------*/

void sau_and_idau_cfg(void)
{
  uint32_t i;
  uint32_t rnr;
  uint32_t rbar;
  uint32_t rlar;
  uint32_t rnr_reg;
  uint32_t rbar_reg;
  uint32_t rlar_reg;
  uint32_t ctrl_reg;

  /* configuration stage */
  if (uFlowStage == FLOW_STAGE_CFG)
  {
    SCB->NSACR = (SCB->NSACR & ~(SCB_NSACR_CP10_Msk | SCB_NSACR_CP11_Msk)) |
                 ((SCB_NSACR_CP10_11_VAL << SCB_NSACR_CP10_Pos) & (SCB_NSACR_CP10_Msk | SCB_NSACR_CP11_Msk));

    FPU->FPCCR = (FPU->FPCCR & ~(FPU_FPCCR_TS_Msk | FPU_FPCCR_CLRONRETS_Msk | FPU_FPCCR_CLRONRET_Msk)) |
                 ((FPU_FPCCR_TS_VAL        << FPU_FPCCR_TS_Pos) & FPU_FPCCR_TS_Msk) |
                 ((FPU_FPCCR_CLRONRETS_VAL << FPU_FPCCR_CLRONRETS_Pos) & FPU_FPCCR_CLRONRETS_Msk) |
                 ((FPU_FPCCR_CLRONRET_VAL  << FPU_FPCCR_CLRONRET_Pos) & FPU_FPCCR_CLRONRET_Msk);

    /* Disable SAU */
    TZ_SAU_Disable();

    for (i = 0; i < ARRAY_SIZE(sau_init_cfg); i++)
    {
      SAU->RNR = sau_init_cfg[i].RNR;
      SAU->RBAR = sau_init_cfg[i].RBAR & SAU_RBAR_BADDR_Msk;
      SAU->RLAR = (sau_init_cfg[i].RLAR & SAU_RLAR_LADDR_Msk) |
                  (sau_init_cfg[i].nsc ? SAU_RLAR_NSC_Msk : 0U) |
                  SAU_RLAR_ENABLE_Msk;

      /* Execution stopped if flow control failed */
      FLOW_CONTROL_STEP(uFlowProtectValue, sau_init_cfg[i].flow_step_enable,
                                           sau_init_cfg[i].flow_ctrl_enable);
    }

    /* Force memory writes before continuing */
    __DSB();
    /* Flush and refill pipeline with updated permissions */
    __ISB();
    /* Enable SAU */
    TZ_SAU_Enable();

    /* Execution stopped if flow control failed */
    FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_SAU_EN, FLOW_CTRL_SAU_EN);
  }
  /* verification stage */
  else
  {
    for (i = 0; i < ARRAY_SIZE(sau_init_cfg); i++)
    {
      SAU->RNR = sau_init_cfg[i].RNR;

      rnr = sau_init_cfg[i].RNR;
      rbar = sau_init_cfg[i].RBAR & SAU_RBAR_BADDR_Msk;
      rlar = (sau_init_cfg[i].RLAR & SAU_RLAR_LADDR_Msk) |
                  (sau_init_cfg[i].nsc ? SAU_RLAR_NSC_Msk : 0U) |
                  SAU_RLAR_ENABLE_Msk;

      rnr_reg = SAU->RNR;
      rbar_reg = SAU->RBAR;
      rlar_reg = SAU->RLAR;

      if ((rnr_reg != rnr) || (rbar_reg != rbar) || (rlar_reg != rlar))
      {
        /* FIX ME */
        while (1);
      }

      /* Execution stopped if flow control failed */
      FLOW_CONTROL_STEP(uFlowProtectValue, sau_init_cfg[i].flow_step_check,
                                           sau_init_cfg[i].flow_ctrl_check);
    }

    ctrl_reg = SAU->CTRL;
    if ((ctrl_reg && SAU_CTRL_ENABLE_Msk) != 1U)
    {
        /* FIX ME */
        while (1);
    }
    else
    {
      /* Execution stopped if flow control failed */
      FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_SAU_CH, FLOW_CTRL_SAU_CH);
    }

    /* Lock SAU config */
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    SYSCFG->CSLCKR |= SYSCFG_CSLCKR_LOCKSAU;
    FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_SAU_LCK, FLOW_CTRL_SAU_LCK);
    if (!(SYSCFG->CSLCKR &  SYSCFG_CSLCKR_LOCKSAU))
        Error_Handler();
    FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_SAU_LCK_CH, FLOW_CTRL_SAU_LCK_CH);

  }
}
#define MPCBB_BLOCK_SIZE GTZC_MPCBB_BLOCK_SIZE
#define MPCBB_SUPER_BLOCK_SIZE (GTZC_MPCBB_SUPERBLOCK_SIZE)
#define FLAG_NPRIV (1)
#define FLAG_NSEC (1<<1)
#define PAGE_SIZE FLASH_AREA_IMAGE_SECTOR_SIZE

/*
 * Derive MPCBB CFGLOCKR1/2 lock masks from a bank size.
 *
 * MPCBB_NSBLK is expanded multiple times inside each LOCK macro; this is
 * intentional so the LOCK macros remain usable in _Static_assert, which
 * requires integer constant expressions.
 *
 * MPCBB_LOCK2 evaluates to 0 when NSBLK <= 32: no super-blocks spill into
 * the range that CFGLOCKR2 covers (super-blocks 32-63), so nothing to lock.
 * Both macros saturate at 0xFFFFFFFF when all 32 bits are needed.
 */
#define MPCBB_NSBLK(size) ((size) / GTZC_MPCBB_SUPERBLOCK_SIZE)
#define MPCBB_LOCK1(size) \
    (MPCBB_NSBLK(size) >= 32u ? 0xFFFFFFFFu \
                              : (1u << MPCBB_NSBLK(size)) - 1u)
#define MPCBB_LOCK2(size) \
    (MPCBB_NSBLK(size) <= 32u ? 0u \
     : MPCBB_NSBLK(size) >= 64u ? 0xFFFFFFFFu \
     : (1u << (MPCBB_NSBLK(size) - 32u)) - 1u)

/* Boundary checks: exercise the known case points and guard against future
 * regressions. */
_Static_assert(MPCBB_LOCK1(12u * GTZC_MPCBB_SUPERBLOCK_SIZE) == 0xFFFu,
               "MPCBB_LOCK1: 12-block case (U585 SRAM1 192 KB)");
_Static_assert(MPCBB_LOCK1(32u * GTZC_MPCBB_SUPERBLOCK_SIZE) == 0xFFFFFFFFu,
               "MPCBB_LOCK1: 32-block saturation");
_Static_assert(MPCBB_LOCK2(32u * GTZC_MPCBB_SUPERBLOCK_SIZE) == 0u,
               "MPCBB_LOCK2: 32 blocks fit in CFGLOCKR1 alone");
_Static_assert(MPCBB_LOCK2(48u * GTZC_MPCBB_SUPERBLOCK_SIZE) == 0xFFFFu,
               "MPCBB_LOCK2: 48-block case (U5A5/U5G9 SRAM1 768 KB)");
_Static_assert(MPCBB_LOCK2(64u * GTZC_MPCBB_SUPERBLOCK_SIZE) == 0xFFFFFFFFu,
               "MPCBB_LOCK2: 64-block saturation");

/* Per-bank alignment and coverage guards. These fire at build time if a
 * future HAL header introduces a size that is not an exact multiple of the
 * super-block granularity (would silently truncate the mask) or that exceeds
 * 64 super-blocks (CFGLOCKR1 + CFGLOCKR2 together cannot cover more). */
_Static_assert(SRAM1_SIZE % GTZC_MPCBB_SUPERBLOCK_SIZE == 0,
               "SRAM1_SIZE not a multiple of super-block size");
_Static_assert(SRAM2_SIZE % GTZC_MPCBB_SUPERBLOCK_SIZE == 0,
               "SRAM2_SIZE not a multiple of super-block size");
_Static_assert(SRAM3_SIZE % GTZC_MPCBB_SUPERBLOCK_SIZE == 0,
               "SRAM3_SIZE not a multiple of super-block size");
_Static_assert(SRAM4_SIZE % GTZC_MPCBB_SUPERBLOCK_SIZE == 0,
               "SRAM4_SIZE not a multiple of super-block size");
_Static_assert(MPCBB_NSBLK(SRAM1_SIZE) <= 64u,
               "SRAM1 exceeds 64 super-blocks; CFGLOCKR1+CFGLOCKR2 cannot cover it fully");
_Static_assert(MPCBB_NSBLK(SRAM2_SIZE) <= 64u,
               "SRAM2 exceeds 64 super-blocks; CFGLOCKR1+CFGLOCKR2 cannot cover it fully");
_Static_assert(MPCBB_NSBLK(SRAM3_SIZE) <= 64u,
               "SRAM3 exceeds 64 super-blocks; CFGLOCKR1+CFGLOCKR2 cannot cover it fully");
_Static_assert(MPCBB_NSBLK(SRAM4_SIZE) <= 32u,
               "SRAM4 exceeds 32 super-blocks; CFGLOCKR1 cannot cover it fully");
#if defined(SRAM5_BASE)
_Static_assert(SRAM5_SIZE % GTZC_MPCBB_SUPERBLOCK_SIZE == 0,
               "SRAM5_SIZE not a multiple of super-block size");
_Static_assert(MPCBB_NSBLK(SRAM5_SIZE) <= 64u,
               "SRAM5 exceeds 64 super-blocks; CFGLOCKR1+CFGLOCKR2 cannot cover it fully");
#endif /* SRAM5_BASE */

static void gtzc_config_sram(uint32_t base, uint32_t max_size, uint32_t off_start, uint32_t off_end, uint32_t flag);
static void gtzc_internal_flash_priv(uint32_t offset_start, uint32_t offset_end);

/*------------------- Memory configuration functions -------------------------*/
static void  gtzc_config_sram(uint32_t base, uint32_t max_size, uint32_t off_start, uint32_t off_end, uint32_t flag)
{
  /* by default SRAM is privileged secure */
  MPCBB_ConfigTypeDef MPCBB_desc;
  uint32_t secure_regwrite = 0xffffffff;
  uint32_t privilege_regwrite = 0xffffffff;
  uint32_t index;
  uint32_t block_start = (off_start) / (MPCBB_BLOCK_SIZE);
  uint32_t block_end =   ((off_end) + 1) / (MPCBB_BLOCK_SIZE);
  /*  Check alignment to avoid further problem  */
  if ((off_start & (MPCBB_BLOCK_SIZE - 1)) ||
     ((off_end & (MPCBB_BLOCK_SIZE - 1))!=(MPCBB_BLOCK_SIZE - 1)))
    Error_Handler();
  if (off_end >  (max_size-1))
    Error_Handler();

  if (HAL_GTZC_MPCBB_GetConfigMem(base, &MPCBB_desc) != HAL_OK)
  {
    Error_Handler();
  }
  /* compute index to start and to end */
  /* start and end index is on superblock */
  /* end index is highest superblock */
  for (index = 0; index < (max_size/MPCBB_BLOCK_SIZE); index++)
  {
    /* clean register on index aligned */
    if (!(index & 0x1f))
    {
      /* at index 0 */
      secure_regwrite = MPCBB_desc.AttributeConfig.MPCBB_SecConfig_array[index >> 5];
      privilege_regwrite = MPCBB_desc.AttributeConfig.MPCBB_PrivConfig_array[index >> 5];
    }
    if ((index >= block_start) && (index < block_end))
    {
      if (flag & FLAG_NSEC)
        /* clear bit to set as non secure */
        secure_regwrite &= ~(1 << (index & 0x1f));
      else
        /* set bit to set secure */
        secure_regwrite |= (1 << (index & 0x1f));

      if (flag & FLAG_NPRIV)
        /* clear bit to allow non privileged access */
        privilege_regwrite &=  ~(1 << (index & 0x1f));
      else
        /* set bit to set secure */
        privilege_regwrite |=  (1 << (index & 0x1f));

    }
    /* write register when 32 sub block are set  */
    if ((index & 0x1f) == 0x1f)
    {
      if (uFlowStage == FLOW_STAGE_CFG)
      {
        MPCBB_desc.AttributeConfig.MPCBB_SecConfig_array[index >> 5] = secure_regwrite;
        MPCBB_desc.AttributeConfig.MPCBB_PrivConfig_array[index >> 5] = privilege_regwrite;
      }
      else
      {
        if (MPCBB_desc.AttributeConfig.MPCBB_SecConfig_array[index >> 5] != secure_regwrite )
            Error_Handler();
        if (MPCBB_desc.AttributeConfig.MPCBB_PrivConfig_array[index >> 5] != privilege_regwrite)
            Error_Handler();
      }
    }
  }

  if ((uFlowStage == FLOW_STAGE_CFG) && (HAL_GTZC_MPCBB_ConfigMem(base, &MPCBB_desc) != HAL_OK))
    /* FIX ME */
    Error_Handler();

}

static void gtzc_internal_flash_priv(uint32_t offset_start, uint32_t offset_end)
{
  __IO uint32_t *PrivBB[8] = {&FLASH_S->PRIVBB1R1, &FLASH_S->PRIVBB1R2, &FLASH_S->PRIVBB1R3, &FLASH_S->PRIVBB1R4,
                              &FLASH_S->PRIVBB2R1, &FLASH_S->PRIVBB2R2, &FLASH_S->PRIVBB2R3, &FLASH_S->PRIVBB2R4};
  __IO uint32_t *ptr;
  uint32_t regwrite = 0x0;
  uint32_t index;
  uint32_t block_start = offset_start;
  uint32_t block_end =  offset_end;
  block_start = block_start / FLASH_AREA_IMAGE_SECTOR_SIZE;
  block_end = block_end / FLASH_AREA_IMAGE_SECTOR_SIZE ;
  /*  Check alignment to avoid further problem  */
  if (offset_start & (FLASH_AREA_IMAGE_SECTOR_SIZE - 1))
    Error_Handler();
  /*  1f is for 32 bits */
  for (index = block_start & ~0x1f; index < (8 << 5) ; index++) {
    /* clean register on index aligned */
    if (!(index & 0x1f)) {
      regwrite = 0x0;
    }
    if ((index >= block_start) && (index <= block_end)) {
      regwrite = regwrite | (1 << (index & 0x1f));
    }
    /* write register when 32 sub block are set or last block to set  */
    if ((index & 0x1f) == 0x1f) {
      ptr = (uint32_t *)PrivBB[index >> 5];
      if (uFlowStage == FLOW_STAGE_CFG)
        *ptr =  regwrite;
      else if (*ptr != regwrite)
        Error_Handler();
    }
  }
}

/* Override in the project to configure peripherals before TZSC lock. */
__WEAK void tfm_platform_gtzc_pre_lock_config(void)
{
}

void gtzc_init_cfg(void)
{
  uint32_t gtzc_periph_att;
  if (uFlowStage == FLOW_STAGE_CFG)
  {
      /* Check VTOR Is locked */
      if (!(SYSCFG->CSLCKR & SYSCFG_CSLCKR_LOCKSVTAIRCR))
          Error_Handler();
      FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_GTZC_VTOR_LCK, FLOW_CTRL_GTZC_VTOR_LCK);

      /* Enable GTZC clock */
      __HAL_RCC_GTZC1_CLK_ENABLE();
      __HAL_RCC_GTZC2_CLK_ENABLE();
      /* assume non secure ram is only in SRAM 1 , SRAM 2 is reserved for secure */
      gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (NS_DATA_START - NS_RAM_ALIAS(0)),
              (NS_DATA_START + NS_DATA_SIZE - 1) - NS_RAM_ALIAS(0), FLAG_NSEC | FLAG_NPRIV);
#if S_TOTAL_RAM1_SIZE != 0
      /*  is unpriv area ending in SRAM1 */
      if ((SRAM2_BASE > (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)))
      {
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (NS_DATA_START + NS_DATA_SIZE) - NS_RAM_ALIAS(0),
                  (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base) - SRAM1_BASE  -1, FLAG_NPRIV);
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base) - SRAM1_BASE,
                  SRAM1_SIZE - 1, 0);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, SRAM2_SIZE - 1, 0);
      }
      else
      {
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (NS_DATA_START + NS_DATA_SIZE) - NS_RAM_ALIAS(0), SRAM1_SIZE -1, FLAG_NPRIV);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
                  - SRAM2_BASE - 1, FLAG_NPRIV);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
                  - SRAM2_BASE, SRAM2_SIZE - 1, 0);
      }
#else
      /*   only SRAM2 is secure  */
      gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
              - SRAM2_BASE - 1, FLAG_NPRIV);
      gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
              -SRAM2_BASE, SRAM2_SIZE - 1, 0);
#endif
      gtzc_config_sram(SRAM3_BASE, SRAM3_SIZE, 0, SRAM3_SIZE -1, FLAG_NPRIV | FLAG_NSEC);
#if defined (SRAM5_BASE)
      gtzc_config_sram(SRAM5_BASE, SRAM5_SIZE, 0, SRAM5_SIZE -1, FLAG_NPRIV | FLAG_NSEC);
#endif /* SRAM5_BASE */
      gtzc_config_sram(SRAM4_BASE, SRAM4_SIZE, 0, SRAM4_SIZE -1, FLAG_NPRIV | FLAG_NSEC);

      GTZC_MPCBB1_S->CFGLOCKR1=MPCBB_LOCK1(SRAM1_SIZE);
      GTZC_MPCBB2_S->CFGLOCKR1=MPCBB_LOCK1(SRAM2_SIZE);
      GTZC_MPCBB3_S->CFGLOCKR1=MPCBB_LOCK1(SRAM3_SIZE);
#if defined (SRAM5_BASE)
      GTZC_MPCBB5_S->CFGLOCKR1=MPCBB_LOCK1(SRAM5_SIZE);
#endif /* SRAM5_BASE */
      GTZC_MPCBB4_S->CFGLOCKR1=MPCBB_LOCK1(SRAM4_SIZE);
/* Capability guard: defined on parts whose MPCBB has CFGLOCKR2 (banks > 512 KB). */
#if defined(GTZC_MPCBB_CFGLOCKR2_SPLCK32_Msk)
      GTZC_MPCBB1_S->CFGLOCKR2=MPCBB_LOCK2(SRAM1_SIZE);
      GTZC_MPCBB2_S->CFGLOCKR2=MPCBB_LOCK2(SRAM2_SIZE);
      GTZC_MPCBB3_S->CFGLOCKR2=MPCBB_LOCK2(SRAM3_SIZE);
#if defined (SRAM5_BASE)
      GTZC_MPCBB5_S->CFGLOCKR2=MPCBB_LOCK2(SRAM5_SIZE);
#endif /* SRAM5_BASE */
#endif /* GTZC_MPCBB_CFGLOCKR2_SPLCK32_Msk */
      /* privileged secure internal flash */
      gtzc_internal_flash_priv(0x0, (uint32_t)(&REGION_NAME(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base)) - FLASH_BASE_S - 1);

#ifdef EXTERNAL_FLASH
      /* Allow non secure access to memory mapped external Flash memory */
      MPCWM_ConfigTypeDef OSPI_MPCWM_Desc;

      /* Completly open mapped Flash memory on OCTOSPI2 for NonSecure/NonPrivileged access */
      OSPI_MPCWM_Desc.AreaId = GTZC_TZSC_MPCWM_ID1;
      OSPI_MPCWM_Desc.Offset = 0;                       /* Offset 0 from start of Flash memory */
      OSPI_MPCWM_Desc.Length = OSPI_FLASH_TOTAL_SIZE;   /* all external Flash */
      OSPI_MPCWM_Desc.Attribute = GTZC_TZSC_MPCWM_REGION_NSEC | GTZC_TZSC_MPCWM_REGION_NPRIV;
      OSPI_MPCWM_Desc.Lock = GTZC_TZSC_MPCWM_LOCK_OFF;
      OSPI_MPCWM_Desc.AreaStatus = ENABLE;

      /* HAL programs the MPCWM address/config registers for the OCTOSPI2 area. */
      if (HAL_GTZC_TZSC_MPCWM_ConfigMemAttributes(OCTOSPI2_BASE, &OSPI_MPCWM_Desc) != HAL_OK)
      {
          Error_Handler();
      }

      HAL_GTZC_TZSC_ConfigPeriphAttributes(GTZC_PERIPH_OCTOSPI2_REG, GTZC_TZSC_PERIPH_NSEC | GTZC_TZSC_PERIPH_NPRIV);
      HAL_GTZC_TZSC_ConfigPeriphAttributes(GTZC_PERIPH_OCTOSPI2_MEM, GTZC_TZSC_PERIPH_NSEC | GTZC_TZSC_PERIPH_NPRIV);
    #endif /* EXTERNAL_FLASH */

      /*  use sticky bit to lock all SRAM config  */

      /* Configure Secure peripherals */
      HAL_GTZC_TZSC_ConfigPeriphAttributes(GTZC_PERIPH_RNG, GTZC_TZSC_PERIPH_SEC | GTZC_TZSC_PERIPH_PRIV);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_RNG);


      HAL_GTZC_TZSC_ConfigPeriphAttributes(GTZC_PERIPH_HASH, GTZC_TZSC_PERIPH_SEC | GTZC_TZSC_PERIPH_PRIV);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_HASH);



      FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_GTZC_PERIPH_CFG, FLOW_CTRL_GTZC_PERIPH_CFG);

      /*  enable interruption on illegal access on FLASH ,FLASH reg , Secure SRAM2 and Secure Peripheral*/
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_FLASH);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_FLASH_REG);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_SRAM2);
      /* GTZC register */
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_TZSC1);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_TZIC1);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_TZIC2);
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_TZSC2);

      tfm_platform_gtzc_pre_lock_config();

      /* Add barriers to assure the GTZC configuration is done before continue
       * the execution.
       */
      __DSB();
      __ISB();
#if defined(TFM_PARTITION_APP_ROT)
      /* enable GPDMA illegal access interrupt */
      HAL_GTZC_TZIC_EnableIT(GTZC_PERIPH_GPDMA1);
      /* set GPDMA 1 for secure unprivileged */
      DMA_HandleTypeDef DMAHandle;
      __HAL_RCC_GPDMA1_CLK_ENABLE();
      DMAHandle.Instance                    = GPDMA1_Channel0;
      DMAHandle.Init.Request                = DMA_REQUEST_SW;
      DMAHandle.Init.BlkHWRequest           = DMA_BREQ_SINGLE_BURST;
      DMAHandle.Init.Direction              = DMA_MEMORY_TO_MEMORY;
      DMAHandle.Init.SrcInc                 = DMA_SINC_INCREMENTED;
      DMAHandle.Init.DestInc                = DMA_DINC_INCREMENTED;
      DMAHandle.Init.SrcDataWidth           = DMA_SRC_DATAWIDTH_WORD;
      DMAHandle.Init.DestDataWidth          = DMA_DEST_DATAWIDTH_WORD;
      DMAHandle.Init.SrcBurstLength         = 1;
      DMAHandle.Init.DestBurstLength        = 1;
      DMAHandle.Init.Priority               = DMA_LOW_PRIORITY_HIGH_WEIGHT;
      DMAHandle.Init.TransferEventMode      = DMA_TCEM_BLOCK_TRANSFER;
      DMAHandle.Init.TransferAllocatedPort  = DMA_SRC_ALLOCATED_PORT0 | DMA_DEST_ALLOCATED_PORT1;
      DMAHandle.Mode                        = DMA_NORMAL;
      if (HAL_DMA_Init(&DMAHandle) != HAL_OK)
      {
          Error_Handler();
      }
      /* set channel as secure channel an unprivileged access (this setting requires secure privileged access) */
      if (HAL_DMA_ConfigChannelAttributes(&DMAHandle, DMA_CHANNEL_SEC | DMA_CHANNEL_NPRIV)!=HAL_OK)
      {
          Error_Handler();
      }
#endif /* defined(TFM_PARTITION_APP_ROT) */
  }
  /* Verification stage */
  else
  {
#if S_TOTAL_RAM1_SIZE != 0
      /*  is unpriv area ending in SRAM1 */
      if ((SRAM2_BASE > (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)))
      {
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (NS_DATA_START + NS_DATA_SIZE) - NS_RAM_ALIAS(0),
                  (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base) - SRAM1_BASE  -1, FLAG_NPRIV);
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base) - SRAM1_BASE,
                  SRAM1_SIZE - 1, 0);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, SRAM2_SIZE - 1, 0);
      }
      else
      {
          gtzc_config_sram(SRAM1_BASE, SRAM1_SIZE, (NS_DATA_START + NS_DATA_SIZE) - NS_RAM_ALIAS(0), SRAM1_SIZE -1, FLAG_NPRIV);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
                  - SRAM2_BASE - 1, FLAG_NPRIV);
          gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
                  - SRAM2_BASE, SRAM2_SIZE - 1, 0);
      }
#else
      /*   only SRAM2 is secure  */
      gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, 0, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
              - SRAM2_BASE - 1, FLAG_NPRIV);
      gtzc_config_sram(SRAM2_BASE, SRAM2_SIZE, (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base)
              -SRAM2_BASE, SRAM2_SIZE - 1, 0);
#endif

      gtzc_config_sram(SRAM3_BASE, SRAM3_SIZE, 0, SRAM3_SIZE -1, FLAG_NPRIV | FLAG_NSEC);
#if defined (SRAM5_BASE)
      gtzc_config_sram(SRAM5_BASE, SRAM5_SIZE, 0, SRAM5_SIZE -1, FLAG_NPRIV | FLAG_NSEC);
#endif /* SRAM5_BASE */
      gtzc_config_sram(SRAM4_BASE, SRAM4_SIZE, 0, SRAM4_SIZE -1, FLAG_NPRIV | FLAG_NSEC);
      if (GTZC_MPCBB1_S->CFGLOCKR1 != MPCBB_LOCK1(SRAM1_SIZE)) Error_Handler();
      if (GTZC_MPCBB2_S->CFGLOCKR1 != MPCBB_LOCK1(SRAM2_SIZE)) Error_Handler();
      if (GTZC_MPCBB3_S->CFGLOCKR1 != MPCBB_LOCK1(SRAM3_SIZE)) Error_Handler();
#if defined (SRAM5_BASE)
      if (GTZC_MPCBB5_S->CFGLOCKR1 != MPCBB_LOCK1(SRAM5_SIZE)) Error_Handler();
#endif /* SRAM5_BASE */
      if (GTZC_MPCBB4_S->CFGLOCKR1 != MPCBB_LOCK1(SRAM4_SIZE)) Error_Handler();
/* Capability guard: defined on parts whose MPCBB has CFGLOCKR2 (banks > 512 KB). */
#if defined(GTZC_MPCBB_CFGLOCKR2_SPLCK32_Msk)
      if (GTZC_MPCBB1_S->CFGLOCKR2 != MPCBB_LOCK2(SRAM1_SIZE)) Error_Handler();
      if (GTZC_MPCBB2_S->CFGLOCKR2 != MPCBB_LOCK2(SRAM2_SIZE)) Error_Handler();
      if (GTZC_MPCBB3_S->CFGLOCKR2 != MPCBB_LOCK2(SRAM3_SIZE)) Error_Handler();
#if defined (SRAM5_BASE)
      if (GTZC_MPCBB5_S->CFGLOCKR2 != MPCBB_LOCK2(SRAM5_SIZE)) Error_Handler();
#endif /* SRAM5_BASE */
#endif /* GTZC_MPCBB_CFGLOCKR2_SPLCK32_Msk */
      gtzc_internal_flash_priv(0x0, (uint32_t)(&REGION_NAME(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base)) - FLASH_BASE_S - 1);
      HAL_GTZC_TZSC_GetConfigPeriphAttributes(GTZC_PERIPH_HASH, &gtzc_periph_att);
      if (gtzc_periph_att != (GTZC_TZSC_PERIPH_SEC | GTZC_TZSC_PERIPH_PRIV)) {
          Error_Handler();
      }

      FLOW_CONTROL_STEP(uFlowProtectValue, FLOW_STEP_GTZC_PERIPH_CH, FLOW_CTRL_GTZC_PERIPH_CH);
  }
  /* Lock GTZC */
  HAL_GTZC_TZSC_Lock(GTZC_TZSC1_S);
  HAL_GTZC_TZSC_Lock(GTZC_TZSC2_S);
}
