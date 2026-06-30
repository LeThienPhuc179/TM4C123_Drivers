#include <stdint.h>
#include "sys/macros.h"
#include "drivers/uart_driver.h"
#include "drivers/gpio_driver.h"

void main(void)
{
    UART_CONFIGS uart_mod_configs =
    {
         .loopback = DISABLED,
         .parity_enable = DISABLED,
         .fifo_enable = DISABLED,
         .stick_parity = DISABLED,
         .flow_control = DISABLED,
         .data_bits = DATA_8BIT,
         .baud_rate = 115200,
         .stop_bits = ONE,
         .parity_select = EVEN,
         .clock_source = PIOSC,
         .high_speed = DISABLED,
         .tx_fifo_level = TX_DEFAULT,
         .rx_fifo_level = RX_DEFAULT,
         .transmit_dma = DISABLED,
         .receive_dma = DISABLED
    };

    uart_init(UART_0, PORT_A, &uart_mod_configs);
    while (1){
        uart_output(UART_0, 0x61);
    }
}
