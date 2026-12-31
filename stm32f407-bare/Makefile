PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
BUILD   := build
ELF     := $(BUILD)/firmware.elf
SRCS    := $(wildcard src/*.c)
OBJS    := $(SRCS:src/%.c=$(BUILD)/%.o)

CPU     := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  := $(CPU) -std=c11 -Og -g3 -ffreestanding -fno-tree-loop-distribute-patterns \
           -ffunction-sections -fdata-sections -MMD -MP \
           -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wundef
CFLAGS  += -Iinc
LDFLAGS := $(CPU) -nostdlib -T linker/stm32f407vg.ld -Wl,--gc-sections -Wl,-Map=$(BUILD)/firmware.map
OPENOCD := openocd -f board/stm32f4discovery.cfg

all: $(ELF)

$(ELF): $(OBJS) linker/stm32f407vg.ld
	$(CC) $(LDFLAGS) $(OBJS) -lgcc -o $@
	$(PREFIX)objcopy -O binary $@ $(BUILD)/firmware.bin
	$(PREFIX)size $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

flash: $(ELF)
	$(OPENOCD) -c "program $(ELF) verify reset exit"

debug: $(ELF)
	gdb-multiarch $(ELF) -ex 'target extended-remote | $(OPENOCD) -c "gdb_port pipe; log_output openocd.log"' -ex "monitor reset halt" -ex "break main" -ex "continue"

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
.PHONY: all flash debug clean
