# Custom MCU & ISA Assembler

A custom 16-bit MCU architecture and its assembler, written in C.

This project consists of two main components:

- **MCU Emulator (`mcu`)** — Emulates the execution of machine code instructions.
- **ISA Assembler (`asm`)** — Translates assembly source files into binary machine code.

The goal is to develop a complete custom computing environment, starting from the instruction set architecture (ISA) and extending to its assembler and CPU emulator.

---

# Project Structure

```text
.
├── assembler/
│    └── ...
├── mcu/
│    └── ...
│
├── LICENSE
├── example.asm
├── Makefile
└── README.md
```

# 1. MCU Emulator

The MCU emulator is responsible for executing binary programs compiled for the custom ISA.

It reads machine code from a binary file, decodes instructions, and executes them according to the architecture's instruction set.

### Usage

```bash
./mcu-emulator file.bin MAX_CYCLES
```

Arguments:

| Argument     | Description |
|--------------|--------------
| `file.bin`   | Binary program to execute. 
| `MAX_CYCLES` | Maximum number of CPU execution cycles. 

Example:

```bash
./mcu-emulator example.bin 1000
```

The emulator loads the binary and executes instructions until the program halts or the maximum cycle limit is reached.

# 2. ISA Assembler

The assembler translates human-readable assembly code into binary machine code compatible with the custom MCU.

It consists of several components:

| Component    | Description |
|--------------|--------------
| Tokenizer    | Converts source code into tokens. 
| Parser       | Processes and validates instructions. 
| Symbol Table | Stores labels and their addresses. 
| Encoder      | Generates binary machine code. 

### Usage

```bash
./asm file.asm
```

Example:

```bash
./asm example.asm
```

The assembler generates:

```text
out.bin
```

The resulting binary contains encoded instructions ready to be executed by the MCU emulator.

### Instruction Format

The ISA uses:

| Field   | Size |
|---------|-------
| Opcode  | 8 bits 
| Operand | 16 bits (optional) 

Instructions without operands occupy 1 byte, while instructions with operands occupy 3 bytes.

# 3. Build

Build the projects using the root Makefile:

```bash
make
```

This builds both the assembler and the MCU emulator.

# 4. Run a Program

You can manually assemble and execute a program:

```bash
./asm example.asm
./mcu out.bin 1000
```

Alternatively, use:

```bash
make
make run
```

The automated workflow:

1. Builds the assembler and MCU emulator.
2. Creates the `build/` directory.
3. Assembles `example.asm`.
4. Moves the generated `out.bin` into `build/`.
5. Executes the binary using the MCU emulator with a maximum of 1000 cycles.

The final binary is stored at:

```text
build/out.bin
```
