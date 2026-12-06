#ifndef SYMBOL_H
#define SYMBOL_H

#include <stdint.h>

#define SYM_SIZE 64
#define MAX_SYMBOLS 100

typedef struct {
    char name[SYM_SIZE];
    uint16_t address;
} Symbol;

typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    int count;
} SymbolTable;

void symbol_add(SymbolTable *table, char *name, uint16_t address);
int symbol_find(SymbolTable *table, char *name);

#endif
