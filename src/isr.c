#include <stdint.h>
#include "../include/framebuffer.h" // We need your graphics engine!

// A simple array mapping Intel's interrupt numbers to human-readable strings
const char *exception_messages[] = {
    "Division By Zero",
    "Debug",
    "Non Maskable Interrupt",
    "Breakpoint",
    "Into Detected Overflow",
    "Out of Bounds",
    "Invalid Opcode",
    "No Coprocessor",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Bad TSS",
    "Segment Not Present",
    "Stack Fault",
    "General Protection Fault",
    "Page Fault",
    "Unknown Interrupt",
    "Coprocessor Fault",
    "Alignment Check",
    "Machine Check",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved",
    "Reserved"
};

// Assembly calls this function and passes the pushed number as 'int_no'
void exception_handler(uint32_t int_no) {
    // Change the screen to a scary Red background to indicate a kernel panic!
    fb_clear(0x00AA0000);
    fb_set_color(0xFFFFFF, 0x00AA0000); // White text on Red

    fb_draw_string("\n !!! KERNEL PANIC !!! \n\n");
    fb_draw_string(" CPU EXCEPTION: ");

    if (int_no < 32) {
        fb_draw_string(exception_messages[int_no]);
    } else {
        fb_draw_string("Unknown Exception");
    }

    fb_draw_string("\n\n System Halted.");

    // Enter an infinite loop to lock up the machine safely
    while(1) {
        // Assembly 'hlt' command can also be called here via inline assembly
    }
}