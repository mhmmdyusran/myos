# MYOS - A Minimal x86 Operating System

A 32-bit x86 operating system kernel built from scratch with support for interrupt handling, keyboard input, timer management, and a basic command-line shell.

## Features

- **32-bit x86 Architecture Support**
  - Multiboot-compatible bootloader support
  - Interrupt Descriptor Table (IDT) setup
  - Programmable Interrupt Controller (PIC) remapping

- **Input/Output Management**
  - PS/2 keyboard driver with scancode translation
  - Arrow key support (LEFT, RIGHT, UP, DOWN)
  - Command buffer with in-line editing

- **Hardware Management**
  - 8254 Programmable Interval Timer (PIT) at 100 Hz
  - VGA text mode display (80x25)
  - Hardware cursor control

- **Shell & Commands**
  - Interactive command-line shell
  - Command parsing and execution
  - Built-in commands: `help`, `clear`, `echo`
  - Extensible command system

## Project Structure

```
myos/
├── boot/                      # Bootloader code
│   ├── multiboot.asm         # Multiboot header
│   └── kernel_entry.asm      # Kernel entry point
├── arch/
│   └── x86/                  # x86 architecture-specific code
│       ├── default_isr.asm   # Default ISR handler
│       ├── keyboard_isr.asm  # Keyboard interrupt handler
│       └── timer_isr.asm     # Timer interrupt handler
├── kernel/                    # Kernel source code
│   ├── kernel.c              # Kernel main entry point
│   ├── screen.c/.h           # VGA display driver
│   ├── keyboard.c/.h         # PS/2 keyboard driver
│   ├── cmd.c/.h              # Command buffer management
│   ├── idt.c                 # IDT initialization
│   ├── pic.c                 # PIC remapping
│   ├── timer.c               # Timer initialization
│   ├── io.h                  # Port I/O operations
│   ├── string.c/.h           # String utilities
│   └── shell/                # Shell subsystem
│       ├── shell.c/.h        # Shell implementation
│       ├── cmd_table.c/.h    # Command table
│       └── commands/         # Shell commands
│           ├── help.c        # Help command
│           ├── clear.c       # Clear command
│           └── echo.c        # Echo command
├── build/                    # Build output directory
├── iso/                      # ISO image directory
├── linker.ld                 # GNU linker script
├── Makefile                  # Build configuration
└── grub.cfg                  # GRUB bootloader config
```

## Prerequisites

### Build Tools
- `gcc` (32-bit support)
- `nasm` (Netwide Assembler)
- `ld` (GNU linker)
- `grub-mkrescue` (for ISO creation)
- `xorriso` (ISO 9660 manipulation)
- `make`

### Optional (for running)
- `qemu-system-i386` (x86 emulator)
- `bochs` (x86 emulator alternative)
- `VirtualBox` (virtualization)

### Installation

**Ubuntu/Debian:**
```bash
sudo apt-get install build-essential nasm grub-common grub-pc-bin xorriso
sudo apt-get install qemu-system-x86  # Optional: for testing
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc nasm make grub2-tools xorriso genisoimage
sudo dnf install qemu-system-x86  # Optional: for testing
```

**macOS:**
```bash
brew install nasm grub xorriso
brew tap homebrew/cask && brew cask install qemu  # Optional
```

## Building

### Compile the kernel
```bash
make
```

This will:
1. Compile all C source files to object files
2. Assemble all ASM files
3. Link object files into an ELF executable
4. Create an ISO image with GRUB bootloader

### Clean build artifacts
```bash
make clean
```

### Run on QEMU (requires qemu-system-i386)
```bash
qemu-system-i386 -cdrom build/myos.iso
```

## Usage

### Boot the OS

When the OS boots, you'll see:
- MYOS banner and version information
- Command prompt: `> `

### Available Commands

#### `help`
Display all available commands with descriptions.
```
> help
help - show this help
clear - clear screen
echo - print arguments
```

#### `clear`
Clear the screen and display the banner.
```
> clear
```

#### `echo`
Print arguments to the screen.
```
> echo Hello, World!
Hello, World!
```

### Keyboard Controls

| Key | Action |
|-----|--------|
| **Arrow Keys** | Move cursor left/right within the command line |
| **Backspace** | Delete character before cursor |
| **Enter** | Execute the command |
| **Regular Keys** | Type command text |

### Command Editing

The shell supports in-line editing:
```
> e[cursor]cho test
  ↑ cursor positioned after 'e'

Press RIGHT ARROW twice
> echo[cursor] test

Type a space
> echo [cursor]test

Press Backspace
> echo[cursor]test
```

## Architecture Overview

### Boot Process
1. Bootloader loads the kernel at 1MB (0x100000)
2. `multiboot.asm` provides Multiboot header
3. `kernel_entry.asm` initializes minimal CPU state
4. `kernel_main()` sets up subsystems in order

