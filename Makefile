# ARM Cross-Compiler Flags
CC := arm-none-eabi-gcc
AFLAGS := -mcpu=cortex-m4 -mthumb -nostdlib -mfpu=fpv4-sp-d16 -mfloat-abi=hard -g
CPPFLAGS := -DSTM32F401xE -Ivendor/CMSIS/Core/Include \
						-Ivendor/CMSIS/Device/ST/STM32F4/Include -Idrivers/inc/

LINKER := stm32f401re_linker.ld
LFLAGS := -T $(LINKER)
TARGET := astro-mcu-stm32f401.elf
COMMON_SRCS := startup_stm32f401re.c main.c \
							vendor/CMSIS/Device/ST/STM32F4/Source/Templates/system_stm32f4xx.c \
							drivers/src/uart.c drivers/src/i2c.c drivers/src/gpio.c \
							drivers/src/systick.c  drivers/src/delay.c drivers/src/aht20.c
COMMON_OBJS := $(COMMON_SRCS:%.c=%.o)

all: $(TARGET)

# Compile and Build Elf File
$(TARGET): $(COMMON_OBJS)
	$(CC) $(AFLAGS) $(CPPFLAGS) $(LFLAGS) $^ -o $@

# Pattern Rule To Compile All Source Files
%.o: %.c
	$(CC) $(AFLAGS) $(CPPFLAGS) -c $< -o $@

# Flash Command with OpenOCD
PROGRAMMER := openocd
FFLAGS := -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program $(TARGET) verify reset exit"
	
flash:
	$(PROGRAMMER) $(FFLAGS)

.PHONY: clean
clean:
	rm -f $(TARGET) $(COMMON_OBJS)
