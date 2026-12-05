#ifndef MCU_H
#define MCU_H

#include <stdio.h>

#include "cpu.h"
#include "gpio.h"
#include "memory.h"

typedef struct MCU {
    CPUcore core;
    Memory mem;
    GPIO gpio;
    uint64_t cycles;
} MCU;

MCU mcu_init(void);
int mcu_read16(MCU *mcu, uint16_t addr, uint16_t *out);
int mcu_write16(MCU *mcu, uint16_t addr, uint16_t value);

int mcu_load(MCU *mcu, uint8_t *program, size_t size);
int mcu_execute(MCU *mcu, uint64_t max_cycles);

#endif
