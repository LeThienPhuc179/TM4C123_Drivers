#include "uart_driver.h"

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
    (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + RCGCUART))) |= (1U << 0);
    uint32_t PR_UART =  (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    do {
        PR_UART =  (*((volatile uint32_t *)(SYS_CONTROL_BASE_ADDR + PRUART))) & (1U << 0);
    } while (PR_UART == 0);

    UART_TypeDef *uart_port = GET_UART_BASE(UART0);
    
}