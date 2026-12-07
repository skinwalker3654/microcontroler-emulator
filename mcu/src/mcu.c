#include <string.h>
#include "../header/mcu.h"

MCU mcu_init() {
    MCU mcu = {0};
    mcu.core = cpu_core_init();
    mcu.gpio = gpio_init();
    return mcu;
}

int mcu_read16(MCU *mcu, uint16_t addr, uint16_t *out) {
    if(addr >= GPIO_BASE && addr <= GPIO_PINS_ADDR) 
        return gpio_read(&mcu->gpio,addr,out);

    return memory_read16(&mcu->mem,addr,out);
}

int mcu_write16(MCU *mcu, uint16_t addr, uint16_t value) {
    if(addr >= GPIO_BASE && addr <= GPIO_OUT_ADDR)
        return gpio_write(&mcu->gpio,addr,value);

    return memory_write16(&mcu->mem,addr,value);
}

int mcu_load(MCU *mcu, char *filename) {
    if(!mcu || !filename) {
        printf("error: user passe NULL\n");
        return 0;
    }

    memset(mcu->mem.rom,0,ROM_SIZE);
    mcu->core.pc = 0;
    mcu->core.halted = false;
    mcu->cycles = 0;
    mcu->core.sp = STACK_TOP;

    FILE *file = fopen(filename,"rb");
    if(!file) {
        printf("error: failed to load program to the mcu\n");
        return 0;
    }

    uint8_t byte;
    for(int i=0; fread(&byte,1,sizeof(uint8_t),file); i++) {
        if(i >= ROM_SIZE) {
            printf("error: program too big (%d > %d)\n",i,ROM_SIZE);
            memset(mcu->mem.rom,0,ROM_SIZE);
            fclose(file);
            return 0;
        }

        mcu->mem.rom[i] = byte;
    }

    fclose(file);
    return 1;
}

/* WARNING
 *
 * The lines that have "DEBUG LINE" on them means they are here only for DEBUGING
 * Reasons, so the original program should not have them */
int mcu_execute(MCU *mcu, uint64_t max_cycles) {
    uint16_t last_led = 0; /* DEBUG LINE */
    while(!mcu->core.halted && mcu->cycles < max_cycles) {
        if(!cpu_step(mcu)) return 0;

        uint16_t led = mcu->gpio.pins & 1; /* DEBUG LINE */
        if(led != last_led) { /* DEBUG LINE */
            printf("%s\n",led ? "ON" : "OFF"); /* DEBUG LINE */
            last_led = led; /* DEBUG LINE */
        } /* DEBUG LINE */

        mcu->cycles++;
    }

    return 1;
}
