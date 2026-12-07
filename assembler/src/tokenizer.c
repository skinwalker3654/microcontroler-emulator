#include "../header/tokenizer.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

Token make_token(TokenType type, char *value, int line) {
    Token new = {.type=type,.line=line};
    if(value)
        strcpy(new.value,value);

    return new;
}

Lexer lexer_init(char *source) {
    Lexer new;
    strcpy(new.source,source);
    new.pos = 0;
    new.line = 1;
    return new;
}

static char advance(Lexer *lx) {
    char ch = lx->source[lx->pos++];
    if(ch == '\n') lx->line++;
    return ch;
}

Token lexer_get_next(Lexer *lx) {
    while(isspace(lx->source[lx->pos])) advance(lx);
    int line = lx->line;

    if(lx->source[lx->pos] == '\0') return make_token(TOK_EOF,NULL,line);

    if(lx->source[lx->pos] == '#') {
        advance(lx);

        char buffer[VAL_SIZE];
        int count = 0;

        while(isdigit(lx->source[lx->pos])) {
            buffer[count++] = advance(lx);
        }

        buffer[count] = '\0';
        return make_token(TOK_VALUE,buffer,line);
    }

    if(lx->source[lx->pos] == '$') {
        advance(lx);

        char buffer[VAL_SIZE];
        int count = 0;

        while(isalnum(lx->source[lx->pos])) {
            buffer[count++] = advance(lx);
        }

        buffer[count] = '\0';
        return make_token(TOK_ADDRESS,buffer,line);
    }

    if(lx->source[lx->pos] == ':') {
        advance(lx);

        char buffer[VAL_SIZE];
        int count = 0;

        while(isalnum(lx->source[lx->pos])) {
            buffer[count++] = advance(lx);
        }

        buffer[count] = '\0';
        return make_token(TOK_LABEL,buffer,line);
    }

    if(isalpha(lx->source[lx->pos])) {
        char buffer[VAL_SIZE];
        int count = 0;

        while(isalnum(lx->source[lx->pos]) || lx->source[lx->pos] == '_') {
            buffer[count++] = toupper(advance(lx));
        }

        buffer[count] = '\0';
        if(strcmp(buffer,"NOP")==0) {
            return make_token(TOK_NOP,NULL,line);
        } else if(strcmp(buffer,"HLT")==0) {
            return make_token(TOK_HLT,NULL,line);
        } else if(strcmp(buffer,"LDA_I")==0) {
            return make_token(TOK_LDA_I,NULL,line);
        } else if(strcmp(buffer,"LDX_I")==0) {
            return make_token(TOK_LDX_I,NULL,line);
        } else if(strcmp(buffer,"LDY_I")==0) {
            return make_token(TOK_LDY_I,NULL,line);
        } else if(strcmp(buffer,"LDS_I")==0) {
            return make_token(TOK_LDS_I,NULL,line);
        } else if(strcmp(buffer,"ADD_I")==0) {
            return make_token(TOK_ADD_I,NULL,line);
        } else if(strcmp(buffer,"SUB_I")==0) {
            return make_token(TOK_SUB_I,NULL,line);
        } else if(strcmp(buffer,"MUL_I")==0) {
            return make_token(TOK_MUL_I,NULL,line);
        } else if(strcmp(buffer,"AND_I")==0) {
            return make_token(TOK_AND_I,NULL,line);
        } else if(strcmp(buffer,"OR_I")==0) {
            return make_token(TOK_OR_I,NULL,line);
        } else if(strcmp(buffer,"XOR_I")==0) {
            return make_token(TOK_XOR_I,NULL,line);
        } else if(strcmp(buffer,"NOT_A")==0) {
            return make_token(TOK_NOT_A,NULL,line);
        } else if(strcmp(buffer,"SHL_I")==0) {
            return make_token(TOK_SHL_I,NULL,line);
        } else if(strcmp(buffer,"SHR_I")==0) {
            return make_token(TOK_SHR_I,NULL,line);
        } else if(strcmp(buffer,"CMA_I")==0) {
            return make_token(TOK_CMA_I,NULL,line);
        } else if(strcmp(buffer,"CMY_I")==0) {
            return make_token(TOK_CMY_I,NULL,line);
        } else if(strcmp(buffer,"CMX_I")==0) {
            return make_token(TOK_CMX_I,NULL,line);
        }

        else if(strcmp(buffer,"LDA_M")==0) {
            return make_token(TOK_LDA_M,NULL,line);
        } else if(strcmp(buffer,"LDX_M")==0) {
            return make_token(TOK_LDX_M,NULL,line);
        } else if(strcmp(buffer,"LDY_M")==0) {
            return make_token(TOK_LDY_M,NULL,line);
        } else if(strcmp(buffer,"LDS_M")==0) {
            return make_token(TOK_LDS_M,NULL,line);
        } else if(strcmp(buffer,"LDAX")==0) {
            return make_token(TOK_LDAX,NULL,line);
        } else if(strcmp(buffer,"LDAY")==0) {
            return make_token(TOK_LDAY,NULL,line);
        } else if(strcmp(buffer,"ADD_M")==0) {
            return make_token(TOK_ADD_M,NULL,line);
        } else if(strcmp(buffer,"SUB_M")==0) {
            return make_token(TOK_SUB_M,NULL,line);
        } else if(strcmp(buffer,"MUL_M")==0) {
            return make_token(TOK_MUL_M,NULL,line);
        } else if(strcmp(buffer,"AND_M")==0) {
            return make_token(TOK_AND_M,NULL,line);
        } else if(strcmp(buffer,"XOR_M")==0) {
            return make_token(TOK_XOR_M,NULL,line);
        } else if(strcmp(buffer,"OR_M")==0) {
            return make_token(TOK_OR_M,NULL,line);
        } else if(strcmp(buffer,"NOT_M")==0) {
            return make_token(TOK_NOT_M,NULL,line);
        } else if(strcmp(buffer,"SHL_M")==0) {
            return make_token(TOK_SHL_M,NULL,line);
        } else if(strcmp(buffer,"SHR_M")==0) {
            return make_token(TOK_SHR_M,NULL,line);
        } else if(strcmp(buffer,"CMA_M")==0) {
            return make_token(TOK_CMA_M,NULL,line);
        } else if(strcmp(buffer,"CMX_M")==0) {
            return make_token(TOK_CMX_M,NULL,line);
        } else if(strcmp(buffer,"CMY_M")==0) {
            return make_token(TOK_CMY_M,NULL,line);
        }

        else if(strcmp(buffer,"STA")==0) {
            return make_token(TOK_STA,NULL,line);
        } else if(strcmp(buffer,"STX")==0) {
            return make_token(TOK_STX,NULL,line);
        } else if(strcmp(buffer,"STY")==0) {
            return make_token(TOK_STY,NULL,line);
        } else if(strcmp(buffer,"STAX")==0) {
            return make_token(TOK_STAX,NULL,line);
        } else if(strcmp(buffer,"STAY")==0) {
            return make_token(TOK_STAY,NULL,line);
        }

        else if(strcmp(buffer,"INX")==0) {
            return make_token(TOK_INX,NULL,line);
        } else if(strcmp(buffer,"INY")==0) {
            return make_token(TOK_INY,NULL,line);
        } else if(strcmp(buffer,"DEX")==0) {
            return make_token(TOK_DEX,NULL,line);
        } else if(strcmp(buffer,"DEY")==0) {
            return make_token(TOK_DEY,NULL,line);
        }

        else if(strcmp(buffer,"AX")==0) {
            return make_token(TOK_AX,NULL,line);
        } else if(strcmp(buffer,"AY")==0) {
            return make_token(TOK_AY,NULL,line);
        } else if(strcmp(buffer,"XA")==0) {
            return make_token(TOK_XA,NULL,line);
        } else if(strcmp(buffer,"YA")==0) {
            return make_token(TOK_YA,NULL,line);
        }

        else if(strcmp(buffer,"JMP")==0) {
            return make_token(TOK_JMP,NULL,line);
        } else if(strcmp(buffer,"JZ")==0) {
            return make_token(TOK_JZ,NULL,line);
        } else if(strcmp(buffer,"JNZ")==0) {
            return make_token(TOK_JNZ,NULL,line);
        } else if(strcmp(buffer,"JC")==0) {
            return make_token(TOK_JC,NULL,line);
        } else if(strcmp(buffer,"JNC")==0) {
            return make_token(TOK_JNC,NULL,line);
        } else if(strcmp(buffer,"JN")==0) {
            return make_token(TOK_JN,NULL,line);
        } else if(strcmp(buffer,"JNN")==0) {
            return make_token(TOK_JNN,NULL,line);
        } else if(strcmp(buffer,"JV")==0) {
            return make_token(TOK_JV,NULL,line);
        } else if(strcmp(buffer,"JNV")==0) {
            return make_token(TOK_JNV,NULL,line);
        }

        else if(strcmp(buffer,"PUA")==0) {
            return make_token(TOK_PUA,NULL,line);
        } else if(strcmp(buffer,"POA")==0) {
            return make_token(TOK_POA,NULL,line);
        } else if(strcmp(buffer,"CALL")==0) {
            return make_token(TOK_CALL,NULL,line);
        } else if(strcmp(buffer,"RET")==0) {
            return make_token(TOK_RET,NULL,line);
        } else {
            printf("error at line %d: invalid instruction '%s'\n",line,buffer);
            return make_token(TOK_ERR,buffer,line);
        }
    }

    printf("error at line %d: invalid symbol '%c'\n",line,lx->source[lx->pos]);
    advance(lx);

    return make_token(TOK_ERR,NULL,line);
}

