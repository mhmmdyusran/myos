/*
 * linker.ld - GNU Linker script for kernel image
 * 
 * Defines the memory layout and sections for the kernel executable.
 * Maps sections to physical memory addresses starting at 1MB.
 */

ENTRY(_start)

/*
 * Program headers define memory segments with their access permissions.
 * text: Read + Execute permissions (code sections)
 * data: Read + Write permissions (data sections)
 */
PHDRS {
    text PT_LOAD FLAGS(5);   /* R + X (Read + Execute) */
    data PT_LOAD FLAGS(6);   /* R + W (Read + Write) */
}

SECTIONS {
    /* Kernel starts at 1MB (0x100000) */
    . = 1M;

    /* Multiboot header - must be first */
    .multiboot : { *(.multiboot) } :text
    
    /* Executable code section */
    .text      : { *(.text*) }     :text
    
    /* Read-only data section */
    .rodata    : { *(.rodata*) }   :text
    
    /* Initialized data section */
    .data      : { *(.data*) }     :data
    
    /* Uninitialized data section (BSS) */
    .bss       : { *(.bss*) }      :data
}

