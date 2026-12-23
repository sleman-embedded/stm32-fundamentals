CC      = arm-none-eabi-gcc
SIZE    = arm-none-eabi-size
OPENOCD = openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

PROFILE ?= debug
BUILD    = build/$(PROFILE)

ifeq ($(PROFILE),release)
    OPT = -O1 -g
else
    OPT = -O0 -g3
endif

LDSCRIPT = drivers/Device/linker/STM32F401.ld

CFLAGS   = -mcpu=cortex-m4 -mthumb -Wall $(OPT) -DSTM32F401xE
INCLUDES = -Iapp/Inc -I drivers/Device/cmsis/Inc -I drivers/Inc
LDFLAGS  = -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/blink.map

OBJS = $(BUILD)/main.o $(BUILD)/startup.o $(BUILD)/driver_gpio.o $(BUILD)/driver_systick.o

.PHONY: flash clean

$(BUILD)/blink.elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BUILD)/%.o: app/Src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: drivers/Device/startup/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: drivers/Src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

flash: $(BUILD)/blink.elf
	$(OPENOCD) -c "program $< verify reset exit"

clean:
	rm -rf build
