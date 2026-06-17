#ifndef DRIVERS_UART_DRIVER_H_
#define DRIVERS_UART_DRIVER_H_

#include <stdint.h>
#include <stdbool.h>

#define CORE_PERIPH_BASE_ADDR   0xE000E000
#define EN0                     0x100
#define EN1                     0x104
#define EN2                     0x108
#define EN3                     0x10C

#define SYS_CONTROL_BASE_ADDR   0x400FE000
#define RCGCUART                0x618
#define PRUART                  0xA18

#define UART0_BASE_ADDR         0x4000C000
#define UART1_BASE_ADDR         0x4000D000
#define UART2_BASE_ADDR         0x4000E000
#define UART3_BASE_ADDR         0x4000F000
#define UART4_BASE_ADDR         0x40010000
#define UART5_BASE_ADDR         0x40011000
#define UART6_BASE_ADDR         0x40012000
#define UART7_BASE_ADDR         0x40013000

typedef struct {
    volatile uint32_t DR;       //0x000
    volatile uint32_t RSR_ECR;  //0x004
    volatile uint32_t _reserved[4]; //padding
    volatile uint32_t FR;       //0x018
    volatile uint32_t _reserved2; //0x01C OOPSIES
    volatile uint32_t ILPR;     //0x020
    volatile uint32_t IBRD;      //0x024
    volatile uint32_t FBRD;     //0x028
    volatile uint32_t LCRH;     //0x02C
    volatile uint32_t CTL;      //0x030
    volatile uint32_t IFLS;     //0x034
    volatile uint32_t IM;       //0x038
    volatile uint32_t RIS;      //0x03C
    volatile uint32_t MIS;      //0x040
    volatile uint32_t ICR;      //0x044
    volatile uint32_t DMACTL;   //0x048
} UART_TypeDef;

typedef enum {
    UART0 = 0,
    UART1 = 1,
    UART2 = 2,
    UART3 = 3,
    UART4 = 4,
    UART5 = 5,
    UART6 = 6,
    UART7 = 7
} UART_MODULE;
//Baud Rate 115200: Int = 8, Fract = 44
void    UART0_Init(uint32_t IntegerDivisor, uint32_t FractionalDivisor);

void    output_char(UART_MODULE uartN, uint8_t val);
uint8_t read_char(UART_MODULE uartN);

#endif