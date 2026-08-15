#include "startup_stm32f429.h"

__WEAK __NO_RETURN void reset_handler(void)
{
    /* Call SystemInit() */
    __init();

    /* Enter user application */
    __PROGRAM_START();

    /* If the __main() function returns unexpectedly */
    while (1) {
        ;
    }
}

__WEAK __NO_RETURN void non_maskable_irq_handler(void)
{
    while (1) {
        ;
    }
}

__WEAK __NO_RETURN void hard_fault_irq_handler(void)
{
    while (1) {
        ;
    }
}

__WEAK __NO_RETURN void memory_management_irq_handler(void)
{
    while (1) {
        ;
    }
}

__WEAK __NO_RETURN void bus_fault_irq_handler(void)
{
    while (1) {
        ;
    }
}

__WEAK __NO_RETURN void usage_fault_irq_handler(void)
{
    while (1) {
        ;
    }
}

__WEAK void supervisor_call_irq_handler(void)
{
    ;
}

__WEAK void debug_monitor_irq_handler(void)
{
    return;
}

__WEAK void pend_supervisor_irq_handler(void)
{
    return;
}

__WEAK void systick_irq_handler(void)
{
    return;
}

__WEAK __NO_RETURN void default_irq_handler(void)
{
    while (1) {
        ;
    }
}

__attribute__((weak, alias("default_irq_handler")))
void wwdg_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_pvd_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_tamper_and_time_stamp_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_rtc_wake_up_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void flash_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void rcc_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti0_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream0_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream5_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream6_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void adc_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can1_tx_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can1_rx0_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can1_rx1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can1_status_change_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti5_to_exti9_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim1_break_and_tim9_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim1_update_and_tim10_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim1_trigger_commutation_and_tim10_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim1_capture_compare_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c1_event_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c1_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c2_event_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c2_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usart1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usart2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usart3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti10_to_exti15_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_rtc_alarm_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_usb_otg_fs_wake_up_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim8_break_and_tim12_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim8_update_and_tim13_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim8_trigger_commutation_and_tim14_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim8_capture_compare_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma1_stream7_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void fmc_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void sdio_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim5_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void uart4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void uart5_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim6_and_dac1_and_dac2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void tim7_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream0_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream2_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream3_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void ethernet_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_ethernet_wake_up_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can2_tx_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can2_rx0_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can2_rx1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void can2_status_change_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usb_otg_fs_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream5_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream6_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2_stream7_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usart6_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c3_event_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void i2c3_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usb_otg_hs_endpoint1_out_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usb_otg_hs_endpoint1_in_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void exti_usb_otg_hs_wake_up_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void usb_otg_hs_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dcmi_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void hash_and_rng_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void fpu_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void uart7_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void uart8_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi4_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi5_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void spi6_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void sai1_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void ltdc_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void ltdc_error_irq_handler(void);

__attribute__((weak, alias("default_irq_handler")))
void dma2d_irq_handler(void);

__VECTOR_TABLE_ATTRIBUTE const IRQHandler_Type __VECTOR_TABLE[107] = {
    (IRQHandler_Type)(&__INITIAL_SP),
    reset_handler,
    non_maskable_irq_handler,
    hard_fault_irq_handler,
    memory_management_irq_handler,
    bus_fault_irq_handler,
    usage_fault_irq_handler,
    (IRQHandler_Type)0UL,
    (IRQHandler_Type)0UL,
    (IRQHandler_Type)0UL,
    (IRQHandler_Type)0UL,
    supervisor_call_irq_handler,
    debug_monitor_irq_handler,
    (IRQHandler_Type)0UL,
    pend_supervisor_irq_handler,
    systick_irq_handler,
    wwdg_irq_handler,
    exti_pvd_irq_handler,
    exti_tamper_and_time_stamp_irq_handler,
    exti_rtc_wake_up_irq_handler,
    flash_irq_handler,
    rcc_irq_handler,
    exti0_irq_handler,
    exti1_irq_handler,
    exti2_irq_handler,
    exti3_irq_handler,
    exti4_irq_handler,
    dma1_stream0_irq_handler,
    dma1_stream1_irq_handler,
    dma1_stream2_irq_handler,
    dma1_stream3_irq_handler,
    dma1_stream4_irq_handler,
    dma1_stream5_irq_handler,
    dma1_stream6_irq_handler,
    adc_irq_handler,
    can1_tx_irq_handler,
    can1_rx0_irq_handler,
    can1_rx1_irq_handler,
    can1_status_change_error_irq_handler,
    exti5_to_exti9_irq_handler,
    tim1_break_and_tim9_irq_handler,
    tim1_update_and_tim10_irq_handler,
    tim1_trigger_commutation_and_tim10_irq_handler,
    tim1_capture_compare_irq_handler,
    tim2_irq_handler,
    tim3_irq_handler,
    tim4_irq_handler,
    i2c1_event_irq_handler,
    i2c1_error_irq_handler,
    i2c2_event_irq_handler,
    i2c2_error_irq_handler,
    spi1_irq_handler,
    spi2_irq_handler,
    usart1_irq_handler,
    usart2_irq_handler,
    usart3_irq_handler,
    exti10_to_exti15_irq_handler,
    exti_rtc_alarm_irq_handler,
    exti_usb_otg_fs_wake_up_irq_handler,
    tim8_break_and_tim12_irq_handler,
    tim8_update_and_tim13_irq_handler,
    tim8_trigger_commutation_and_tim14_irq_handler,
    tim8_capture_compare_irq_handler,
    dma1_stream7_irq_handler,
    fmc_irq_handler,
    sdio_irq_handler,
    tim5_irq_handler,
    spi3_irq_handler,
    uart4_irq_handler,
    uart5_irq_handler,
    tim6_and_dac1_and_dac2_irq_handler,
    tim7_irq_handler,
    dma2_stream0_irq_handler,
    dma2_stream1_irq_handler,
    dma2_stream2_irq_handler,
    dma2_stream3_irq_handler,
    dma2_stream4_irq_handler,
    ethernet_irq_handler,
    exti_ethernet_wake_up_irq_handler,
    can2_tx_irq_handler,
    can2_rx0_irq_handler,
    can2_rx1_irq_handler,
    can2_status_change_error_irq_handler,
    usb_otg_fs_irq_handler,
    dma2_stream5_irq_handler,
    dma2_stream6_irq_handler,
    dma2_stream7_irq_handler,
    usart6_irq_handler,
    i2c3_event_irq_handler,
    i2c3_error_irq_handler,
    usb_otg_hs_endpoint1_out_irq_handler,
    usb_otg_hs_endpoint1_in_irq_handler,
    exti_usb_otg_hs_wake_up_irq_handler,
    usb_otg_hs_irq_handler,
    dcmi_irq_handler,
    (IRQHandler_Type)0UL,
    hash_and_rng_irq_handler,
    fpu_irq_handler,
    uart7_irq_handler,
    uart8_irq_handler,
    spi4_irq_handler,
    spi5_irq_handler,
    spi6_irq_handler,
    sai1_irq_handler,
    ltdc_irq_handler,
    ltdc_error_irq_handler,
    dma2d_irq_handler
};
