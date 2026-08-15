#include "board.h"
#include "system_stm32f429.h"

/* PLL & SYSCLK */
volatile uint32_t pll_p_rate_hz = 0UL;
volatile uint32_t pll_q_rate_hz = 0UL;
volatile uint32_t sysclk_rate_hz = 0UL;

/* CPU */
volatile uint32_t cpu_rate_hz = 0UL;

/* On-chip bus */
volatile uint32_t hclk_rate_hz = 0UL;
volatile uint32_t pclk1_rate_hz = 0UL;
volatile uint32_t pclk2_rate_hz = 0UL;

/* Timer */
volatile uint32_t cpu_systick_rate_hz = 0UL;
volatile uint32_t apb1_timer_rate_hz = 0UL;
volatile uint32_t apb2_timer_rate_hz = 0UL;

extern __ALIAS("cpu_rate_hz") volatile uint32_t SystemCoreClock;

void recalc_global_clock_rates(void)
{
    pll_p_rate_hz = 0UL;
    pll_q_rate_hz = 0UL;
    sysclk_rate_hz = 0UL;
    cpu_rate_hz = 0UL;
    hclk_rate_hz = 0UL;
    pclk1_rate_hz = 0UL;
    pclk2_rate_hz = 0UL;
    cpu_systick_rate_hz = 0UL;
    apb1_timer_rate_hz = 0UL;
    apb2_timer_rate_hz = 0UL;

    uint32_t hclk_div = 0UL;
    switch (RCC->CFGR.bit.HPRE) {
        case 0x8UL: {
            hclk_div = 2UL;
            break;
        }
        case 0x9UL: {
            hclk_div = 4UL;
            break;
        }
        case 0xAUL: {
            hclk_div = 8UL;
            break;
        }
        case 0xBUL: {
            hclk_div = 16UL;
            break;
        }
        case 0xCUL: {
            hclk_div = 64UL;
            break;
        }
        case 0xDUL: {
            hclk_div = 128UL;
            break;
        }
        case 0xEUL: {
            hclk_div = 256UL;
            break;
        }
        case 0xFUL: {
            hclk_div = 512UL;
            break;
        }
        default: {
            hclk_div = 1UL;
            break;
        }
    }

    uint32_t pclk1_div = 0UL;
    switch (RCC->CFGR.bit.PPRE1) {
        case 0x4UL: {
            pclk1_div = 2UL;
            break;
        }
        case 0x5UL: {
            pclk1_div = 4UL;
            break;
        }
        case 0x6UL: {
            pclk1_div = 8UL;
            break;
        }
        case 0x7UL: {
            pclk1_div = 16UL;
            break;
        }
        default: {
            pclk1_div = 1UL;
            break;
        }
    }

    uint32_t pclk2_div = 0UL;
    switch (RCC->CFGR.bit.PPRE2) {
        case 0x4UL: {
            pclk2_div = 2UL;
            break;
        }
        case 0x5UL: {
            pclk2_div = 4UL;
            break;
        }
        case 0x6UL: {
            pclk2_div = 8UL;
            break;
        }
        case 0x7UL: {
            pclk2_div = 16UL;
            break;
        }
        default: {
            pclk2_div = 1UL;
            break;
        }
    }

    switch (RCC->CFGR.bit.SWS) {
        case 0x0UL: {
            sysclk_rate_hz = HSI_RATE_HZ;
            break;
        }
        case 0x1UL: {
            sysclk_rate_hz = HSE_RATE_HZ;
            break;
        }
        case 0x2UL: {
            uint32_t pll_m = RCC->PLLCFGR.bit.PLLM;
            uint32_t pll_n = RCC->PLLCFGR.bit.PLLN;
            uint32_t pll_p = (RCC->PLLCFGR.bit.PLLP + 1UL) * 2UL;

            switch (RCC->PLLCFGR.bit.PLLSRC) {
                case 0x0UL: {
                    pll_p_rate_hz = HSI_RATE_HZ;
                    break;
                }
                case 0x1UL: {
                    pll_p_rate_hz = HSE_RATE_HZ;
                    break;
                }
                default: {
                    pll_p_rate_hz = HSI_RATE_HZ;
                    break;
                }
            }
            pll_p_rate_hz = pll_p_rate_hz / pll_m * pll_n / pll_p;
            sysclk_rate_hz = pll_p_rate_hz;
            break;
        }
        default: {
            sysclk_rate_hz = HSI_RATE_HZ;
            break;
        }
    }

    if (RCC->CR.reg & RCC_CR_PLLRDY_Msk) {
        uint32_t pll_m = RCC->PLLCFGR.bit.PLLM;
        uint32_t pll_n = RCC->PLLCFGR.bit.PLLN;
        uint32_t pll_q = RCC->PLLCFGR.bit.PLLQ;

        switch (RCC->PLLCFGR.bit.PLLSRC) {
            case 0x0UL: {
                pll_q_rate_hz = HSI_RATE_HZ;
                break;
            }
            case 0x1UL: {
                pll_q_rate_hz = HSE_RATE_HZ;
                break;
            }
            default: {
                pll_q_rate_hz = HSI_RATE_HZ;
                break;
            }
        }
        pll_q_rate_hz = pll_q_rate_hz / pll_m * pll_n / pll_q;
    }

    hclk_rate_hz = sysclk_rate_hz / hclk_div;
    pclk1_rate_hz = hclk_rate_hz / pclk1_div;
    pclk2_rate_hz = hclk_rate_hz / pclk2_div;

    cpu_rate_hz = hclk_rate_hz;

    if (SysTick->CTRL & SysTick_CTRL_CLKSOURCE_Msk) {
        cpu_systick_rate_hz = cpu_rate_hz;
    } else {
        cpu_systick_rate_hz = cpu_rate_hz >> 3UL;
    }

    if (pclk1_div == 1UL) {
        apb1_timer_rate_hz = pclk1_rate_hz;
    } else {
        apb1_timer_rate_hz = pclk1_rate_hz << 1UL;
    }

    if (pclk2_div == 1UL) {
        apb2_timer_rate_hz = pclk2_rate_hz;
    } else {
        apb2_timer_rate_hz = pclk2_rate_hz << 1UL;
    }

    return;
}

void __init(void)
{
    /* Enable FPU */
#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= (0x3UL << 20UL) | (0x3UL << 22UL);
#endif

    /* Set interrupt vector table base address */
    SCB->VTOR = 0x08000000UL;

    return;
}

extern __ALIAS("__init") void SystemInit(void);
extern __ALIAS("recalc_global_clock_rates") void SystemCoreClockUpdate(void);
