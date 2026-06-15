#include <stdint.h>
#include <stdbool.h>

#include "drivers/gpio_driver.h"

void GPIO_F_HANDLER(void){
	(*((volatile uint32_t *)(0x4002541C))) |= 0x10;
}

int main(void)
{
	GPIO_Init(PORT_F, APB, 1, OUTPUT);
	GPIO_Init(PORT_F, APB, 2, OUTPUT);
	GPIO_Init(PORT_F, APB, 3, OUTPUT);

	GPIO_Init(PORT_F, APB, 4, INPUT_PULLUP);
	GPIO_Interrupt_Init(PORT_F, 0x10, POS_EDGE);

	while (1){
		output_field(PORT_F,0xE,1);
	}
	return 0;
}
