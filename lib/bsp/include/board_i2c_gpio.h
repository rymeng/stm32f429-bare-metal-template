#ifndef BOARD_I2C_GPIO_H
#define BOARD_I2C_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "stm32f429.h"
#include "board_delay.h"

enum board_i2c_gpio_ack_state {
    BOARD_I2C_GPIO_ACK = 0,
    BOARD_I2C_GPIO_NACK = 1
};

static inline void board_i2c_gpio_set_scl_val(uint32_t val)
{
    if (val) {
        GPIOH->BSRR.reg = GPIO_BSRR_SETPIN4_Msk;
    } else {
        GPIOH->BSRR.reg = GPIO_BSRR_RSTPIN4_Msk;
    }

    return;
}

static inline void board_i2c_gpio_set_sda_val(uint32_t val)
{
    if (val) {
        GPIOH->BSRR.reg = GPIO_BSRR_SETPIN5_Msk;
    } else {
        GPIOH->BSRR.reg = GPIO_BSRR_RSTPIN5_Msk;
    }

    return;
}

static inline uint32_t board_i2c_gpio_get_sda_val(void)
{
    return GPIOH->IDR.bit.PIN5;
}

extern void board_i2c_gpio_init(void);

extern void board_i2c_gpio_start(void);
extern void board_i2c_gpio_restart(void);
extern void board_i2c_gpio_stop(void);

extern void board_i2c_gpio_send_ack(enum board_i2c_gpio_ack_state *ack_state);
extern void board_i2c_gpio_read_ack(enum board_i2c_gpio_ack_state *ack_state);

extern uint32_t board_i2c_gpio_send_bytes(
    uint8_t *data,
    uint32_t tx_count,
    enum board_i2c_gpio_ack_state *ack_state);
extern uint32_t board_i2c_gpio_read_bytes(
    uint8_t *data,
    uint32_t rx_count);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BOARD_I2C_GPIO_H */
