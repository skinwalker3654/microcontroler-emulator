#include "../header/cpu.h"
#include "../header/mcu.h"
#include "../header/memory.h"

CPUcore cpu_core_init(void) {
    CPUcore core = {0};
    core.sp = STACK_TOP;
    return core;
}

int cpu_fetch8(MCU *mcu, uint8_t *out) {
    if(mcu->core.pc >= ROM_SIZE) {
        printf("error at fetch8: Cannot read more memory, program counter reached the end of ROM\n");
        return 0;
    }

    uint8_t value = mcu->mem.rom[mcu->core.pc++];
    *out = value;
    return 1;
}

int cpu_fetch16(MCU *mcu, uint16_t *out) {
    if(mcu->core.pc > ROM_SIZE-2) {
        printf("error at fetch16: Cannot read more memory, program counter reached the end of ROM\n");
        return 0;
    }

    uint8_t high = mcu->mem.rom[mcu->core.pc++];
    uint8_t low = mcu->mem.rom[mcu->core.pc++];
    *out = low | ((uint16_t)high << 8);
    return 1;
}

int cpu_push16(MCU *mcu, uint16_t value) {
    if(mcu->core.sp < STACK_END+1) {
        printf("error at push16: Cannot push more values, stack is full\n");
        return 0;
    }

    uint16_t sp = mcu->core.sp;
    mcu->mem.ram[sp] = (uint8_t)value;
    mcu->mem.ram[sp-1] = (uint8_t)(value >> 8);

    mcu->core.sp-=2;
    return 1;
}

int cpu_pop16(MCU *mcu, uint16_t *out) {
    if(mcu->core.sp > STACK_TOP-2) {
        printf("error at pop16: Cannot pop any values, stack is empty\n");
        return 0;
    }

    uint16_t sp = mcu->core.sp;
    *out = ((uint16_t)mcu->mem.ram[sp+1] << 8) | (uint16_t)mcu->mem.ram[sp+2];
    mcu->core.sp+=2;

    return 1;
}

static void flags_set_zn(MCU *mcu, uint16_t result) {
    if(result == 0) mcu->core.flags |=  FLAG_Z;
    else            mcu->core.flags &= ~FLAG_Z;

    if(result & 0x8000) mcu->core.flags |=  FLAG_N;
    else              mcu->core.flags &= ~FLAG_N;
}

static void flags_set_c_add(MCU *mcu, uint32_t result) {
    if(result > 0xFFFF) mcu->core.flags |=  FLAG_C;
    else              mcu->core.flags &= ~FLAG_C;
}

static void flags_set_c_sub(MCU *mcu, uint16_t a, uint16_t b) {
    if(a < b) mcu->core.flags |= FLAG_C;
    else      mcu->core.flags &= ~FLAG_C;
}

static void flags_set_c_mul(MCU *mcu, uint32_t result) {
    if(result > 0xFFFF) mcu->core.flags |=  FLAG_C;
    else              mcu->core.flags &= ~FLAG_C;
}

static void flags_set_v_add(MCU *mcu, uint16_t a, uint16_t b, uint16_t result) {
    if(((a ^ result) & (b ^ result) & 0x8000)) mcu->core.flags |= FLAG_V;
    else                                     mcu->core.flags &= ~FLAG_V;
}

static void flags_set_v_sub(MCU *mcu, uint16_t a, uint16_t b, uint16_t result) {
    if(((a ^ b) & (a ^ result) & 0x8000)) mcu->core.flags |= FLAG_V;
    else                                mcu->core.flags &= ~FLAG_V;
}