void print_token(Token tk) {
    switch(tk.type) {
        case TOK_ADDRESS:
            printf("%d: ADDR(%s)\n",tk.line,tk.value);
            break;
        case TOK_VALUE:
            printf("%d: VAL(%s)\n",tk.line,tk.value);
            break;
        case TOK_LABEL:
            printf("%d: LAB(%s)\n",tk.line,tk.value);
            break;
        case TOK_ADD_I:
            printf("%d: ADD_I\n",tk.line);
            break;
        case TOK_ADD_M:
            printf("%d: ADD_M\n",tk.line);
            break;
        case TOK_AND_I:
            printf("%d: AND_I\n",tk.line);
            break;
        case TOK_AND_M:
            printf("%d: AND_M\n",tk.line);
            break;
        case TOK_AX:
            printf("%d: AX\n",tk.line);
            break;
        case TOK_AY:
            printf("%d: AY\n",tk.line);
            break;
        case TOK_CALL:
            printf("%d: CALL\n",tk.line);
            break;
        case TOK_CMA_I:
            printf("%d: CMA_I\n",tk.line);
            break;
        case TOK_CMA_M:
            printf("%d: CMA_M\n",tk.line);
            break;
        case TOK_CMX_I:
            printf("%d: CMX_I\n",tk.line);
            break;
        case TOK_CMX_M:
            printf("%d: CMX_M\n",tk.line);
            break;
        case TOK_CMY_I:
            printf("%d: CMY_I\n",tk.line);
            break;
        case TOK_CMY_M:
            printf("%d: TOK_CMY_M\n",tk.line);
            break;
        case TOK_DEX:
            printf("%d: DEX\n",tk.line);
            break;
        case TOK_DEY:
            printf("%d: DEY\n",tk.line);
            break;
        case TOK_EOF:
            printf("%d: EOF\n",tk.line);
            break;
        case TOK_ERR:
            printf("%d: ERR(%s)\n",tk.line,tk.value);
            break;
        case TOK_HLT:
            printf("%d: HLT\n",tk.line);
            break;
        case TOK_INX:
            printf("%d: INX\n",tk.line);
            break;
        case TOK_INY:
            printf("%d: INY\n",tk.line);
            break;
        case TOK_JC:
            printf("%d: JC\n",tk.line);
            break;
        case TOK_JMP:
            printf("%d: JMP\n",tk.line);
            break;
        case TOK_JN:
            printf("%d: JN\n",tk.line);
            break;
        case TOK_JNC:
            printf("%d: JNC\n",tk.line);
            break;
        case TOK_JNN:
            printf("%d: JNN\n",tk.line);
            break;
        case TOK_JNV:
            printf("%d: JNV\n",tk.line);
            break;
        case TOK_JNZ:
            printf("%d: JNZ\n",tk.line);
            break;
        case TOK_JV:
            printf("%d: JV\n",tk.line);
            break;
        case TOK_JZ:
            printf("%d: JZ\n",tk.line);
            break;
        case TOK_LDA_I:
            printf("%d: LDA_I\n",tk.line);
            break;
        case TOK_LDA_M:
            printf("%d: LDA_M\n",tk.line);
            break;
        case TOK_LDS_I:
            printf("%d: LDS_I\n",tk.line);
            break;
        case TOK_LDS_M:
            printf("%d: LDS_M\n",tk.line);
            break;
        case TOK_LDX_I:
            printf("%d: LDX_I\n",tk.line);
            break;
        case TOK_LDX_M:
            printf("%d: LDX_M\n",tk.line);
            break;
        case TOK_LDY_I:
            printf("%d: LDY_I\n",tk.line);
            break;
        case TOK_LDY_M:
            printf("%d: LDY_M\n",tk.line);
            break;
        case TOK_MUL_I:
            printf("%d: MUL_I\n",tk.line);
            break;
        case TOK_MUL_M:
            printf("%d: MUL_M\n",tk.line);
            break;
        case TOK_NOP:
            printf("%d: NOP\n",tk.line);
            break;
        case TOK_NOT_A:
            printf("%d: NOT_A\n",tk.line);
            break;
        case TOK_NOT_M:
            printf("%d: NOT_M\n",tk.line);
            break;
        case TOK_OR_I:
            printf("%d: OR_I\n",tk.line);
            break;
        case TOK_OR_M:
            printf("%d: OR_M\n",tk.line);
            break;
        case TOK_POA:
            printf("%d: POA\n",tk.line);
            break;
        case TOK_PUA:
            printf("%d: PUA\n",tk.line);
            break;
        case TOK_RET:
            printf("%d: RET\n",tk.line);
            break;
        case TOK_SHL_I:
            printf("%d: SHL_I\n",tk.line);
            break;
        case TOK_SHL_M:
            printf("%d: SHL_M\n",tk.line);
            break;
        case TOK_SHR_I:
            printf("%d: SHR_I\n",tk.line);
            break;
        case TOK_SHR_M:
            printf("%d: SHR_M\n",tk.line);
            break;
        case TOK_STA:
            printf("%d: STA\n",tk.line);
            break;
        case TOK_STAX:
            printf("%d: STAX\n",tk.line);
            break;       
        case TOK_STAY:
            printf("%d: STAY\n",tk.line);
            break;
        case TOK_STX:
            printf("%d: STX\n",tk.line);
            break;
        case TOK_STY:
            printf("%d: STY\n",tk.line);
            break;
        case TOK_SUB_I:
            printf("%d: SUB_I\n",tk.line);
            break;
        case TOK_SUB_M:
            printf("%d: SUB_M\n",tk.line);
            break;
        case TOK_XA:
            printf("%d: XA\n",tk.line);
            break;
        case TOK_XOR_I:
            printf("%d: XOR_I\n",tk.line);
            break;
        case TOK_XOR_M:
            printf("%d: XOR_M\n",tk.line);
            break;   
        case TOK_YA:
            printf("%d: YA\n",tk.line);
            break;
        case TOK_LDAX:
            printf("%d: LDAX\n",tk.line);
            break;
        case TOK_LDAY:
            printf("%d: LDAY\n",tk.line);
            break;
    }
}
