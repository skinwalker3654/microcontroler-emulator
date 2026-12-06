#include "../header/symbol.h"
#include <string.h>
#include <stdio.h>

void symbol_add(SymbolTable *table, char *name, uint16_t address) {
    if(table->count >= MAX_SYMBOLS) {
        printf("error at symbol_add: cannot add more symbols, out of memory\n");
        return;
    }
    
    strcpy(table->symbols[table->count].name,name);
    table->symbols[table->count].address = address;
    table->count++;
}

int symbol_find(SymbolTable *table, char *name) {
    for(int i=0; i<table->count; i++) {
        if(strcmp(table->symbols[i].name,name)==0) {
            return i;
        }
    }

    return -1;
}
