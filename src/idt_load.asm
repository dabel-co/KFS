section .text
global idt_load

; This function is called from C as: void idt_load(uint32_t ptr);
idt_load:
    ; When C calls a function, it pushes the arguments onto the stack.
    ; [esp] contains the return address back to C.
    ; [esp + 4] contains the first argument (our pointer address).
    mov eax, [esp + 4]

    ; Load the IDT into the CPU using the address stored in eax
    lidt [eax]

    ; Return back to our C code
    ret