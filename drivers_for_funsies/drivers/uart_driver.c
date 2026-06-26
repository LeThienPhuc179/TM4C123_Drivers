#include "uart_driver.h"
#include "gpio_driver.h"

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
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
UART0_Init(uint32_t IntegerDivisor, uint32_t FractionalDivisor){
    //Enabling UART0 Module
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCUART))) |= (1U << UART0);
    uint32_t PR_UART =  (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    do {
        PR_UART = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    } while (PR_UART == 0);

    //Enabling GPIOA for AFSEL
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCGPIO))) |= (1U << PORT_A);
    uint32_t PR = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRGPIO))) & (1U << 0);
    do {
        PR = (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRGPIO))) & (1U << 0);
    } while (PR == 0);

    //AFSEL Bit Enabling
    GPIO_TypeDef *gpio_port = GET_GPIO_BASE(APB, PORT_A);
    gpio_port->DEN |= 0x3;      //Enabling PA0 and PA1 as Digital Pins
    gpio_port->AFSEL |= 0x3;    //Enabling PA0 and PA1 Alternate Function Bits
    gpio_port->PCTL |= 0x11;    //Enabling PA0 and PA1 as UART0 Pins through PCTL

    UART_TypeDef *uart_port = GET_UART_BASE(UART0);     //Baud Rate 115200: 
                                                        //Int = 8, Fract = 44
    uart_port->CTL &= ~(1U);
    uart_port->IBRD = IntegerDivisor;
    uart_port->FBRD = FractionalDivisor;
    uart_port->LCRH  = 0x60;
    (*(volatile uint32_t *)((uint8_t *)uart_port + 0xFC8)) = 0;
    uart_port->CTL |= (0x301U);
}

void output_char(UART_MODULE uartN, char val){
    UART_TypeDef *uart_mod = GET_UART_BASE(uartN);
    uint32_t TxFF = 0;
    
    do {
        TxFF = (uart_mod->FR) & 0x20;
    } while (TxFF != 0);

    uart_mod->DR = (uint8_t) val;
}

char read_char(UART_MODULE uartN){
    UART_TypeDef *uart_mod = GET_UART_BASE(uartN);
    uint32_t RxFE = 0;

    do {
        RxFE = (uart_mod->FR) & 0x10;
    }   while (RxFE != 0);

    return (char)(uart_mod->DR & 0xFF);
}
