SECTION .multiboot
align 4

dd 0x1BADB002          ; magic number (WAJIB)
dd 0x0                 ; flags
dd -(0x1BADB002)       ; checksum (magic + flags + checksum = 0)

