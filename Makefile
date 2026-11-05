# Project Setup
export CC := clang
export AS := nasm
export LD := ld.lld

export C_FLAGS := \
	--target=i386-none-elf \
	-ffreestanding \
	-nostdlib \
	-nostdlibinc

export ASM_FLAGS := \
	-f elf32

export LD_FLAGS := \
	-m elf_i386 \
	-nostdlib

# Directories
ROOT_DIR := $(patsubst %/, %, $(dir $(abspath $(MAKEFILE_LIST))))/build

export OBJ_DIR := $(ROOT_DIR)/obj
export OUT_DIR := $(ROOT_DIR)/out

# Targets
.PHONY: clean kernel all clear run

all: kernel

run: all
	qemu-system-i386 -kernel $(OUT_DIR)/kernel.elf

clean:
	@rm -rf $(OBJ_DIR)

clear: clean
	@rm -rf $(OUT_DIR)

kernel:
	@$(MAKE) -C ./kernel