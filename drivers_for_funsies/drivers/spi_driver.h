#ifndef DRIVERS_SPI_DRIVER_H_
#define DRIVERS_SPI_DRIVER_H_

#include <stdint.h>
#include "gpio_driver.h"

#define SYS_CONTROL_BASE_ADDR   0x400FE000
#define RCGCSSI                 0x61C
#define PRSSI                   0xA1C

#define SSI0_BASE_ADDR          0x40008000
#define SSI1_BASE_ADDR          0x40009000
#define SSI2_BASE_ADDR          0x4000A000
#define SSI3_BASE_ADDR          0x4000B000

typedef struct
{
    uint32_t CR0;       //0x000
    uint32_t CR1;       //0x004
    uint32_t DR;        //0x008
    uint32_t SR;        //0x00C
    uint32_t CPSR;      //0x010
    uint32_t IM;        //0x014
    uint32_t RIS;       //0x018
    uint32_t MIS;       //0x01C
    uint32_t ICR;       //0x020
    uint32_t DMACTL;    //0x024
} SSI_TypeDef;

typedef enum {
    SSI0,
    SSI1,
    SSI2,
    SSI3
} SSIn;

typedef enum {
    MASTER,
    SLAVE
} SSI_MODE;

static SSI_TypeDef* const SSI_TABLE[] = {
    [SSI0] = (SSI_TypeDef *)SSI0_BASE_ADDR,
    [SSI1] = (SSI_TypeDef *)SSI1_BASE_ADDR,
    [SSI2] = (SSI_TypeDef *)SSI2_BASE_ADDR,
    [SSI3] = (SSI_TypeDef *)SSI3_BASE_ADDR
};

void SSI_Init(SSIn module, SSI_MODE mode_t);

#endif