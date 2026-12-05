CC      = arm-none-eabi-gcc
SIZE    = arm-none-eabi-size
CFLAGS  = -mcpu=cortex-m4 -mthumb -Wall
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=blink.map
OPENOCD = openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

.PHONY: flash clean

blink.elf: main.c startup.c linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c startup.c -o blink.elf
	$(SIZE) blink.elf

flash: blink.elf
	$(OPENOCD) -c "program blink.elf verify reset exit"

clean:
	rm -f blink.elf blink.bin blink.map
