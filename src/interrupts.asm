section .text
extern exception_handler

; -----------------------------------------------------------------------------
; MACRO 1: For exceptions that DO NOT push an error code
; We push a dummy '0' to keep the stack uniform.
; -----------------------------------------------------------------------------
%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    cli
    push 0          ; Push dummy error code
    push %1         ; Push the interrupt number passed to the macro
    call exception_handler
    hlt
%endmacro

; -----------------------------------------------------------------------------
; MACRO 2: For exceptions that DO push an error code
; The CPU already pushed the error code, so we only push the interrupt number.
; -----------------------------------------------------------------------------
%macro ISR_ERRCODE 1
global isr%1
isr%1:
    cli
    push %1         ; Push the interrupt number
    call exception_handler
    hlt
%endmacro

; -----------------------------------------------------------------------------
; Generate the 32 Exception Handlers
; -----------------------------------------------------------------------------
ISR_NOERRCODE 0  ; Divide by zero
ISR_NOERRCODE 1  ; Debug
ISR_NOERRCODE 2  ; Non-maskable interrupt
ISR_NOERRCODE 3  ; Breakpoint
ISR_NOERRCODE 4  ; Overflow
ISR_NOERRCODE 5  ; Bound range exceeded
ISR_NOERRCODE 6  ; Invalid opcode
ISR_NOERRCODE 7  ; Device not available
ISR_ERRCODE   8  ; Double fault (Pushes an error code!)
ISR_NOERRCODE 9  ; Coprocessor segment overrun
ISR_ERRCODE   10 ; Invalid TSS (Pushes an error code!)
ISR_ERRCODE   11 ; Segment not present (Pushes an error code!)
ISR_ERRCODE   12 ; Stack-segment fault (Pushes an error code!)
ISR_ERRCODE   13 ; General protection fault (Pushes an error code!)
ISR_ERRCODE   14 ; Page fault (Pushes an error code!)
ISR_NOERRCODE 15 ; Reserved
ISR_NOERRCODE 16 ; x87 floating-point exception
ISR_ERRCODE   17 ; Alignment check (Pushes an error code!)
ISR_NOERRCODE 18 ; Machine check
ISR_NOERRCODE 19 ; SIMD floating-point exception
ISR_NOERRCODE 20 ; Virtualization exception
ISR_NOERRCODE 21 ; Control Protection Exception (Pushes an error code!)
ISR_NOERRCODE 22 ; Reserved
ISR_NOERRCODE 23 ; Reserved
ISR_NOERRCODE 24 ; Reserved
ISR_NOERRCODE 25 ; Reserved
ISR_NOERRCODE 26 ; Reserved
ISR_NOERRCODE 27 ; Reserved
ISR_NOERRCODE 28 ; Reserved
ISR_NOERRCODE 29 ; Reserved
ISR_NOERRCODE 30 ; Reserved
ISR_NOERRCODE 31 ; Reserved

extern keyboard_handler ; The C function we are about to write

global isr33
isr33:
    cli              ; Clear interrupts: prevent other interrupts from interrupting us
    pushad           ; Push All: Saves all general-purpose registers to the stack

    call keyboard_handler ; Jump to our C code!

    popad            ; Pop All: Restores the CPU exactly how it was before the interrupt
    sti              ; Set interrupts: allow interrupts to fire again
    iret             ; Interrupt Return: A special return instruction for hardware interrupts