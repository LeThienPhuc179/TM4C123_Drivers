#ifndef INTERRUPT_DRIVER_H_
#define INTERRUPT_DRIVER_H_

#include <stdint.h>
#include <stdbool.h>

void VectorTable_Init();
void VectorTable_SetIRQ(uint32_t irq_num, void (*handler)(void));

#endif