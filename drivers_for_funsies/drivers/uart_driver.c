#include "uart_driver.h"
#include "gpio_driver.h"

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

static UART_TypeDef* const UART_TABLE[] = {
    [UART0] = (UART_TypeDef *)UART0_BASE_ADDR,
    [UART1] = (UART_TypeDef *)UART1_BASE_ADDR,
    [UART2] = (UART_TypeDef *)UART2_BASE_ADDR,
    [UART3] = (UART_TypeDef *)UART3_BASE_ADDR,
    [UART4] = (UART_TypeDef *)UART4_BASE_ADDR,
    [UART5] = (UART_TypeDef *)UART5_BASE_ADDR,
    [UART6] = (UART_TypeDef *)UART6_BASE_ADDR,
    [UART7] = (UART_TypeDef *)UART7_BASE_ADDR,
};

static inline UART_TypeDef*
GET_UART_BASE(UART_MODULE uartN){
    UART_TypeDef *base_addr = NULL;
    base_addr = UART_TABLE[uartN];
    return base_addr;
}

void
UART0_Init(){
    //Enabling UART0 Module
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCUART))) |= (1U << UART0);
    uint32_t PR_UART =  (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    do {
        PR_UART = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    } while (PR_UART == 0);

    //Enabling GPIOA for AFSEL
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCGPIO))) |= (1U << PORT_A);
    uint32_t PR_GPIO = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PR_GPIO))) & (1U << 0);
    do {
        PR_GPIO = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PR_GPIO))) & (1U << 0); 
    } while (PR_GPIO == 0);

    //AFSEL Bit Enabling
    GPIO_TypeDef *gpio_port = GET_GPIO_BASE(APB, PORT_A);
    gpio_port->DEN |= 0x3;      //Enabling PA0 and PA1 as Digital Pins
    gpio_port->AFSEL |= 0x3;    //Enabling PA0 and PA1 Alternate Function Bits
    gpio_port->PCTL |= 0x11;    //Enabling PA0 and PA1 as UART0 Pins through PCTL

    UART_TypeDef *uart_port = GET_UART_BASE(UART0);
    uart_port->CTL &= ~(1U);
    uart_port->IBRD = 8;
    uart_port->FBRD = 44;
    uart_port->LCRH  = 0x60;
    (*(volatile uint32_t *)((uint8_t *)uart_port + 0xFC8)) = 0;
    uart_port->CTL |= (0x301U);
}