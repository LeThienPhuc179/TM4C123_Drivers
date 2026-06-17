#include <stdint.h>
#include <stdbool.h>

#include "drivers/gpio_driver.h"
#include "drivers/uart_driver.h"

void GPIO_F_HANDLER(void){
	GPIO_TypeDef *gpio_f = GET_GPIO_BASE(APB, PORT_F);
	gpio_f->ICR |= 0x10;
}

int main(void)
{
	GPIO_Init(PORT_F, APB, 1, OUTPUT);
	GPIO_Init(PORT_F, APB, 2, OUTPUT);
	GPIO_Init(PORT_F, APB, 3, OUTPUT);

	GPIO_Init(PORT_F, APB, 4, INPUT_PULLUP);
	GPIO_Interrupt_Init(PORT_F, 0x10, POS_EDGE);

	UART0_Init(8, 44);

	while (1){
	    output_char(UART0, 0x61);
		output_field(PORT_F,0xE,1);
	}
}
