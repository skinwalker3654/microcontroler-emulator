# ISA Assembler

A custom assembler written in C for a custom 8-bit instruction set architecture (ISA).

The assembler translates human-readable assembly instructions into binary machine code, using a tokenizer, parser, symbol table, and binary encoder.

## Features

- Custom instruction set with hexadecimal opcodes.
- Tokenizer for recognizing instructions, values, addresses, and labels.
- Parser for processing assembly instructions.
- Symbol table for storing labels and their addresses.
- 8-bit opcodes.
- 16-bit operands.
- Binary machine code output (`out.bin`).
- Immediate and memory-addressing instructions.
- Conditional and unconditional jump instructions.
- Stack and register operations.

## Architecture

The assembler is divided into four main components:

| Component    | Responsibility |
|--------------|----------------
| Tokenizer    | Converts source code into tokens. 
| Parser       | Validates and processes instructions. 
| Symbol Table | Stores labels and their addresses. 
| Encoder      | Converts parsed instructions into binary machine code. 

### Instruction Format

Instructions consist of an 8-bit opcode and, optionally, a 16-bit operand.

| Field   | Size |
|---------|-------
| Opcode  | 8 bits 
| Operand | 16 bits (optional) 

The binary encoder writes instructions sequentially to `out.bin`.

## Data Types

The assembler uses the following internal representations:

```c
typedef struct {
    uint8_t opcode;
    uint16_t operand;
    int has_operand;
} Instruction;
```

Each parsed instruction is stored in an `Instruction_list` before being passed to the encoder.

Labels are stored using a symbol table:

```c
typedef struct {
    char name[64];
    uint16_t address;
} Symbol;
```

The symbol table supports up to 100 symbols.

## Output

The assembler generates:

```text
out.bin
```

The output contains the encoded instructions in binary format.

- Opcode: 1 byte.
- Operand: 2 bytes when present.

## Project Structure

A suggested project organization:

```text
assembler/
├── header/
│   ├── encoder.h
│   ├── parser.h
│   ├── symbol.h
│   └── tokenizer.h
│
├── src/
│   ├── main.c
│   ├── encoder.c
│   ├── parser.c
│   ├── symbol.c
│   └── tokenizer.c
│ 
├── Makefile
└── README.md
```

---

## Compile and Run

```bash
make
./asm <file.asm>
```

## Remove project

```bash
make clean
```
