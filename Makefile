SRC = src/*
CC = gcc
TAR = mcu

$(TAR): $(SRC)
	@echo "Compiling microcontroler emulator ..."
	$(CC) $^ -o $@

run:
	@echo "Executing microcontroler code ..."
	./$(TAR)

clean:
	@echo "Removing microcontroler ..."
	rm $(TAR)
 
.PHONY: clean run
