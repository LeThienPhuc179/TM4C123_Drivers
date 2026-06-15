#include "interrupt.h"

#define VTOR  (*((volatile uint32_t *)0xE000ED08))

static void (*ram_vectors[155])(void);

void VectorTable_Init(void){
    uint32_t *flash_table = (uint32_t *)0x00000000;
    for (int i = 0; i < 155; i++){
        ram_vectors[i] = (void (*)(void))flash_table[i];    //COPY THE CONTENT OF THE DEFAULT
                                                            // VECTOR TABLE TO A HOLDER
    }
    VTOR = (uint32_t)ram_vectors;       //MOVING THE NVIC VECTOR TABLE TO A DIFFERENT ADDRESS
}

void VectorTable_SetIRQ(uint32_t irq_num, void (*handler)(void)){
    ram_vectors[irq_num + 16] = handler;
}