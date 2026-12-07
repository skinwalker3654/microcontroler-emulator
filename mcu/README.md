# Minimal 16-bit MCU Emulator

A minimal 16-bit Microcontroller Unit (MCU) emulator written in C.

The project aims to emulate a small, custom-designed microcontroller with its own CPU architecture, instruction set (ISA), memory system, and GPIO peripheral.

The design prioritizes simplicity, predictable behavior, and low-level hardware concepts.

---

## Features

- Custom 16-bit CPU architecture.
- Custom instruction set (ISA).
- 3 general-purpose registers.
- 4 CPU flags.
- 6 KB ROM.
- 1 KB RAM.
- 16 GPIO pins.
- 16-bit Program Counter.
- Stack support.
- Conditional and unconditional jumps.
- Subroutine calls and returns.
- Immediate and memory-based instructions.

---

# 1. Architecture

The MCU consists of four primary components:

```text
              ┌──────────────────────┐
              │         MCU          │
              │                      │
              │  ┌────────────────┐  │
              │  │      CPU       │  │
              │  │                │  │
              │  │  A  X  Y       │  │
              │  │  PC            │  │
              │  │  SP            │  │
              │  │  FLAGS         │  │
              │  └───────┬────────┘  │
              │          │           │
              │  ┌───────▼────────┐  │
              │  │  MEMORY BUS    │  │
              │  └───┬────────┬───┘  │
              │      │        │      │
              │  ┌───▼───┐ ┌──▼────┐ │
              │  │  ROM  │ │  RAM  │ │
              │  │  6 KB │ │ 1 KB  │ │
              │  └───────┘ └───────┘ │
              │                      │
              │  ┌────────────────┐  │
              │  │   GPIO (16)    │  │
              │  └────────────────┘  │
              └──────────────────────┘
```

## 2. CPU

The CPU is an 16-bit processor with three general-purpose registers.

### CPU Structure

```c
typedef struct {
    uint16_t regs[MAX_REGISTERS]; // A, X, Y

    uint16_t pc;
    uint16_t sp;

    uint8_t flags; // Z, C, N, V

    bool halted;
} CPU;
```

### Registers

| Register | Size   | Description 
|----------|--------|-------------
| A        | 16-bit | Accumulator
| X        | 16-bit | General-purpose register 
| Y        | 16-bit | General-purpose register 
| PC       | 16-bit | Program Counter 
| SP       | 16-bit | Stack Pointer 
| FLAGS    | 8-bit  | CPU status flags 

### CPU Flags

| Flag | Description 
|------|--------------
| Z    | Zero flag 
| C    | Carry flag 
| N    | Negative flag 
| V    | Overflow flag 

The flags are stored inside a single 8-bit variable.

Suggested bit layout:

```text
Bit 0: Z
Bit 1: C
Bit 2: N
Bit 3: V
Bit 4-7: Reserved
```

---

# 3. Memory

The MCU uses a 16-bit address space.

### Memory Specifications

| Memory | Size | Description |
|--------|------|-------------|
| ROM    | 6 KB | Program storage 
| RAM    | 1 KB | Read/write storage 
| Total  | 7 KB | Physical memory 

### Memory Map

| Address       | Size | Description 
|---------------|------|-------------
| 0xF000-0xF007 | 8B   | GPIO 
| 0x0000-0x3FF  | 1KB  | RAM
| 0x0000-0x17FF | 1KB  | ROM

ROM is read-only during normal CPU execution.

RAM supports both reading and writing.

---

# 4. Instruction Set Architecture (ISA)

The MCU uses a custom 16-bit instruction set.

Each instruction is represented by a unique 8-bit opcode.

Instructions can use:
- Immediate values.
- Memory addresses.
- CPU registers.
- Control-flow operands.

## 4.1 General Instructions

| Opcode | Hex  | Description |
|--------|------|-------------|
| NOP    | 0x00 | Do nothing  |
| HLT    | 0x01 | Halt CPU    |

## 4.2 Immediate Instructions

| Opcode | Hex  | Operation 
|--------|------|-----------
| LDA_I  | 0x10 | A = IMM 
| LDX_I  | 0x11 | X = IMM 
| LDY_I  | 0x12 | Y = IMM 
| LDS_I  | 0x13 | PC = IMM 
| ADD_I  | 0x14 | A += IMM 
| SUB_I  | 0x15 | A -= IMM 
| MUL_I  | 0x16 | A *= IMM 
| AND_I  | 0x17 | A &= IMM 
| OR_I   | 0x18 | A |= IMM 
| XOR_I  | 0x19 | A ^= IMM 
| NOT_A  | 0x20 | A = ~A 
| SHL_I  | 0x21 | A <<= IMM 
| SHR_I  | 0x22 | A >>= IMM 
| CMA_I  | 0x23 | Compare A with IMM
| CMY_I  | 0x24 | Compare Y with IMM 
| CMX_I  | 0x25 | Compare X with IMM 

## 4.3 Memory Instructions

