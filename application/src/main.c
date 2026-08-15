#include "main.h"

int main()
{
    board_clk_init();
    board_cpu_systick_timer_init(1000UL);
    board_print_serial_port_init(pclk2_rate_hz, 921600UL);

    while (1) {
        ;
    }
}
