#include "board_clk.h"

void board_clk_init(void)
{
    /* Configure flash latency = 8 wait state */
    FLASH->ACR.bit.LATENCY = 0x5UL;

    /* Configure bus prescaler */
    /* SYSCLK = 168MHz -> HCLK  Prescaler = 1 -> HCLK  = 168MHz */
    /* SYSCLK = 168MHz -> PCLK1 Prescaler = 4 -> PCLK1 =  42MHz */
    /* SYSCLK = 168MHz -> PCLK2 Prescaler = 2 -> PCLK2 =  84MHz */
    RCC->CFGR.bit.HPRE = 0x0UL;
    RCC->CFGR.bit.PPRE1 = 0x5UL;
    RCC->CFGR.bit.PPRE2 = 0x4UL;

    /* Enable HSE */
    RCC->CR.bit.HSEON = 0x1UL;
    while (!RCC->CR.bit.HSERDY) {
        ;
    }

    /* Configure PLL */
    /* HSE = 25MHz -> VCO = 336MHz */
    /* PLLM = 5; PLLN = 144; PLLP = 4; PLLQ = 15 */
    /* VCO = 336MHz -> Prescaler P = 2 -> PLLP = 168MHz */
    /* VCO = 336MHz -> Prescaler Q = 7 -> PLLQ =  48MHz */
    RCC->PLLCFGR.bit.PLLSRC = 0x1UL;
    RCC->PLLCFGR.bit.PLLM = 0x19UL;
    RCC->PLLCFGR.bit.PLLN = 0x150UL;
    RCC->PLLCFGR.bit.PLLP = 0x0UL;
    RCC->PLLCFGR.bit.PLLQ = 0x7UL;

    /* Enable PLL */
    RCC->CR.bit.PLLON = 0x1UL;
    while (!RCC->CR.bit.PLLRDY) {
        ;
    }

    /* Switch SYSCLK source */
    RCC->CFGR.bit.SW = 0x2UL;
    while (RCC->CFGR.bit.SWS != 0x2UL) {
        ;
    }

    /* Call recalc_global_clock_rates() */
    recalc_global_clock_rates();

    return;
}
