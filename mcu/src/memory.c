#include "../header/memory.h"
#include <stdio.h>

int memory_read16(Memory *m, uint16_t address, uint16_t *out) {
    if(!m || !out) {
        printf("error at memory_read: Memory struct passed as NULL\n");
        return 0;
    }

    if(address >= RAM_SIZE-1) {
        printf("error at memory_read: Address index '%d' out of memory bounds\n",address);
        return 0;
    }

    *out = ((uint16_t)m->ram[address] << 8) | (uint16_t)m->ram[address+1];
    return 1;
}

int memory_write16(Memory *m, uint16_t address, uint16_t byte) {
    if(!m) {
        printf("error at memory_write: Memory struct passed as NULL\n");
        return 0;
    }

    if(address >= RAM_SIZE-1) {
        printf("error at memory_write: Address index '%d' out of memory bounds\n",address);
        return 0;
    }

    m->ram[address] = ((uint8_t)byte >> 8) & 0xff;
    m->ram[address+1] = (uint8_t)byte & 0xff;

    return 1;
}
