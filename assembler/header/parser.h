#ifndef PARSER_H
#define PARSER_H

#include "../header/tokenizer.h"
#include "../header/symbol.h"
#include <stdint.h>

typedef struct {
    uint8_t opcode;
    uint16_t operand;
    int has_operand;
} Instruction;

typedef struct {
    Instruction *ins;
    int count;
    int capacity;
} Instruction_list;

typedef struct {
    Lexer lx;
    Token current;
} Parser;

Parser parser_init(char *source);

Instruction_list *isa_list_create(void);
void isa_list_push(Instruction_list *list, Instruction ins);
void isa_list_destroy(Instruction_list *list);

Instruction_list *parse_program(Parser *ps, SymbolTable *tb);

#endif
