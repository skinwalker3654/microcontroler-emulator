#include "../header/mcu.h"

int main(void) {
    MCU mcu = mcu_init();

    uint8_t program[] = {
        LDA_I,0xff,
        STA,0xf0,0x00,
        LDX_I,0,
        CMX_I,5,
        JZ,0x00,0x1a,
        LDA_I,1,
        STA,0xf0,0x01,
        LDA_I,0,
        STA,0xf0,0x01,
        INX,
        JMP,0x00,0x07,
        HLT,
    };

    mcu_load(&mcu,program,sizeof(program));
    mcu_execute(&mcu,1000000);

    return 0;
}
