CC   = arm-none-eabi-gcc
SIZE = arm-none-eabi-size

BUILD = build

LDSCRIPT = ../drivers/Device/linker/STM32F103.ld

CFLAGS   = -mcpu=cortex-m3 -mthumb -Wall -O0 -g3 -DSTM32F103xB
INCLUDES = -Iframework -I../drivers/Inc -I../drivers/Device/cmsis/Inc
LDFLAGS  = -nostdlib -T $(LDSCRIPT)

# no app/Src/main.c here: main_test.c has its own main
SRCS = main_test.c framework/ttest.c \
       ../drivers/Src/driver_gpio.c ../drivers/Src/driver_systick.c \
       ../drivers/Device/startup/startup.c

$(BUILD)/tests.elf: $(SRCS)
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

clean:
	rm -rf $(BUILD)