| Opcode | Hex  | Operation 
|--------|------|-----------
| LDA_M  | 0x26 | A = mem[ADDR] 
| LDX_M  | 0x27 | X = mem[ADDR] 
| LDY_M  | 0x28 | Y = mem[ADDR] 
| LDS_M  | 0x29 | PC = mem[ADDR] 
| LDAX   | 0x30 | A += mem[ADDR] 
| LDAY   | 0x31 | A += mem[ADDR] 
| ADD_M  | 0x32 | A += mem[ADDR] 
| SUB_M  | 0x33 | A -= mem[ADDR] 
| MUL_M  | 0x34 | A *= mem[ADDR] 
| AND_M  | 0x35 | A &= mem[ADDR] 
| OR_M   | 0x36 | A |= mem[ADDR] 
| XOR_M  | 0x37 | A ^= mem[ADDR]|
| NOT_M  | 0x38 | mem[ADDR] = ~mem[ADDR] 
| SHL_M  | 0x39 | A <<= mem[ADDR] 
| SHR_M  | 0x40 | A >>= mem[ADDR] 
| CMA_M  | 0x41 | Compare A with mem[ADDR] 
| CMY_M  | 0x42 | Compare Y with mem[ADDR] 
| CMX_M  | 0x43 | Compare X with mem[ADDR] 

## 4.4 Store Instructions

| Opcode | Hex | Operation 
|--------|-----|-----------
| STA    | 0x44 | mem[ADDR] = A 
| STX    | 0x45 | mem[ADDR] = X 
| STY    | 0x46 | mem[ADDR] = Y 
| STAX   | 0x47 | mem[X] = A 
| STAY   | 0x48 | mem[Y] = A

## 4.5 Register Instructions

| Opcode | Hex  | Operation |
|--------|------|-----------|
| INX    | 0x49 | X++       | 
| INY    | 0x50 | Y++       |
| DEX    | 0x51 | X--       |
| DEY    | 0x52 | Y--       |
| AX     | 0x53 | X = A     |
| AY     | 0x54 | Y = A     |
| XA     | 0x55 | A = X     |
| YA     | 0x56 | A = Y     |

## 4.6 Control Flow Instructions

| Opcode | Hex  | Operation  |
|--------|------|------------|
| JMP    | 0x57 | PC = ADDR  |
| JZ     | 0x58 | Jump if Z  |
| JNZ    | 0x59 | Jump if !Z |
| JC     | 0x60 | Jump if C  |
| JNC    | 0x61 | Jump if !C |
| JV     | 0x62 | Jump if V  |
| JNV    | 0x63 | Jump if !V |
| JN     | 0x64 | Jump if N  |
| JNN    | 0x65 | Jump if !N |

## 4.7 Stack Instructions

| Opcode | Hex  | Operation 
|--------|------|-----------
| PUA    | 0x66 | PUSH(A) 
| POA    | 0x67 | POP(A) 
| CALL   | 0x68 | PUSH(PC), PC = ADDR 
| RET    | 0x69 | POP(PC) 

---

# 5. GPIO

The MCU includes 8 General Purpose Input/Output pins.

Each pin can operate as:
- INPUT
- OUTPUT

### GPIO Specifications

| Property       | Value 
|----------------|-------
| Number of pins | 16 
| Pin width      | 1 bit 
| Configuration  | Input / Output 
| Port width     | 16 bits 

### GPIO Layout

```text
       GPIO PORT
    ┌───────────────┐
    │ PIN 0         │
    │ PIN 1         │
    │ PIN 2         │
    │ PIN 3         │
    │ PIN 4         │
    │ PIN 5         │
    │ PIN 6         │
    │ PIN 7         │
    │ PIN 8         │
    │ PIN 9         │
    │ PIN 10        │
    │ PIN 11        │
    │ PIN 12        │
    │ PIN 13        │
    │ PIN 14        │
    │ PIN 15        │
    └───────────────┘
```

The 16 GPIO pins can be represented using an 16-bit register.

```c
typedef struct {
    uint16_t direction;
    uint16_t output;
    uint16_t input;
    uint16_t pins;
} GPIO;
```

Suggested register behavior:

- `direction`: Configures each pin as input or output.
- `output`: Controls the output state of each pin.
- `input`: Represents the current input state of each pin.

A set bit in `direction` represents OUTPUT; a cleared bit represents INPUT.

---

# 6. CPU Execution Cycle

The CPU executes instructions using a basic Fetch-Decode-Execute cycle.

```text
       ┌──────────────┐
       │    FETCH     │
       │              │
       │ Read opcode  │
       │ from ROM/RAM │
       └──────┬───────┘
              │
              ▼
       ┌──────────────┐
       │    DECODE    │
       │              │
       │ Identify     │
       │ instruction  │
       └──────┬───────┘
              │
              ▼
       ┌──────────────┐
       │   EXECUTE    │
       │              │
       │ Perform      │
       │ operation    │
       └──────┬───────┘
              │
              ▼
       ┌──────────────┐
       │ NEXT CYCLE   │
       └──────────────┘
```

The CPU continues executing instructions until it encounters `HLT` or an execution error.

---

# 7. Emulator Implementation

The emulator is written in standard C.

Suggested project structure:

```text
mcu/
│
├── include/
│   ├── cpu.h
│   ├── memory.h
│   ├── gpio.h
│   ├── isa.h
│   └── mcu.h
│
├── src/
│   ├── cpu.c
│   ├── memory.c
│   ├── gpio.c
│   ├── mcu.c
│   └── main.c
│
├── Makefile
└── README.md
```

### Main Components

| Component | Responsibility 
|-----------|----------------
| CPU       | Instruction execution and registers 
| Memory    | ROM and RAM management 
| GPIO      | GPIO pin simulation 
| MCU       | Combines all hardware components 
| Main      | Emulator entry point 
# microcontroler-emulator

---

### Run the program
```bash
make
make run
```
---

### Remove executable
```bash
make clean
```
