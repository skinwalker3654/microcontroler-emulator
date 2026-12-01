SRC = src/*
CC = gcc
TAR = mcu

$(TAR): $(SRC)
	@echo "Compiling microcontroler emulator ..."
	$(CC) $^ -o $@

clean:
	@echo "Removing microcontroler ..."
	rm $(TAR)

.PHONY: clean
