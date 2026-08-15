#ifndef SYSTEM_STM32F429_H
#define SYSTEM_STM32F429_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "stm32f429.h"

#define LSI_RATE_HZ    (32000UL)
#define HSI_RATE_HZ    (16000000UL)

extern volatile uint32_t pll_p_rate_hz;
extern volatile uint32_t pll_q_rate_hz;
extern volatile uint32_t sysclk_rate_hz;
extern volatile uint32_t cpu_rate_hz;
extern volatile uint32_t hclk_rate_hz;
extern volatile uint32_t pclk1_rate_hz;
extern volatile uint32_t pclk2_rate_hz;
extern volatile uint32_t cpu_systick_rate_hz;
extern volatile uint32_t apb1_timer_rate_hz;
extern volatile uint32_t apb2_timer_rate_hz;

/* Alias for variable cpu_rate_hz */
extern volatile uint32_t SystemCoreClock;

extern void __init(void);
extern void recalc_global_clock_rates(void);

/* Alias for function __init() */
extern void SystemInit(void);
/* Alias for function recalc_global_clock_rates() */
extern void SystemCoreClockUpdate(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYSTEM_STM32F429_H */
