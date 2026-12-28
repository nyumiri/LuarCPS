# Project Setup
CC := clang
AS := nasm
LD := ld.lld
QEMU := qemu-system-i386

ARCH ?= i386

C_FLAGS := \
	--target=i386-none-elf \
	-g \
	-ffreestanding \
	-fno-builtin \
	-fno-stack-protector \
	-mgeneral-regs-only \
	-nostdlib \
	-nostdlibinc \
	-MMD \
	-MP \
	-Wall \
	-Wextra \
	-Wstrict-prototypes

ASM_FLAGS := \
	-f elf32 \
	-g \
	-F dwarf

LD_FLAGS := \
	-m elf_i386 \
	-g \
	-nostdlib

# Directories
ROOT_DIR := build

OBJ_DIR := $(ROOT_DIR)/obj
OUT_DIR := $(ROOT_DIR)/out

# Sources
KERN_C_INC := inc
KERN_C_SRCS := \
	$(wildcard arch/$(ARCH)/*.c) \
	$(wildcard arch/$(ARCH)/memm/*.c) \
	$(wildcard boot/*.c) \
	$(wildcard core/*.c)

KERN_ASM_SRCS := \
	$(wildcard arch/$(ARCH)/*.s)

KERN_OBJS := \
	$(patsubst %.c, $(OBJ_DIR)/kernel/%.o, $(KERN_C_SRCS)) \
	$(patsubst %.s, $(OBJ_DIR)/kernel/%.o, $(KERN_ASM_SRCS))

KERN_DEPS := $(KERN_OBJS:.o=.d)

# Linker Scripts
KERN_LINKER_INC := arch/$(ARCH)
KERN_LINKER_SCRIPT := cps.ld

-include $(KERN_DEPS)

# Targets
.PHONY: all run debug clean clear

all: build

build: $(OUT_DIR)/kernel.elf

run: all
	$(QEMU) -kernel $(OUT_DIR)/kernel.elf -serial stdio -m 4G

debug: all
	-@killall -q $(QEMU) || true
	$(QEMU) -kernel $(OUT_DIR)/kernel.elf -serial file:build/$(ROUT_DIR)/kern.log -m 4G -s -S & \
	QEMU_PID=$$! ; \
	lldb $(OUT_DIR)/kernel.elf \
		-o "gdb-remote 1234" ; \
	kill $$QEMU_PID 2>/dev/null || true

clean:
	@rm -rf $(OBJ_DIR)

clear: clean
	@rm -rf $(OUT_DIR)

$(OUT_DIR)/kernel.elf: $(KERN_OBJS)
	@mkdir -p $(OUT_DIR)
	$(LD) $(LD_FLAGS) -L$(KERN_LINKER_INC) -T $(KERN_LINKER_SCRIPT) $^ -o $@

$(OBJ_DIR)/kernel/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(C_FLAGS) -I$(KERN_C_INC) -c $< -o $@

$(OBJ_DIR)/kernel/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASM_FLAGS) $< -o $@