### Initialization Sequence
1. **Display**: Clear screen, enable cursor, show banner
2. **Interrupt Handling**: Initialize IDT, remap PIC
3. **Timer**: Initialize 8254 PIT at 100 Hz
4. **Enable Interrupts**: Set CPU IF flag
5. **Shell**: Start command-line interface
6. **Event Loop**: Process keyboard input continuously

### Interrupt Handling

| Vector | IRQ | Handler | Source |
|--------|-----|---------|--------|
| 32 | 0 | timer_isr | 8254 PIT |
| 33 | 1 | keyboard_isr | PS/2 Keyboard |
| Others | N/A | default_isr | Unhandled |

### Memory Layout

```
0x100000 (1MB) ─────────────────
           .multiboot      <- Multiboot header
           .text           <- Code sections
           .rodata         <- Read-only data
           .data           <- Initialized data
           .bss            <- Uninitialized data
          ─────────────────
```

## Code Documentation

All source files include comprehensive documentation:
- **File-level comments** explaining purpose and functionality
- **Function documentation** with parameter and return value descriptions
- **Inline comments** in English describing complex logic

Example:
```c
/**
 * Read a byte from an I/O port.
 * 
 * @param port The I/O port address
 * @return The byte value read from the port
 */
static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}
```

## Extending the OS

### Adding New Commands

1. Create a new file in `kernel/shell/commands/`:
```c
// kernel/shell/commands/mycommand.c
#include "../../screen.h"

void cmd_mycommand(const char* args) {
    screen_puts("My command output\n");
}
```

2. Add declaration to `kernel/shell/commands/commands.h`:
```c
void cmd_mycommand(const char* args);
```

3. Register in `kernel/shell/cmd_table.c`:
```c
struct shell_cmd shell_commands[] = {
    // ... existing commands
    { "mycommand", "my command description", cmd_mycommand },
};
```

4. Update `Makefile` to compile the new file

5. Update `shell_command_count` if using static array

### Adding Interrupt Handlers

1. Create handler in `arch/x86/`:
```asm
; arch/x86/myhandler.asm
global my_isr
extern my_handler_function

my_isr:
    pusha
    call my_handler_function
    mov al, 0x20
    out 0x20, al
    popa
    iret
```

2. Declare in `kernel/idt.c`:
```c
extern void my_isr(void);
```

3. Register in `idt_init()`:
```c
idt_set_gate(VECTOR_NUMBER, (uint32_t)my_isr);
```

## Known Limitations

- Single-core execution only
- No virtual memory (direct physical addressing)
- No multi-tasking or process management
- Limited string utilities
- No persistent storage or filesystem
- Shell commands take arguments as raw strings (no parsing)
- No protection rings or privilege levels enforcement
- 32-bit only (no 64-bit support)

## Testing

### Manual Testing Checklist
- [ ] Boot successfully from ISO
- [ ] Banner displays correctly
- [ ] Prompt appears
- [ ] Type `help` - shows all commands
- [ ] Type `clear` - clears screen and shows banner
- [ ] Type `echo Hello World` - displays the text
- [ ] Arrow keys move cursor in command line
- [ ] Backspace deletes characters
- [ ] Invalid command shows error message

### Debugging with GDB (optional)
```bash
# Terminal 1: Start QEMU with debug server
qemu-system-i386 -cdrom build/myos.iso -s -S

# Terminal 2: Connect with GDB
gdb -ex "file build/kernel.elf" -ex "target remote localhost:1234"
```

## Contributing

This is a learning/educational project. Feel free to:
- Study the code
- Modify and extend it
- Create your own version
- Report issues or suggest improvements

## License

This project is provided as-is for educational purposes. See [LICENSE](LICENSE) file for details.

## Author

**mhmmdyusran** - Educational OS project

## References

### x86 Architecture
- [x86 Instruction Set Reference](https://www.felixcloutier.com/x86/)
- [IA-32 Intel Architecture Software Developer Manual](https://software.intel.com/content/www/us/en/develop/articles/intel-sdm.html)

### OS Development
- [OSDev.org](https://wiki.osdev.org/)
- [Bran's Kernel Development Tutorial](http://www.brokenthorn.com/Resources/OSDevIndex.html)
- [James Molloy's OS Development Tutorial](http://www.jamesmolloy.co.uk/tutorial_html/)

### Bootloading
- [Multiboot Specification](https://www.gnu.org/software/grub/manual/multiboot/multiboot.html)
- [GRUB Manual](https://www.gnu.org/software/grub/manual/)

### Tools
- [GNU Linker Documentation](https://sourceware.org/binutils/docs/ld/)
- [NASM Manual](https://www.nasm.us/doc/)
- [GCC Manual](https://gcc.gnu.org/onlinedocs/)

## Changelog

### v0.1 (Initial Release)
- Basic x86 kernel with interrupt handling
- PS/2 keyboard driver
- VGA text mode display
- Command-line shell
- Built-in commands: help, clear, echo

## Support

For issues, questions, or suggestions:
- Check existing documentation
- Review code comments
- Study the OSDev.org wiki
- Examine similar OS projects

## Compiled ISO

- [myos.iso](https://filebin.net/2cxnjxvc4jft37yz)

---
