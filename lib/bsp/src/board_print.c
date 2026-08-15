#include "board_print.h"

void board_print_serial_port_init(uint32_t pclk_rate_hz, uint32_t baud_rate)
{
    /* Enable GPIOA peripheral clock */
    /* Enable USART1 peripheral clock */
    RCC->AHB1ENR.bit.GPIOAEN = 0x1UL;
    RCC->APB2ENR.bit.USART1EN = 0x1UL;
    __DSB();

    /* Reset USART1 */
    RCC->APB2RSTR.bit.USART1RST = 0x1UL;
    __DSB();
    RCC->APB2RSTR.bit.USART1RST = 0x0UL;
    __DSB();

    /* Configure PA9 as USART1 TX pin */
    GPIOA->AFR2.bit.PIN9 = 0x7UL;
    GPIOA->OTYPER.bit.PIN9 = 0x0UL;
    __DSB();
    GPIOA->MODER.bit.PIN9 = 0x2UL;
    __DSB();

    /* Default: USART1 oversampling mode = 16x */
    /* Default: USART1 frame format = 8N1 */

    /* Set USART1 baud rate */
    USART1->BRR.reg = pclk_rate_hz / baud_rate;

    /* Enable USART1 TX module */
    USART1->CR1.bit.UE = 0x1UL;
    USART1->CR1.bit.TE = 0x1UL;

    return;
}

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6100100)
_ARMABI __attribute__((__nonnull__(2))) int fputc(int c, FILE *stream)
{
    if (stream == stdout) {
        while (!(USART1->SR.reg & USART_SR_TXE_Msk)) {
            ;
        }
        *(volatile uint8_t *)(&USART1->DR) = (uint8_t)c;
        while (!(USART1->SR.reg & USART_SR_TC_Msk)) {
            ;
        }
    }

    return c;
}
#elif defined(__ICCARM__)
#endif
