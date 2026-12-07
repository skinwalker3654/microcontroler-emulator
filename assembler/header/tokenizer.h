#ifndef TOKENIZER_H
#define TOKENIZER_H

#define VAL_SIZE 256
#define SRC_SIZE 1024

typedef enum {
    TOK_VALUE = 0x70,
    TOK_ADDRESS = 0x71,
    TOK_LABEL = 0x72,

    TOK_NOP = 0x00,
    TOK_HLT = 0x01,

    TOK_LDA_I = 0x10,
    TOK_LDX_I = 0x11,
    TOK_LDY_I = 0x12,
    TOK_LDS_I = 0x13,
    TOK_ADD_I = 0x14,
    TOK_SUB_I = 0x15,
    TOK_MUL_I = 0x16,
    TOK_AND_I = 0x17,
    TOK_OR_I = 0x18,
    TOK_XOR_I = 0x19,
    TOK_NOT_A = 0x20,
    TOK_SHL_I = 0x21,
    TOK_SHR_I = 0x22,
    TOK_CMA_I = 0x23,
    TOK_CMY_I = 0x24,
    TOK_CMX_I = 0x25,

    TOK_LDA_M = 0x26,
    TOK_LDX_M = 0x27,
    TOK_LDY_M = 0x28,
    TOK_LDS_M = 0x29,
    TOK_LDAX = 0x30,
    TOK_LDAY = 0x31,
    TOK_ADD_M = 0x32,
    TOK_SUB_M = 0x33,
    TOK_MUL_M = 0x34,
    TOK_AND_M = 0x35,
    TOK_OR_M = 0x36,
    TOK_XOR_M = 0x37,
    TOK_NOT_M = 0x38,
    TOK_SHL_M = 0x39,
    TOK_SHR_M = 0x40,
    TOK_CMA_M = 0x41,
    TOK_CMY_M = 0x42,
    TOK_CMX_M = 0x43,
 
    TOK_STA = 0x44,
    TOK_STX = 0x45,
    TOK_STY = 0x46,
    TOK_STAX = 0x47,
    TOK_STAY = 0x48,

    TOK_INX = 0x49,
    TOK_INY = 0x50,
    TOK_DEX = 0x51,
    TOK_DEY = 0x52,

    TOK_AX = 0x53,
    TOK_AY = 0x54,
    TOK_XA = 0x55,
    TOK_YA = 0x56,

    TOK_JMP = 0x57,
    TOK_JZ = 0x58,
    TOK_JNZ = 0x59,
    TOK_JC = 0x60,
    TOK_JNC = 0x61,
    TOK_JV = 0x62,
    TOK_JNV = 0x63,
    TOK_JN = 0x64,
    TOK_JNN = 0x65,

    TOK_PUA = 0x66,
    TOK_POA = 0x67,
    TOK_CALL = 0x68,
    TOK_RET = 0x69,

    TOK_EOF = 0x73,
    TOK_ERR = 0x74,
} TokenType;

typedef struct {
    TokenType type;
    char value[VAL_SIZE];
    int line;
} Token;

Token make_token(TokenType type, char *value, int line);
void print_token(Token tk);

typedef struct {
    char source[SRC_SIZE];
    int pos;
    int line;
} Lexer;

Lexer lexer_init(char *source);
Token lexer_get_next (Lexer *lx);

#endif
