#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>

#define RAM_SIZE 1024
#define ROM_SIZE (6*1024)
#define STACK_END 768
#define STACK_TOP (RAM_SIZE-1)

typedef struct {
    uint8_t ram[RAM_SIZE];
    uint8_t rom[ROM_SIZE];
} Memory;

int memory_read(Memory *m, uint16_t address, uint8_t *out);
int memory_write(Memory *m, uint16_t address, uint8_t byte);

#endif
