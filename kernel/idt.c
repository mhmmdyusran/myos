/**
 * idt.c - Interrupt Descriptor Table (IDT) initialization
 * 
 * Sets up the x86 IDT for handling CPU exceptions and hardware interrupts.
 * Maps interrupt vectors to their respective handler functions.
 */

#include <stdint.h>

/**
 * IDT entry structure.
 * Each entry describes an interrupt handler location and properties.
 */
struct idt_entry {
    uint16_t base_low;   /**< Lower 16 bits of handler address */
    uint16_t selector;   /**< Code segment selector */
    uint8_t  zero;       /**< Reserved, must be zero */
    uint8_t  flags;      /**< Flags (present, DPL, gate type) */
    uint16_t base_high;  /**< Upper 16 bits of handler address */
} __attribute__((packed));

/**
 * IDT pointer structure.
 * Passed to LIDT instruction for loading the IDT.
 */
struct idt_ptr {
    uint16_t limit;  /**< IDT size - 1 */
    uint32_t base;   /**< IDT base address */
} __attribute__((packed));

/** The Interrupt Descriptor Table (256 entries) */
struct idt_entry idt[256];

/** IDT pointer for LIDT instruction */
struct idt_ptr idtp;

/** External assembly interrupt handlers */
extern void keyboard_isr(void);
extern void default_isr(void);
extern void timer_isr(void);

/**
 * Set an IDT entry for a given interrupt vector.
 * 
 * @param num Interrupt vector number (0-255)
 * @param base Address of the interrupt handler
 */
static inline void idt_set_gate(uint8_t num, uint32_t base) {
    idt[num].base_low  = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;
    idt[num].selector  = 0x10;     /* Kernel code segment */
    idt[num].zero      = 0;
    idt[num].flags     = 0x8E;     /* Present, Ring 0, Interrupt gate */
}

/**
 * Load the IDT into the CPU using LIDT instruction.
 */
static inline void idt_load(void) {
    __asm__ volatile ("lidt (%0)" : : "r" (&idtp));
}

/**
 * Initialize the Interrupt Descriptor Table.
 * Sets up default handlers for all interrupts and enables
 * specific handlers for keyboard and timer interrupts.
 */
void idt_init(void) {
    idtp.limit = (sizeof(struct idt_entry) * 256) - 1;
    idtp.base  = (uint32_t)&idt;

    /* Set all interrupts to default handler */
    for (int i = 0; i < 256; i++) {
        idt_set_gate(i, (uint32_t)default_isr);
    }

    /* Timer interrupt (IRQ0 → vector 32) */
    idt_set_gate(32, (uint32_t)timer_isr);
    /* Keyboard interrupt (IRQ1 → vector 33) */
    idt_set_gate(33, (uint32_t)keyboard_isr);

    idt_load();
}
