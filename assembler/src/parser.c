#include "../header/parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

Parser parser_init(char *source) {
    Parser new;
    new.lx = lexer_init(source);
    new.current = lexer_get_next(&new.lx);
    return new;
}

Instruction_list *isa_list_create(void) {
    Instruction_list *list = malloc(sizeof(Instruction_list));
    if(!list) return NULL;

    list->ins = malloc(sizeof(Instruction)*2);
    if(!list->ins) {
        free(list);
        return NULL;
    }

    list->capacity = 2;
    list->count = 0;

    return list;
}

void isa_list_push(Instruction_list *list, Instruction ins) {
    if(list->count >= list->capacity) {
        int temp_cap = list->capacity*2;
        Instruction *temp = realloc(list->ins,sizeof(Instruction)*temp_cap);
        if(!temp) {
            printf("error at isa_list_push: failed to add Instruction\n");
            return;
        }
        
        list->ins = temp;
        list->capacity = temp_cap;
    }

    list->ins[list->count] = ins;
    list->count++;
}

void isa_list_destroy(Instruction_list *list) {
    free(list->ins);
    free(list);
}

static int match(Parser *ps, TokenType type) {
    return ps->current.type == type;
}

static void advance(Parser *ps) {
    ps->current = lexer_get_next(&ps->lx);
}

static int instruction_size(TokenType type) {
    switch(type) {
        case TOK_NOP:
        case TOK_HLT:
        case TOK_NOT_A:
        case TOK_INX:
        case TOK_INY:
        case TOK_DEX:
        case TOK_DEY:
        case TOK_STAX:
        case TOK_STAY:
        case TOK_LDAX:
        case TOK_LDAY:
        case TOK_AX:
        case TOK_AY:
        case TOK_XA:
        case TOK_YA:
        case TOK_PUA:
        case TOK_POA:
        case TOK_RET:
            return 1;
        default:
            return 3;
    }
}

static void parse_labels(Parser *ps, SymbolTable *table) {
    int addr = 0;
    while(!match(ps,TOK_EOF)) {
        if(match(ps,TOK_LABEL)) {
            symbol_add(table,ps->current.value,addr);
        } else if(ps->current.type >= TOK_NOP && ps->current.type <= TOK_RET) {
            addr += instruction_size(ps->current.type);
        }

        advance(ps);
    }

    ps->lx.pos = 0;
    ps->lx.line = 1;
    ps->current = lexer_get_next(&ps->lx);
}

static int parse_ins(Parser *ps, SymbolTable *table, Instruction *out) {
    if(match(ps,TOK_LABEL)) advance(ps);

    if(match(ps,TOK_LDA_I) ||
            match(ps,TOK_LDX_I) ||
            match(ps,TOK_LDY_I) ||
            match(ps,TOK_LDS_I) ||
            match(ps,TOK_ADD_I) ||
            match(ps,TOK_SUB_I) ||
            match(ps,TOK_MUL_I) ||
            match(ps,TOK_AND_I) ||
            match(ps,TOK_OR_I) ||
            match(ps,TOK_XOR_I) ||
            match(ps,TOK_SHL_I) ||
            match(ps,TOK_SHR_I) ||
            match(ps,TOK_CMA_I) ||
            match(ps,TOK_CMX_I) ||
            match(ps,TOK_CMY_I)) {
        int line = ps->current.line;
        uint8_t type = (uint8_t)ps->current.type;
        advance(ps);

        if(!match(ps,TOK_VALUE)) {
            printf("error at line %d: expected immidiate after opcode\n",line);
            return 0;
        }

        uint16_t num = (uint16_t)atoi(ps->current.value);
        advance(ps);

        *out = (Instruction){type,num,1};
        return 1;
    } else if(match(ps,TOK_LDA_M) ||
            match(ps,TOK_LDX_M) ||
            match(ps,TOK_LDY_M) ||
            match(ps,TOK_LDS_M) ||
            match(ps,TOK_ADD_M) ||
            match(ps,TOK_SUB_M) ||
            match(ps,TOK_MUL_M) ||
            match(ps,TOK_AND_M) ||
            match(ps,TOK_OR_M) ||
            match(ps,TOK_XOR_M) ||
            match(ps,TOK_SHL_M) ||
            match(ps,TOK_SHR_M) ||
            match(ps,TOK_CMA_M) ||
            match(ps,TOK_CMY_M) ||
            match(ps,TOK_CMX_M) ||
            match(ps,TOK_STA) ||
            match(ps,TOK_STX) ||
            match(ps,TOK_STY) ||
            match(ps,TOK_JMP) ||
            match(ps,TOK_JZ) ||
            match(ps,TOK_JNZ) ||
            match(ps,TOK_JC) ||
            match(ps,TOK_JNC) ||
            match(ps,TOK_JV) ||
            match(ps,TOK_JNV) ||
            match(ps,TOK_JN) ||
            match(ps,TOK_JNN) ||
            match(ps,TOK_CALL) ||
            match(ps,TOK_NOT_M)) {
        int line = ps->current.line;
        uint8_t type = (uint8_t)ps->current.type;
        advance(ps);

        if(!match(ps,TOK_ADDRESS)) {
            printf("error at line %d: Expected address after opcode\n",line);
            return 0;
        }

        char *endPtr;
        errno = 0;

        unsigned long num = strtoul(ps->current.value,&endPtr,10);
        if(ps->current.value == endPtr || *endPtr != '\0' || errno == ERANGE || num > UINT16_MAX) {
            int index = symbol_find(table,ps->current.value);
            if(index == -1) {
                printf("error at line %d: Invalid memory address '%s'\n",line,ps->current.value);
                return 0;
            }

            advance(ps);
            *out = (Instruction){type,table->symbols[index].address,1};
            return 1;
        }

        advance(ps);
        *out = (Instruction){type,(uint16_t)num,1};
        return 1;
    } else if(match(ps,TOK_NOP) ||
                match(ps,TOK_HLT) ||
                match(ps,TOK_STAX) ||
                match(ps,TOK_STAY) ||
                match(ps,TOK_LDAX) ||
                match(ps,TOK_LDAY) ||
                match(ps,TOK_INX) ||
                match(ps,TOK_INY) ||
                match(ps,TOK_DEX) ||
                match(ps,TOK_DEY) ||
                match(ps,TOK_RET) ||
                match(ps,TOK_PUA) ||
                match(ps,TOK_POA) ||
                match(ps,TOK_AX) ||
                match(ps,TOK_XA) ||
                match(ps,TOK_AY) ||
                match(ps,TOK_YA) || 
                match(ps,TOK_NOT_A)) {
        uint8_t type = (uint8_t)ps->current.type;
        advance(ps);

        *out = (Instruction){type,0,0};
        return 1;
    }

    printf("error at line %d: Invalid instruction\n",ps->current.line);
    return 0;
}

Instruction_list *parse_program(Parser *ps, SymbolTable *tb) {
    parse_labels(ps,tb);

    Instruction_list *list = isa_list_create();
    if(!list) return NULL;

    while(!match(ps,TOK_EOF)) {
        Instruction ins;
        if(!parse_ins(ps,tb,&ins)) {
            isa_list_destroy(list);
            return NULL;
        }

        isa_list_push(list,ins);
    }

    return list;
}
