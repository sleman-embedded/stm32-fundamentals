CC      = arm-none-eabi-gcc
SIZE    = arm-none-eabi-size
CFLAGS  = -mcpu=cortex-m3 -mthumb -Wall
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=blink.map
OPENOCD = openocd -f interface/stlink.cfg -f target/stm32f1x.cfg
OPENOCD_JLINK = openocd -f interface/jlink.cfg -c "transport select swd" -f target/stm32f1x.cfg

.PHONY: flash flash-jlink clean

blink.elf: main.c startup.c linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c startup.c -o blink.elf
	$(SIZE) blink.elf

flash: blink.elf
	$(OPENOCD) -c "program blink.elf verify reset exit"

flash-jlink: blink.elf
	$(OPENOCD_JLINK) -c "program blink.elf verify reset exit"

clean:
	rm -f blink.elf blink.bin blink.map
