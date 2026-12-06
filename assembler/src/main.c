#include "../header/encoder.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if(argc != 2) {
        printf("error: invalid ussage\n");
        printf("correct ussage: ./asm <file.asm>\n");
        return 1;
    }

    FILE *file = fopen(argv[1],"r");
    if(!file) {
        printf("error at main: Failed to open file '%s'\n",argv[1]);
        return 1;
    }

    fseek(file,0,SEEK_END);
    int size = ftell(file);
    rewind(file);

    char buffer[size+1];
    int len = fread(buffer,1,size,file);
    buffer[len] = '\0';

    fclose(file);

    Parser ps = parser_init(buffer);
    SymbolTable table = {0};

    Instruction_list *list = parse_program(&ps,&table);
    if(!list) return 1;

    encode_instructions(list);
    isa_list_destroy(list);

    return 0;
}
