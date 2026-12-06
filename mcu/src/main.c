#include "../header/mcu.h"
#include <stdlib.h>

int main(int argc, char **argv) {
    if(argc != 3) {
        printf("error: invalid ussage\n");
        printf("correct ussage: ./mcu-emulator <file.bin> <max_cycles>\n");
        return 1;
    }

    char *endPtr;
    long max_cycles = strtol(argv[2],&endPtr,10);
    if(*endPtr != '\0') {
        printf("error: invalid value for max_cycles '%s'\n",argv[2]);
        return 1;
    }

    MCU mcu = mcu_init();
    if(!mcu_load(&mcu,argv[1])) return 1;
    if(!mcu_execute(&mcu,max_cycles)) return 1;

    return 0;
}
