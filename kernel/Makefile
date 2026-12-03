# Sources
KERN_C_SRCS := \
	$(wildcard *.c) \
	$(wildcard arch/x86c/*.c) \
	$(wildcard arch/x86c/i386/*.c) \
	$(wildcard core/*.c) \
	$(wildcard driver/serial/*.c)

KERN_ASM_SRCS := \
	$(wildcard arch/x86c/i386/*.s) \
	$(wildcard boot/*.s)

KERN_OBJS := \
	$(patsubst %.c, $(OBJ_DIR)/kernel/%.o, $(KERN_C_SRCS)) \
	$(patsubst %.s, $(OBJ_DIR)/kernel/%.o, $(KERN_ASM_SRCS))

KERN_LINKER_SCRIPT := \
	arch/x86c/i386/kern.ld

-include $(DEPS)

# Targets
kern_build: $(KERN_OBJS)
	@mkdir -p $(OUT_DIR)
	$(LD) $(LD_FLAGS) -T $(KERN_LINKER_SCRIPT) $^ -o $(OUT_DIR)/kernel.elf

$(OBJ_DIR)/kernel/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(C_FLAGS) -Iinc -c $< -o $@

$(OBJ_DIR)/kernel/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASM_FLAGS) $< -o $@