SRC = src/*
CC = gcc
TAR = mcu-emulator

$(TAR): $(SRC)
	@echo "Compiling microcontroler emulator ..."
	$(CC) $^ -o $@ -g

clean:
	@echo "Removing microcontroler ..."
	rm $(TAR)
 
.PHONY: clean
