# Sources
KERN_C_SRCS := \
	$(wildcard *.c) \
	$(wildcard arch/i386/*.c) \
	$(wildcard core/*.c) \
	$(wildcard driver/*.c) \

KERN_ASM_SRCS := \
	$(wildcard arch/i386/*.s) \
	$(wildcard boot/*.s)

KERN_OBJS := \
	$(patsubst %.c, $(OBJ_DIR)/kernel/%.o, $(KERN_C_SRCS)) \
	$(patsubst %.s, $(OBJ_DIR)/kernel/%.o, $(KERN_ASM_SRCS))

-include $(DEPS)

# Targets
.PHONY: kern_build

kern_build: $(KERN_OBJS)
	@mkdir -p $(OUT_DIR)
	$(LD) $(LD_FLAGS) -T arch/i386/kern.ld $(KERN_OBJS) -o $(OUT_DIR)/kernel.elf

$(OBJ_DIR)/kernel/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(C_FLAGS) -Iinc -c $< -o $@

$(OBJ_DIR)/kernel/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASM_FLAGS) $< -o $@