int cpu_step(MCU *mcu) {
    if(mcu->core.halted) return 1;

    if(mcu->core.pc >= ROM_SIZE) {
        printf("error at cpu_step: PC had came to the end of ROM and the CPU is still not halted. AUTOHALTING NOW ...\n");
        mcu->core.halted = true;
        return 0;
    }

    uint8_t op_byte;
    if(!cpu_fetch8(mcu,&op_byte)) return 0;
    enum Opcode op = (enum Opcode)op_byte;

    switch(op) {
        case NOP: break;
        case HLT: mcu->core.halted=true; break;
        case LDA_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_A] = imm;
            flags_set_zn(mcu,imm);
            break;
        }
        case LDX_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_X] = imm;
            flags_set_zn(mcu,imm);
            break;
        }
        case LDY_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_Y] = imm;
            flags_set_zn(mcu,imm);
            break;
        }
        case LDS_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu,&imm)) return 0;
            if(imm < STACK_END || imm > STACK_TOP) {
                printf("error at cpu_step: OPCODE LDS_I puts an invalid address in SP '%d\n'",imm);
                return 0;
            }

            mcu->core.sp = imm;
            flags_set_zn(mcu,imm);

            break;
        }
        case ADD_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint32_t result = (uint32_t)(a + imm);
            uint16_t final_result = (uint16_t)result;
            mcu->core.regs[REG_A] = final_result;

            flags_set_zn(mcu,final_result);
            flags_set_c_add(mcu,result);
            flags_set_v_add(mcu,a,imm,final_result);

            break;
        }
        case SUB_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t result = (uint16_t)(a - imm);
            mcu->core.regs[REG_A] = result;
            
            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,a,imm);
            flags_set_v_sub(mcu,a,imm,result);

            break;
        } 
        case MUL_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu,&imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint32_t result = (uint32_t)a * imm;
            uint16_t final_result = (uint16_t)result;
            mcu->core.regs[REG_A] = final_result;

            flags_set_zn(mcu,final_result);
            flags_set_c_mul(mcu,result);

            break;
        }
        case AND_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_A] &= imm;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case OR_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_A] |= imm;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case XOR_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;
            mcu->core.regs[REG_A] ^= imm;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case NOT_A: {
            mcu->core.regs[REG_A] = ~mcu->core.regs[REG_A];

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case SHL_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t n = imm & 15;
            uint16_t result = (n == 0) ? a : (uint16_t)(a << n);
            mcu->core.regs[REG_A] = result;

            flags_set_zn(mcu,result);
            if(n != 0) {
                if((a >> (16 - n)) & 1) mcu->core.flags |= FLAG_C;
                else mcu->core.flags &= ~FLAG_C;
            }

            mcu->core.flags &= ~FLAG_V;
            break;
        }
        case SHR_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t n = imm & 15;
            uint16_t result = (n == 0) ? a : (uint16_t)(a >> n);
            mcu->core.regs[REG_A] = result;

            flags_set_zn(mcu,result);
            if(n != 0) {
                if((a >> (n - 1)) & 1) mcu->core.flags |= FLAG_C;
                else mcu->core.flags &= ~FLAG_C;
            }

            mcu->core.flags &= ~FLAG_V;
            break;
        }
        case CMA_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t result = (uint16_t)(a - imm);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,a,imm);
            flags_set_v_sub(mcu,a,imm,result);

            break;
        }
        case CMY_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t y = mcu->core.regs[REG_Y];
            uint16_t result = (uint16_t)(y - imm);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,y,imm);
            flags_set_v_sub(mcu,y,imm,result);

            break;
        }
        case CMX_I: {
            uint16_t imm;
            if(!cpu_fetch16(mcu, &imm)) return 0;

            uint16_t x = mcu->core.regs[REG_X];
            uint16_t result = (uint16_t)(x - imm);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,x,imm);
            flags_set_v_sub(mcu,x,imm,result);

            break;
        }

        case LDA_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_A] = value;
            flags_set_zn(mcu,value);

            break;
        }
        case LDX_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_X] = value;
            flags_set_zn(mcu,value);

            break;
        }
        case LDY_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_Y] = value;
            flags_set_zn(mcu,value);

            break;
        }
        case LDS_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu,&addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            if(value < STACK_END || value > STACK_TOP) {
                printf("error at cpu_step: OPCODE LDS_M puts an invalid address in SP '%d\n'",value);
                return 0;
            }

            mcu->core.sp = value;
            flags_set_zn(mcu,value);

            break;
        }
        case LDAX: {
            uint16_t value;
            if(!mcu_read16(mcu,mcu->core.regs[REG_X],&value)) return 0;
            mcu->core.regs[REG_A] = value;
            flags_set_zn(mcu,value);
            break;
        }
        case LDAY: {
            uint16_t value;
            if(!mcu_read16(mcu,mcu->core.regs[REG_Y],&value)) return 0;
            mcu->core.regs[REG_A] = value;
            flags_set_zn(mcu,value);
            break;
        }
        case ADD_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint32_t result = (uint32_t)(a + value);
            uint16_t final_result = (uint16_t)result;
            mcu->core.regs[REG_A] = final_result;

            flags_set_zn(mcu,final_result);
            flags_set_c_add(mcu,result);
            flags_set_v_add(mcu,a,value,final_result);

            break;
        }
        case SUB_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t result = (uint16_t)(a - value);
            mcu->core.regs[REG_A] = result;

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,a,value);
            flags_set_v_sub(mcu,a,value,result);

            break;
        }
        case MUL_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu,&addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint32_t result = (uint32_t)a * value;
            uint16_t final_result = (uint16_t)result;
            mcu->core.regs[REG_A] = final_result;

            flags_set_zn(mcu,final_result);
            flags_set_c_mul(mcu,result);

            break;
        }
        case AND_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_A] &= value;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case OR_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_A] |= value;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case XOR_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            mcu->core.regs[REG_A] ^= value;

            flags_set_zn(mcu,mcu->core.regs[REG_A]);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case NOT_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            if(!mcu_write16(mcu,addr,~value)) return 0;

            flags_set_zn(mcu,~value);
            mcu->core.flags &= ~(FLAG_C | FLAG_V);

            break;
        }
        case SHL_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t n = value & 15;
            uint16_t result = (n == 0) ? a : (uint16_t )(a << n);
            mcu->core.regs[REG_A] = result;

            flags_set_zn(mcu,result);
            if(n != 0) {
                if((a >> (16 - n)) & 1) mcu->core.flags |= FLAG_C;
                else mcu->core.flags &= ~FLAG_C;
            }

            mcu->core.flags &= ~FLAG_V;
            break;
        }
        case SHR_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t n = value & 15;
            uint16_t result = (n == 0) ? a : (uint16_t )(a >> n);
            mcu->core.regs[REG_A] = result;

            flags_set_zn(mcu,result);
            if(n != 0) {
                if((a >> (n - 1)) & 1) mcu->core.flags |= FLAG_C;
                else mcu->core.flags &= ~FLAG_C;
            }

            mcu->core.flags &= ~FLAG_V;
            break;
        }
        case CMA_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t a = mcu->core.regs[REG_A];
            uint16_t result = (uint16_t)(a - value);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,a,value);
            flags_set_v_sub(mcu,a,value,result);

            break;
        }
        case CMY_M: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t y = mcu->core.regs[REG_Y];
            uint16_t result = (uint16_t)(y - value);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,y,value);
            flags_set_v_sub(mcu,y,value,result);

            break;
        }
        case CMX_M:{
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;
            uint16_t value;
            if(!mcu_read16(mcu,addr,&value)) return 0;

            uint16_t x = mcu->core.regs[REG_X];
            uint16_t result = (uint16_t)(x - value);

            flags_set_zn(mcu,result);
            flags_set_c_sub(mcu,x,value);
            flags_set_v_sub(mcu,x,value,result);

            break;
        }

        case STA: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(!mcu_write16(mcu,addr,mcu->core.regs[REG_A])) return 0;
            break;
        }
        case STX: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(!mcu_write16(mcu,addr,mcu->core.regs[REG_X])) return 0;
            break;
        }
        case STY: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(!mcu_write16(mcu,addr,mcu->core.regs[REG_Y])) return 0;
            break;
        }
        case STAX: {
            if(!mcu_write16(mcu,(uint16_t)mcu->core.regs[REG_X],mcu->core.regs[REG_A])) return 0;
            break;
        } 
        case STAY: {
            if(!mcu_write16(mcu,(uint16_t)mcu->core.regs[REG_Y],mcu->core.regs[REG_A])) return 0;
            break;
        }

        case INX: mcu->core.regs[REG_X]++; flags_set_zn(mcu,mcu->core.regs[REG_X]); break;
        case DEX: mcu->core.regs[REG_X]--; flags_set_zn(mcu,mcu->core.regs[REG_X]); break;
        case INY: mcu->core.regs[REG_Y]++; flags_set_zn(mcu,mcu->core.regs[REG_Y]); break;
        case DEY: mcu->core.regs[REG_Y]--; flags_set_zn(mcu,mcu->core.regs[REG_Y]); break;

        case AX: mcu->core.regs[REG_X] = mcu->core.regs[REG_A]; break;
        case AY: mcu->core.regs[REG_Y] = mcu->core.regs[REG_A]; break;
        case XA: mcu->core.regs[REG_A] = mcu->core.regs[REG_X]; break;
        case YA: mcu->core.regs[REG_A] = mcu->core.regs[REG_Y]; break;

        case JMP: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JMP opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            mcu->core.pc = addr;
            break;
        }
        case JZ: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JZ opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(mcu->core.flags & FLAG_Z)
                mcu->core.pc = addr;

            break;
        }
        case JNZ: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JNZ opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(!(mcu->core.flags & FLAG_Z))
                mcu->core.pc = addr;
            break;
        }
        case JC: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JC opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(mcu->core.flags & FLAG_C)
                mcu->core.pc = addr;
            break;
        }
        case JNC: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JNC opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(!(mcu->core.flags & FLAG_C))
                mcu->core.pc = addr;
            break;
        }
        case JV: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JV opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(mcu->core.flags & FLAG_V)
                mcu->core.pc = addr;
            break;
        }
        case JNV: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JNV opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(!(mcu->core.flags & FLAG_V))
                mcu->core.pc = addr;
            break;
        }
        case JN: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JN opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(mcu->core.flags & FLAG_N)
                mcu->core.pc = addr;
            break;
        }
        case JNN: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: JNN opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(!(mcu->core.flags & FLAG_N))
                mcu->core.pc = addr;
            break;
        }

        case PUA: {
            if(!cpu_push16(mcu, mcu->core.regs[REG_A])) return 0;
            break;
        }
        case POA: {
            if(!cpu_pop16(mcu, &mcu->core.regs[REG_A])) return 0;
            flags_set_zn(mcu, mcu->core.regs[REG_A]);
            break;
        }
        case CALL: {
            uint16_t addr;
            if(!cpu_fetch16(mcu, &addr)) return 0;

            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: CALL opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            if(!cpu_push16(mcu, mcu->core.pc)) return 0;

            mcu->core.pc = addr;
            break;
        }
        case RET: {
            uint16_t addr;
            if(!cpu_pop16(mcu, &addr)) return 0;
            if(addr >= ROM_SIZE) {
                printf("error at cpu_step: RET opcode set PC to an invalid address, out of memory bounds\n");
                return 0;
            }

            mcu->core.pc = addr;
            break;
        }
        default:
            printf("error at cpu_step: INVALID opcode '%d'\n",op);
            return 0;
    }

    return 1;
}

