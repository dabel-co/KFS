; Multiboot header constants
MBALIGN     equ  1 << 0                 ; align loaded modules on page boundaries
MEMINFO     equ  1 << 1                 ; provide memory map
VIDEOMODE   equ  1 << 2                 ; request a framebuffer (graphics mode)
MBFLAGS     equ  MBALIGN | MEMINFO | VIDEOMODE ; multiboot, framebuffer flags
MAGIC       equ  0x1BADB002             ; 'magic number' lets bootloader find the header
CHECKSUM    equ -(MAGIC + MBFLAGS)      ; checksum of above, to prove we are multiboot

section .multiboot
align 4
    dd MAGIC
    dd MBFLAGS
    dd CHECKSUM

    dd 0, 0, 0, 0, 0 ; video settings start at offset 32, so we zero out from 12 to 32
    ; https://www.gnu.org/software/grub/manual/multiboot/multiboot.pdf

    dd 0    ; request linear framebuffer
    dd 1024 ; request width
    dd 768  ; request height
    dd 32   ; request depth

; create stack
section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

; entry point
section .text
global _start:function (_start.end - _start)
_start:
    mov esp, stack_top
    push ebx ; push multiboot
    push eax ; push magic number
    extern kmain
    call kmain
    cli    ; Disable interrupts and halt the CPU if kmain ever returns
.hang:
    hlt
    jmp .hang
.end: