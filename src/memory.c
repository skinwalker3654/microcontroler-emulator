#include "../header/memory.h"
#include <stdio.h>

int memory_read(Memory *m, uint16_t address, uint8_t *out) {
    if(!m || !out) {
        printf("error at memory_read: Memory struct passed as NULL\n");
        return 0;
    }

    if(address >= RAM_SIZE) {
        printf("error at memory_read: Address index '%d' out of memory bounds\n",address);
        return 0;
    }

    *out = m->ram[address];
    return 1;
}

int memory_write(Memory *m, uint16_t address, uint8_t byte) {
    if(!m) {
        printf("error at memory_write: Memory struct passed as NULL\n");
        return 0;
    }

    if(address >= RAM_SIZE) {
        printf("error at memory_write: Address index '%d' out of memory bounds\n",address);
        return 0;
    }

    m->ram[address] = byte;
    return 1;
}
