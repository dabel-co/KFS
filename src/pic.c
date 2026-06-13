#include <stdint.h>
#include "../include/io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

// ICW1: Tell the PIC we are initializing it and it should wait for 3 more words
#define ICW1_INIT    0x10
#define ICW1_ICW4    0x01 // Indicates that ICW4 will be sent

// Reprogram the PIC so hardware interrupts start at 32 instead of 8!
void pic_remap() {
    uint8_t a1, a2;

    // 1. Save the current interrupt masks (what hardware is currently enabled/disabled)
    a1 = inb(PIC1_DATA);
    a2 = inb(PIC2_DATA);

    // 2. Start the Initialization Sequence (ICW1)
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4); io_wait();
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4); io_wait();

    // 3. Define the Offsets (ICW2)
    // Master PIC starts at Interrupt 32 (0x20)
    outb(PIC1_DATA, 0x20); io_wait();
    // Slave PIC starts at Interrupt 40 (0x28)
    outb(PIC2_DATA, 0x28); io_wait();

    // 4. Cascade wiring (ICW3)
    // Tell Master PIC that there is a Slave PIC at IRQ2 (0000 0100)
    outb(PIC1_DATA, 4); io_wait();
    // Tell Slave PIC its cascade identity (0000 0010)
    outb(PIC2_DATA, 2); io_wait();

    // 5. Environment Info (ICW4)
    // Tell both PICs we are running in 8086/32-bit mode
    outb(PIC1_DATA, 0x01); io_wait();
    outb(PIC2_DATA, 0x01); io_wait();

    // 6. Restore the saved masks
    outb(PIC1_DATA, a1);
    outb(PIC2_DATA, a2);
}