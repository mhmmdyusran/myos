# MYOS Architecture Documentation

Comprehensive guide to MYOS internal architecture and design.

## Table of Contents

1. [Overall Architecture](#overall-architecture)
2. [Boot Process](#boot-process)
3. [Memory Layout](#memory-layout)
4. [Interrupt Handling](#interrupt-handling)
5. [CPU State Management](#cpu-state-management)
6. [Driver Architecture](#driver-architecture)
7. [Shell Architecture](#shell-architecture)
8. [Data Structures](#data-structures)
9. [Module Dependencies](#module-dependencies)

## Overall Architecture

```
┌─────────────────────────────────────────┐
│         MYOS Kernel Architecture        │
├─────────────────────────────────────────┤
│                                         │
│  Shell (Command Interpreter)            │
│  ├─ Command Parser                      │
│  ├─ Command Table                       │
│  └─ Built-in Commands                   │
│                                         │
│  Input Management                       │
│  ├─ Keyboard Driver                     │
│  ├─ Command Buffer                      │
│  └─ Input Processing                    │
│                                         │
│  Display Management                     │
│  ├─ VGA Screen Driver                   │
│  ├─ Text Rendering                      │
│  └─ Cursor Control                      │
│                                         │
│  Interrupt Management                   │
│  ├─ IDT (Interrupt Descriptor Table)    │
│  ├─ PIC (Programmable Interrupt Controller) │
│  ├─ Interrupt Handlers                  │
│  └─ ISR Dispatcher                      │
│                                         │
│  Timer Management                       │
│  └─ PIT (Programmable Interval Timer)   │
│                                         │
│  Hardware Abstraction                   │
│  ├─ Port I/O (inb/outb)                │
│  └─ CPU Instructions                    │
│                                         │
│  Runtime Libraries                      │
│  ├─ String Utilities                    │
│  └─ Memory Management                   │
│                                         │
└─────────────────────────────────────────┘
```

## Boot Process

### Stage 1: Bootloader to Kernel

```
1. BIOS/UEFI loads bootloader (GRUB)
   ↓
2. GRUB reads Multiboot header
   ↓
3. GRUB loads kernel at 0x100000 (1MB)
   ↓
4. Multiboot compliant kernel starts
   ↓
5. multiboot.asm executes
   - Multiboot header structure placed in memory
   ↓
6. kernel_entry.asm executes
   - CPU state initialization
   - Stack setup
   - Jump to kernel_main()
   ↓
7. kernel_main() (kernel.c)
   - Disable interrupts (cli)
   - Initialize display subsystem
   - Initialize CPU interrupt handling
   - Enable interrupts (sti)
   - Start shell
   - Enter main event loop
```

### Multiboot Header

Located in `boot/multiboot.asm`:
```asm
MULTIBOOT_MAGIC = 0x1BADB002
MULTIBOOT_FLAGS = 0x00000003

ALIGN 4
  dd MULTIBOOT_MAGIC
  dd MULTIBOOT_FLAGS
  dd -(MULTIBOOT_MAGIC + MULTIBOOT_FLAGS)  ; Checksum
```

The bootloader verifies:
- Magic number matches
- Checksum is valid
- Kernel is 32-bit compatible

### Entry Point Flow

```c
void kernel_main(void) {
    __asm__ volatile("cli");        // Disable interrupts
    
    // 1. Initialize display
    screen_clear();
    screen_enable_cursor();
    screen_banner();
    
    // 2. Initialize CPU subsystems
    idt_init();                     // Interrupt handling
    pic_remap();                    // Reprogram interrupt controller
    timer_init();                   // Timer
    
    // 3. Enable interrupts
    __asm__ volatile("sti");
    
    // 4. Start shell
    shell_start();
    
    // 5. Main event loop
    while (1) {
        int ch = keyboard_getchar();
        if (ch != -1) {
            shell_handle_input(ch);
        }
        __asm__ volatile("hlt");    // Sleep until interrupt
    }
}
```

## Memory Layout

### Virtual Address Space (32-bit x86)

```
0xFFFFFFFF ──────────────────────────
           │   Kernel Space          │ (Usually mapped to physical 0)
           │                          │
           │   (Reserved for         │
           │    kernel and MMIO)     │
           │                          │
0x00001000 ├──────────────────────────┤
           │                          │
           │   Kernel Code/Data      │ (Loaded at 1MB)
           │   Text (.text)          │
           │   Read-Only (.rodata)   │
           │   Data (.data)          │
           │   BSS (.bss)            │
           │                          │
0x00100000 ├──────────────────────────┤
           │                          │
           │   (Available)            │
           │                          │
0x00000000 └──────────────────────────┘
```

### Physical Memory Layout (1MB to ~2MB)

```
0x200000 ─┬─────────────────────────
          │ BSS (Uninitialized data)
          │
0x1xxxxx ─┤─────────────────────────
          │ Data (.data)
          │
0x1xxxxx ─┤─────────────────────────
          │ Read-only data (.rodata)
          │
0x1xxxxx ─┤─────────────────────────
          │ Code (.text)
          │
0x100000 ─┴─────────────────────────
          │ Multiboot header
```

### Linker Script Mapping

From `linker.ld`:
```
. = 1M;  # Start at 1MB

.multiboot : { *(.multiboot) }  # Must be first
.text      : { *(.text*) }      # Code
.rodata    : { *(.rodata*) }    # Read-only
.data      : { *(.data*) }      # Initialized
.bss       : { *(.bss*) }       # Uninitialized
```

## Interrupt Handling

### Interrupt Descriptor Table (IDT)

The IDT is a table of 256 interrupt gate descriptors, each 8 bytes.

```c
struct idt_entry {
    uint16_t base_low;      // Lower 16 bits of ISR address
    uint16_t selector;      // Code segment selector (0x10 = kernel)
    uint8_t  zero;          // Must be 0
    uint8_t  flags;         // Flags (present, privilege level, type)
    uint16_t base_high;     // Upper 16 bits of ISR address
} __attribute__((packed));
```

### IDT Initialization Flow

```
1. Create IDT array (256 entries)
2. For each entry (0-255):
   - Set base address to default_isr
   - Set code segment to kernel CS (0x10)
   - Set flags: present=1, ring=0, type=0xE (interrupt gate)
3. Override specific vectors:
   - Vector 32 (IRQ0): timer_isr
   - Vector 33 (IRQ1): keyboard_isr
4. Load IDT using LIDT instruction
```

### Interrupt Vector Mapping

| Vector | IRQ | Source | Handler | Purpose |
|--------|-----|--------|---------|---------|
| 0-31 | N/A | CPU | default_isr | CPU exceptions |
| 32 | 0 | PIT | timer_isr | Timer tick (100 Hz) |
| 33 | 1 | Keyboard | keyboard_isr | PS/2 keyboard |
| 34-255 | N/A | N/A | default_isr | Unhandled |

### Programmable Interrupt Controller (PIC)

The 8259 PIC remapping redirects IRQs to avoid conflicts with CPU exceptions.

```
Master PIC              Slave PIC
IRQ0-7                  IRQ8-15
  ↓                       ↓
INT 32-39              INT 40-47

In MYOS:
IRQ0 → INT 32 (Timer)
IRQ1 → INT 33 (Keyboard)
```

### PIC Remapping Sequence

```c
void pic_remap(void) {
    outb(0x20, 0x11);   // ICW1: Start init sequence (Master)
    outb(0xA0, 0x11);   // ICW1: Start init sequence (Slave)
    
    outb(0x21, 0x20);   // ICW2: Master IRQs → INT 32
    outb(0xA1, 0x28);   // ICW2: Slave IRQs → INT 40 (not used)
    
    outb(0x21, 0x04);   // ICW3: Configure cascading
    outb(0xA1, 0x02);   // ICW3: Slave on IR2
    
    outb(0x21, 0x01);   // ICW4: 8086 mode
    outb(0xA1, 0x01);   // ICW4: 8086 mode
    
    outb(0x21, 0x0);    // OCW1: Enable all interrupts (Master)
    outb(0xA1, 0x0);    // OCW1: Enable all interrupts (Slave)
}
```

### Interrupt Handler Flow

```asm
; Example: Timer ISR
timer_isr:
    pusha                   # Save all general registers
    
    call timer_tick         # C function to handle tick
    
    mov al, 0x20            # EOI (End Of Interrupt)
    out 0x20, al            # Send to master PIC
    
    popa                    # Restore registers
    iret                    # Return from interrupt
```

## CPU State Management

### Privilege Levels

MYOS runs entirely in Ring 0 (kernel mode):
- No user mode protection
- Direct access to all hardware
- No memory protection

### Register Usage

| Register | Purpose |
|----------|---------|
| EAX | Accumulator (return values) |
| EBX | Base register |
| ECX | Counter (loops) |
| EDX | Data register |
| ESI | Source index (strings) |
| EDI | Destination index (strings) |
| EBP | Base pointer (stack frames) |
| ESP | Stack pointer |

### Stack

```
ESP (Stack Pointer)
  ↑
  │
┌─┴────────────────────┐
│  Local Variables     │
├──────────────────────┤
│  Return Address      │
├──────────────────────┤
│  Previous EBP        │
├──────────────────────┤
│  Function Arguments  │
└──────────────────────┘
```

### CPU Flags

```
EFLAGS Register
Bit 0: CF (Carry Flag)
Bit 1: 1 (Reserved, always 1)
Bit 2: PF (Parity Flag)
Bit 3: 0 (Reserved)
Bit 4: AF (Auxiliary Carry Flag)
Bit 5: 0 (Reserved)
Bit 6: ZF (Zero Flag)
Bit 7: SF (Sign Flag)
Bit 8: TF (Trap Flag)
Bit 9: IF (Interrupt Enable) ← Important!
Bit 10: DF (Direction Flag)
Bit 11: OF (Overflow Flag)
```

Critical flags:
- **IF (Interrupt Flag)**: 1 = interrupts enabled, 0 = disabled
  - Set by `sti` instruction
  - Cleared by `cli` instruction

## Driver Architecture

### Layered Driver Model

```
┌─────────────────────────────┐
│     Application Layer       │ (Shell, Commands)
├─────────────────────────────┤
│   High-Level Drivers        │ (Keyboard interface, Screen interface)
├─────────────────────────────┤
│   Low-Level Drivers         │ (ISRs, Hardware access)
├─────────────────────────────┤
│   Hardware Abstraction      │ (Port I/O, CPU instructions)
├─────────────────────────────┤
│        Hardware             │ (VGA, PIT, PIC, Keyboard controller)
└─────────────────────────────┘
```

### VGA Display Driver

```
VGA Memory Map (Physical: 0xB8000)
Each character cell = 2 bytes:
  Byte 0: ASCII character
  Byte 1: Attributes
    Bit 7: Blink
    Bit 6-4: Background color
    Bit 3: Bright/Intensity
    Bit 2-0: Foreground color

Color values: 0=Black, 1=Blue, 2=Green, 3=Cyan,
              4=Red, 5=Magenta, 6=Brown, 7=White
```

### Keyboard Driver

```
PS/2 Keyboard Interface
Port 0x60: Data register (read scancode)
Port 0x64: Status register

PS/2 Scancode Processing:
1. Read from port 0x60
2. Check for 0xE0 (extended key prefix)
3. If extended: wait for next scancode and map to arrow keys
4. Otherwise: map scancode using keymap table
5. Return ASCII or special code (-100 to -103 for arrows)
```

## Shell Architecture

### Command Processing Pipeline

```
User Input
    ↓
Keyboard Buffer (circular)
    ↓
shell_handle_input()
    ├─ Special Keys: Cursor, Backspace, Enter
    ├─ Regular Keys: Add to buffer
    └─ Enter: Parse and execute
    ↓
shell_handle_line()
    ├─ Extract command name
    ├─ Search command table
    ├─ Extract arguments
    └─ Call command function
    ↓
Command Function
    └─ Perform action
    ↓
Return to Prompt
```

### Command Table Structure

```c
struct shell_cmd {
    const char* name;   // Command name
    const char* desc;   // Description
    cmd_func_t func;    // Handler function pointer
};

shell_commands[] = {
    { "help",  "show this help",  cmd_help  },
    { "clear", "clear screen",    cmd_clear },
    { "echo",  "print arguments", cmd_echo  },
};
```

### Command Parsing

```
Input: "echo hello world"
       ↓
Extract command name:
  Find first space
  "echo" vs "help" → Match at index 0
       ↓
Extract arguments:
  Skip command ("echo")
  Skip spaces
  Arguments: "hello world"
       ↓
Execute: cmd_echo("hello world")
```

## Data Structures

### Command Buffer

```c
#define CMD_BUF_SIZE 128

static char buf[CMD_BUF_SIZE];      // Command text
static int len = 0;                  // Current length
static int cursor_pos = 0;           // Cursor position

Invariant: buf[len] == '\0'  (always null-terminated)
```

### Keyboard Buffer

```c
#define KB_BUF_SIZE 32

static uint8_t kb_buf[KB_BUF_SIZE];  // Circular buffer
static uint8_t kb_head = 0;          // Write pointer
static uint8_t kb_tail = 0;          // Read pointer
```

## Module Dependencies

### Dependency Graph

```
kernel.c
  ├─ screen.h
  │   └─ io.h
  ├─ keyboard.h
  │   ├─ screen.h
  │   └─ io.h
  ├─ shell/shell.h
  │   ├─ cmd.h
  │   ├─ screen.h
  │   ├─ string.h
  │   └─ shell/cmd_table.h
  │       └─ shell/commands/commands.h
  ├─ idt.c
  │   └─ (extern handlers)
  ├─ pic.c
  │   └─ io.h
  └─ timer.c
      └─ io.h

shell/shell.c
  ├─ screen.h
  ├─ cmd.h
  ├─ string.h
  └─ cmd_table.h
      └─ commands.h

shell/commands/*.c
  └─ screen.h
```

### Initialization Dependency Order

```
1. Hardware Abstraction (io.h)
2. Display (screen)
3. Keyboard Buffer (keyboard buffer management)
4. Interrupts (idt, pic)
5. Timer
6. Shell
7. Application
```

This order ensures that:
- Hardware is initialized before use
- Display is ready for debugging output
- Interrupts are configured before enabling them
- Shell can use all subsystems

---

For implementation details, refer to individual module documentation in the source files.
