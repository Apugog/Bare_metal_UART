CC = arm-none-eabi-gcc
MACH = cortex-m4

INC_DIR = inc
DRV_INC_DIR = drivers/inc
SRC_DIR = src
DRV_SRC_DIR = drivers/src
LINKER_DIR = linker
BUILD_DIR = build

CFLAGS = -c -mcpu=$(MACH) -g -mthumb -mfloat-abi=soft -std=gnu11 -Wall -O0 -I$(INC_DIR) -I$(DRV_INC_DIR)
LDFLAGS = -mcpu=$(MACH) -mthumb -mfloat-abi=soft --specs=nano.specs -T $(LINKER_DIR)/stm32_ls.ld -Wl,-Map=$(BUILD_DIR)/final.map

OBJS = $(BUILD_DIR)/main.o \
       $(BUILD_DIR)/led.o \
	   $(BUILD_DIR)/uart.o \
	   $(BUILD_DIR)/ring_buffer.o \
	   $(BUILD_DIR)/ping_pong_buffer.o \
	   $(BUILD_DIR)/cmd_parser.o \
       $(BUILD_DIR)/stm32_startup.o \
       $(BUILD_DIR)/syscalls.o

TARGET = $(BUILD_DIR)/final.elf

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

$(BUILD_DIR)/%.o: $(DRV_SRC_DIR)/%.c
	$(CC) $(CFLAGS) -o $@ $<

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

clean:
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
