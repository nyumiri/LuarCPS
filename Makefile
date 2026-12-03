# Project Setup
export CC := clang
export AS := nasm
export LD := ld.lld
QEMU := qemu-system-i386

export C_FLAGS := \
	--target=i386-none-elf \
	-g \
	-ffreestanding \
	-fno-builtin \
	-fno-stack-protector \
	-nostdlib \
	-nostdlibinc \
	-MMD \
	-MP \
	-Wall \
	-Wextra \
	-Wstrict-prototypes

export ASM_FLAGS := \
	-f elf32 \
	-g \
	-F dwarf

export LD_FLAGS := \
	-m elf_i386 \
	-g \
	-nostdlib

# Directories
ROOT_DIR := $(patsubst %/, %, $(dir $(abspath $(MAKEFILE_LIST))))/build
export OBJ_DIR := $(ROOT_DIR)/obj

ROUT_DIR := out
export OUT_DIR := $(ROOT_DIR)/$(ROUT_DIR)

# Targets
.PHONY: all run debug clean clear kernel

all: kernel

run: all
	qemu-system-i386 -kernel $(OUT_DIR)/kernel.elf -serial stdio -m 1G

debug: all
	-@killall -q $(QEMU) || true
	$(QEMU) -kernel $(OUT_DIR)/kernel.elf -serial file:build/$(ROUT_DIR)/kern.log -s -S & \
	QEMU_PID=$$! ; \
	lldb $(OUT_DIR)/kernel.elf \
		-o "gdb-remote 1234" \
		-o "breakpoint set -n _start" \
		-o "continue" ; \
	kill $$QEMU_PID 2>/dev/null || true

clean:
	@rm -rf $(OBJ_DIR)

clear: clean
	@rm -rf $(OUT_DIR)

kernel:
	@$(MAKE) -C ./kernel
