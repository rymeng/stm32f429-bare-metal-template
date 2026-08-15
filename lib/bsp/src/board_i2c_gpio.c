#include "board_i2c_gpio.h"

void board_i2c_gpio_init(void)
{
    /* Enable GPIO peripheral clock */
    RCC->AHB1ENR.bit.GPIOHEN = 0x1UL;
    __DSB();

    /* Initialize PH04 as SCL */
    GPIOH->OTYPER.bit.PIN4 = 0x1UL;
    GPIOH->PUPDR.bit.PIN4 = 0x1UL;
    GPIOH->OSPEEDR.bit.PIN4 = 0x2UL;
    GPIOH->MODER.bit.PIN4 = 0x1UL;

    /* Initialize PH05 as SDA */
    GPIOH->OTYPER.bit.PIN5 = 0x1UL;
    GPIOH->PUPDR.bit.PIN5 = 0x1UL;
    GPIOH->OSPEEDR.bit.PIN5 = 0x2UL;
    GPIOH->MODER.bit.PIN5 = 0x1UL;

    return;
}

void board_i2c_gpio_start(void)
{
    board_i2c_gpio_set_scl_val(0UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(1UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(1UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(0UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(0UL);

    return;
}

void board_i2c_gpio_restart(void)
{
    board_i2c_gpio_set_scl_val(0UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(1UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(1UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(0UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(0UL);

    return;
}

void board_i2c_gpio_stop(void)
{
    board_i2c_gpio_set_scl_val(0UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(0UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(1UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(1UL);
    board_nop_delay(24UL);

    return;
}

void board_i2c_gpio_send_ack(enum board_i2c_gpio_ack_state *ack_state)
{
    board_i2c_gpio_set_scl_val(0UL);
    board_nop_delay(1UL);
    if (*ack_state == BOARD_I2C_GPIO_ACK) {
        board_i2c_gpio_set_sda_val(0UL);
    } else {
        board_i2c_gpio_set_sda_val(1UL);
    }
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(1UL);
    board_nop_delay(25UL);

    board_i2c_gpio_set_scl_val(0UL);
    board_i2c_gpio_set_sda_val(1UL);

    return;
}

void board_i2c_gpio_read_ack(enum board_i2c_gpio_ack_state *ack_state)
{
    uint32_t sda_val = 0UL;

    board_i2c_gpio_set_scl_val(0UL);
    board_nop_delay(1UL);
    board_i2c_gpio_set_sda_val(1UL);
    board_nop_delay(24UL);

    board_i2c_gpio_set_scl_val(1UL);
    board_nop_delay(5UL);
    sda_val = board_i2c_gpio_get_sda_val();
    board_nop_delay(20UL);

    board_i2c_gpio_set_scl_val(0UL);

    if (sda_val) {
        *ack_state = BOARD_I2C_GPIO_NACK;
    } else {
        *ack_state = BOARD_I2C_GPIO_ACK;
    }

    return;
}

uint32_t board_i2c_gpio_send_bytes(
    uint8_t *data,
    uint32_t tx_count,
    enum board_i2c_gpio_ack_state *ack_state)
{
    uint32_t count = 0UL;

    for (uint32_t i = 0UL; i < tx_count; ++i) {
        uint8_t current_byte = *(data + i);
        for (int32_t index = 7L; index >= 0L; --index) {
            board_i2c_gpio_set_scl_val(0UL);
            board_nop_delay(1UL);
            uint8_t mask = 0x1U << index;
            if (current_byte & mask) {
                board_i2c_gpio_set_sda_val(1UL);
            } else {
                board_i2c_gpio_set_sda_val(0UL);
            }
            board_nop_delay(24UL);
            board_i2c_gpio_set_scl_val(1UL);
            board_nop_delay(25UL);
            board_i2c_gpio_set_scl_val(0UL);
        }
        board_i2c_gpio_read_ack(ack_state);
        if (*ack_state == BOARD_I2C_GPIO_NACK) {
            break;
        }
        ++count;
    }

    return count;
}

uint32_t board_i2c_gpio_read_bytes(
    uint8_t *data,
    uint32_t rx_count)
{
    enum board_i2c_gpio_ack_state ack_state = BOARD_I2C_GPIO_ACK;
    uint32_t count = 0UL;

    for (uint32_t i = 0UL; i < rx_count; ++i) {
        uint8_t current_data = 0U;
        for (int32_t index = 7L; index >= 0L; --index) {
            board_i2c_gpio_set_scl_val(0UL);
            board_nop_delay(25UL);
            board_i2c_gpio_set_scl_val(1UL);
            board_nop_delay(1UL);
            if (board_i2c_gpio_get_sda_val()) {
                current_data |= (0x1U << index);
            }
            board_nop_delay(24UL);
        }
        *(data + i) = current_data;
        if (i < rx_count - 1UL) {
            ack_state = BOARD_I2C_GPIO_ACK;
        } else {
            ack_state = BOARD_I2C_GPIO_NACK;
        }
        board_i2c_gpio_send_ack(&ack_state);
        ++count;
    }

    return count;
}
