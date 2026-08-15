#ifndef BOARD_CLK_H
#define BOARD_CLK_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "stm32f429.h"

#define LSE_RATE_HZ    (32768UL)
#define HSE_RATE_HZ    (25000000UL)

extern void board_clk_init(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BOARD_CLK_H */
