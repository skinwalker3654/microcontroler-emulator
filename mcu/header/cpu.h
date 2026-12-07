#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>
#include "memory.h"

#define MAX_REGISTERS 3
typedef struct {
    uint16_t regs[MAX_REGISTERS]; // A X Y
    uint16_t pc;
    uint16_t sp;
    uint8_t flags; // Z C N V
    bool halted;
} CPUcore;

enum Flags {
    FLAG_Z = 0x01,
    FLAG_C = 0x02,
    FLAG_N = 0x04,
    FLAG_V = 0x08,
};

enum Regs {
    REG_A,
    REG_X,
    REG_Y,
};

enum Opcode {
    NOP = 0x00, // DOES NOTHING
    HLT = 0x01,  // halted = TRUE (stops CPU)

    /* IMMIDIATE INSTRUCTIONS */
    LDA_I = 0x10, // A = IMM
    LDX_I = 0x11, // X = IMM
    LDY_I = 0x12, // Y = IMM
    LDS_I = 0x13, // SP = IMM
    ADD_I = 0x14, // A += IMM
    SUB_I = 0x15, // A -= IMM
    MUL_I = 0x16, // A *= IMM 
    AND_I = 0x17, // A &= IMM
    OR_I = 0x18, // A |= IMM
    XOR_I = 0x19, // A ^= IMM
    NOT_A = 0x20, // A = ~A
    SHL_I = 0x21, // A << IMM
    SHR_I = 0x22, // A >> IMM
    CMA_I = 0x23, // CMP A with IMM
    CMY_I = 0x24, // CMP Y with IMM
    CMX_I = 0x25, // CMP X with IMM
    
    /* MEMORY INSTRUCTIONS */
    LDA_M = 0x26, // A = mem[ADDR]
    LDX_M = 0x27, // X = mem[ADDR]
    LDY_M = 0x28, // Y = mem[ADDR]
    LDS_M = 0x29, // SP = mem[ADDR]
    LDAX = 0x30, // A = mem[X]
    LDAY = 0x31, // A = mem[Y]
    ADD_M = 0x32, // A += mem[ADDR]
    SUB_M = 0x33, // A -= mem[ADDR]
    MUL_M = 0x34, // A *= mem[ADDR]
    AND_M = 0x35, // A &= mem[ADDR]
    OR_M = 0x36, // A |= mem[addr]
    XOR_M = 0x37, // A ^= mem[addr]
    NOT_M = 0x38, // mem[addr] = ~mem[addr]
    SHL_M = 0x39, // A << mem[addr]
    SHR_M = 0x40, // A >> mem[addr]
    CMA_M = 0x41, // CMP A with mem[addr]
    CMY_M = 0x42, // CMP Y with mem[addr]
    CMX_M = 0x43, // CMP X with mem[addr]

    /* STORING INSTRUCTIONS */
    STA = 0x44, // mem[addr] = A
    STX = 0x45, // mem[addr] = X
    STY = 0x46, // mem[addr] = Y
    STAX = 0x47, // mem[X] = A
    STAY = 0x48, // mem[Y] = A
                
    /* REGISTER INSTRUCTIONS */
    INX = 0x49, // X++
    INY = 0x50, // Y++
    DEX = 0x51, // X--
    DEY = 0x52, // Y--
    AX = 0x53, // X = A
    AY = 0x54, // Y = A
    XA = 0x55, // A = X
    YA = 0x56, // A = Y

    /* CTRL FLOW INSTRUCTIONS */
    JMP = 0x57, // PC = addr
    JZ = 0x58, // IF(ZFLAG) PC = addr
    JNZ = 0x59, // IF(!ZFLAG) PC = addr
    JC = 0x60,  // IF(CFLAG) PC = addr
    JNC = 0x61, // IF(!CFLAG) PC = addr
    JV = 0x62, // IF(VFLAG) PC = addr
    JNV = 0x63, // IF(!VFLAG) PC = addr
    JN = 0x64, // IF(NFLAG) PC = addr
    JNN = 0x65, // IF(!NFLAG) PC = addr

    /* STACK INSTRUCTIONS */
    PUA = 0x66, // PUSH(A)
    POA = 0x67, // POP(A)
    CALL = 0x68, // PUSH(PC) PC = addr
    RET = 0x69, // POP(PC)
};

typedef struct MCU MCU;
CPUcore cpu_core_init(void);

int cpu_fetch8(MCU *mcu, uint8_t *out);
int cpu_fetch16(MCU *mcu, uint16_t *out);

int cpu_push8(MCU *mcu, uint8_t value);
int cpu_push16(MCU *mcu, uint16_t value);

int cpu_pop8(MCU *mcu, uint8_t *out);
int cpu_pop16(MCU *mcu, uint16_t *out);

int cpu_step(MCU *mcu);

#endif

