C_SRC_DIR ?= ../src
ASM_SRC_DIR ?= .
INC_DIR ?= ../lib
OBJ_DIR ?= .
SOURCES ?= $(shell find $(C_SRC_DIR) -name '*.c') $(shell find $(ASM_SRC_DIR) -maxdepth 1 -name '*.S')
OBJECTS ?= $(addsuffix .o, $(basename $(notdir $(SOURCES))))
LINKER ?= $(ASM_SRC_DIR)/dtekv-script.lds

TOOLCHAIN ?= riscv32-unknown-elf-
OPT ?= -O3
CFLAGS ?= -Wall -nostdlib $(OPT) -mabi=ilp32 -march=rv32imzicsr -fno-builtin -I$(INC_DIR)

build: clean main.bin

main.elf: 
	$(TOOLCHAIN)gcc -c $(CFLAGS) $(SOURCES)
	$(TOOLCHAIN)ld -o $@ -T $(LINKER) $(filter-out boot.o, $(OBJECTS))

main.bin: main.elf
	$(TOOLCHAIN)objcopy --output-target binary $< $@
	$(TOOLCHAIN)objdump -D $< > $<.txt

clean:
	rm -f *.o *.elf *.bin *.txt

TOOL_DIR ?= ./tools
run: main.bin
	make -C $(TOOL_DIR) "FILE_TO_RUN=$(CURDIR)/$<"
