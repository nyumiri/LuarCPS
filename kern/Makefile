# Project Setup
CC := clang
AS := nasm
LD := ld.lld

ARCH ?= i386

C_FLAGS := \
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
KERN_C_SRCS :=
KERN_ASM_SRCS := \
	$(wildcard arch/$(ARCH)/*.s)

KERN_OBJS := \
	$(patsubst %.c, $(OBJ_DIR)/kernel/%.o, $(KERN_C_SRCS)) \
	$(patsubst %.s, $(OBJ_DIR)/kernel/%.o, $(KERN_ASM_SRCS))

# Linker Scripts
KERN_LINKER_INC := arch/$(ARCH)
KERN_LINKER_SCRIPT := cps.ld

-include $(DEPS)

# Targets
kern_build: $(KERN_OBJS)
	@mkdir -p $(OUT_DIR)
	$(LD) $(LD_FLAGS) -L$(KERN_LINKER_INC) -T $(KERN_LINKER_SCRIPT) $^ -o $(OUT_DIR)/kernel.elf

# $(OBJ_DIR)/kernel/%.o: %.c
# 	@mkdir -p $(dir $@)
# 	$(CC) $(C_FLAGS) -Iinc -c $< -o $@

$(OBJ_DIR)/kernel/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASM_FLAGS) $< -o $@