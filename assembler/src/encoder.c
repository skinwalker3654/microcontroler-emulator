#include "../header/encoder.h"
#include <stdio.h>

void encode_instructions(Instruction_list *list) {
    FILE *file = fopen("out.bin","wb");
    if(!file) {
        printf("error at encode_instructions: Failed to create 'out.bin' file\n");
        return;
    }

    for(int i=0; i<list->count; i++) {
        fwrite(&list->ins[i].opcode,1,sizeof(uint8_t),file);
        if(list->ins[i].has_operand) {
            uint8_t high = (uint8_t)(list->ins[i].operand >> 8) & 0xff;
            uint8_t low = (uint8_t)list->ins[i].operand & 0xff;
            fwrite(&high,sizeof(uint8_t),1,file);
            fwrite(&low,sizeof(uint8_t),1,file);
        }
    }

    fclose(file);
}
