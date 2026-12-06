SRC = src/*
CC = gcc
TAR = asm

$(TAR): $(SRC)
	@echo "Compiling the assembler ..."
	$(CC) $^ -o $@

clean:
	@echo "Removing assembler ..."
	rm $(TAR)


.PHONY: clean

