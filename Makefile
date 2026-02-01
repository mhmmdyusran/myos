# ===== TOOLS =====
CC = gcc
AS = nasm
LD = ld

# ===== FLAGS =====
CFLAGS  = -m32 -ffreestanding -fno-pie -fno-stack-protector
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld

# ===== DIRECTORIES =====
BUILD   = build
ISO_DIR = iso

# ===== OBJECT FILES =====
OBJS = \
 $(BUILD)/multiboot.o \
 $(BUILD)/kernel_entry.o \
 $(BUILD)/keyboard_isr.o \
 $(BUILD)/default_isr.o \
 $(BUILD)/timer_isr.o \
 $(BUILD)/kernel.o \
 $(BUILD)/idt.o \
 $(BUILD)/keyboard.o \
 $(BUILD)/pic.o \
 $(BUILD)/timer.o \
 $(BUILD)/screen.o \
 $(BUILD)/string.o \
 $(BUILD)/cmd.o \
 $(BUILD)/shell.o \
 $(BUILD)/cmd_table.o \
 $(BUILD)/help.o \
 $(BUILD)/clear.o \
 $(BUILD)/echo.o

# ===== DEFAULT TARGET =====
all: $(BUILD)/myos.iso

# ===== BUILD DIR =====
$(BUILD):
	mkdir -p $(BUILD)

# ===== ASM FILES =====
$(BUILD)/multiboot.o: boot/multiboot.asm | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/kernel_entry.o: boot/kernel_entry.asm | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/keyboard_isr.o: arch/x86/keyboard_isr.asm | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/default_isr.o: arch/x86/default_isr.asm | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/timer_isr.o: arch/x86/timer_isr.asm | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

# ===== C FILES =====
$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/idt.o: kernel/idt.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/keyboard.o: kernel/keyboard.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/pic.o: kernel/pic.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/timer.o: kernel/timer.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/screen.o: kernel/screen.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/string.o: kernel/string.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/cmd.o: kernel/cmd.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/shell.o: kernel/shell/shell.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/cmd_table.o: kernel/shell/cmd_table.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/help.o: kernel/shell/commands/help.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/clear.o: kernel/shell/commands/clear.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/echo.o: kernel/shell/commands/echo.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# ===== LINK KERNEL =====
$(BUILD)/kernel.bin: $(OBJS)
	$(LD) $(LDFLAGS) $^ -o $@

# ===== BUILD ISO =====
$(BUILD)/myos.iso: $(BUILD)/kernel.bin
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(BUILD)/kernel.bin $(ISO_DIR)/boot/
	cp grub.cfg $(ISO_DIR)/boot/grub/
	grub-mkrescue -o $@ $(ISO_DIR)

# ===== CLEAN =====
clean:
	rm -rf $(BUILD)/*
	rm -f $(ISO_DIR)/boot/kernel.bin
	rm -f $(ISO_DIR)/boot/grub/grub.cfg
