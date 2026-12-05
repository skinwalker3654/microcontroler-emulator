#include "../header/mcu.h"

int main(void) {
    MCU mcu = mcu_init();

    uint8_t program[] = {
        LDA_I,0xff,0xff,
        STA,0xf0,0x00,
        LDX_I,0x00,0x00,
        CMX_I,0x00,0x05,
        JZ,0x00,0x1f,
        LDA_I,0x00,0x01,
        STA,0xf0,0x02,
        LDA_I,0x00,0x00,
        STA,0xf0,0x02,
        INX,
        JMP,0x00,0x09,
        HLT
    };

    mcu_load(&mcu,program,sizeof(program));
    mcu_execute(&mcu,1000000);

    return 0;
}
