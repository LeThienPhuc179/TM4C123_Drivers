#include "spi_driver.h"

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

void SSI_Init(SSIn module, SSI_MODE mode_t){
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCSSI))) |= (1U << module);
    uint32_t PR_SSI = NULL;
    do {PR_SSI = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRSSI))) & (1U << module);
    } while (PR_SSI == 0);

    SSI_TypeDef *ssi_base = SSI_TABLE[module];
    GPIO_TypeDef *gpio_port = NULL;
    uint8_t Clk, Fss, Tx, Rx;

    switch (module)
    {
    case SSI0:
        gpio_port = GET_GPIO_BASE(APB, PORT_A);
        Clk = 2;
        Fss = 3;
        Rx = 4;
        Tx = 5;
        break;
    case SSI1:
        gpio_port = GET_GPIO_BASE(APB, PORT_F);
        Clk = 2;
        Fss = 3;
        Rx = 0;
        Tx = 1;
        break;
    case SSI2:
        gpio_port = GET_GPIO_BASE(APB, PORT_B);
        Clk = 4;
        Fss = 5;
        Rx = 6;
        Tx = 7;
        break;
    case SSI3:
        gpio_port = GET_GPIO_BASE(APB, PORT_D);
        Clk = 0;
        Fss = 1;
        Rx = 2;
        Tx = 3;
        break;
    }
    
}