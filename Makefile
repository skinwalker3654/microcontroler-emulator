.PHONY: all mcu assembler run clean

all: mcu assembler

mcu:
	$(MAKE) -C mcu
	cp mcu/mcu-emulator .

assembler:
	$(MAKE) -C assembler
	cp assembler/asm .

run: all
	mkdir -p build
	./asm example.asm
	mv out.bin build
	./mcu-emulator build/out.bin 1000

clean:
	$(MAKE) -C mcu clean
	$(MAKE) -C assembler clean
	rm -f asm mcu-emulator
	rm -rf build
