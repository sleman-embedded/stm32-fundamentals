CC      = arm-none-eabi-gcc
SIZE    = arm-none-eabi-size
OPENOCD = openocd -f interface/stlink.cfg -f target/stm32f4x.cfg

PROBE  ?= stlink

# Windows has python, Linux python3
ifeq ($(OS),Windows_NT)
    PYTHON = python
else
    PYTHON = python3
endif

PROFILE ?= debug
BUILD    = build/$(PROFILE)

# the drivers are built like the app; the tests always -O0
ifeq ($(PROFILE),release)
    DRIVER_OPT = -O1 -g
else
    DRIVER_OPT = -O0 -g3
endif
TEST_OPT = -O0 -g3

LDSCRIPT = ../drivers/Device/linker/STM32F401.ld

CFLAGS   = -mcpu=cortex-m4 -mthumb -Wall -DSTM32F401xE
INCLUDES = -Iframework -I../drivers/Inc -I../drivers/Device/cmsis/Inc
LDFLAGS  = -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/tests.map

# no app/Src/main.c: main_test.c has its own main
TESTS   = $(BUILD)/main_test.o $(BUILD)/ttest.o $(BUILD)/test_sanity.o $(BUILD)/test_gpio.o \
          $(BUILD)/test_systick.o
DRIVERS = $(BUILD)/driver_gpio.o $(BUILD)/driver_systick.o $(BUILD)/startup.o

.PHONY: test flash clean

$(BUILD)/tests.elf: $(TESTS) $(DRIVERS) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(TESTS) $(DRIVERS) -o $@
	$(SIZE) $@

$(BUILD)/%.o: %.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(TEST_OPT) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: framework/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(TEST_OPT) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: suites/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(TEST_OPT) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: ../drivers/Src/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(DRIVER_OPT) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: ../drivers/Device/startup/%.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(DRIVER_OPT) $(INCLUDES) -c $< -o $@

test: $(BUILD)/tests.elf
	$(PYTHON) run_tests.py --probe $(PROBE) $<

flash: $(BUILD)/tests.elf
	$(OPENOCD) -c "program $< verify reset exit"

clean:
	rm -rf build
