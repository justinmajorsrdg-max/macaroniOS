bits 32
section .multiboot
    align 4
    dd 0x1BADB002              ; Magic number for GRUB
    dd 0x00                    ; Flags
    dd - (0x1BADB002 + 0x00)   ; Checksum

section .text
global start
extern kernel_main             ; Connects to your C++ file

start:
    cli                        ; Turn off interrupts
    mov esp, stack_space       ; Set up the stack pointer
    call kernel_main           ; Jump to C++!
    hlt                        ; Halt the CPU if kernel returns

section .bss
resb 8192                      ; Reserve 8KB for the stack
stack_space:
