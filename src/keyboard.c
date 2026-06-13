#include <stdint.h>
#include "../include/io.h"
#include "../include/framebuffer.h"

// An extremely basic US QWERTY translation array
// The index is the hardware scancode, the value is the ASCII character.
const char kbd_us[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
     0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
     0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0,
  '*',   0, ' ',   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
     0,   0,   0,   0,   0,   0, '-',   0,   0,   0, '+',   0,   0,
     0,   0,   0,   0,   0,   0,   0,   0,   0
};

void keyboard_handler() {
    // 1. Read the scancode from the keyboard data port
    uint8_t scancode = inb(0x60);

    // 2. If the top bit is set (scancode > 127), it means a key was RELEASED.
    // For now, we only care about when a key is PRESSED.
    if (!(scancode & 0x80)) {
        char c = kbd_us[scancode];
        if (c != 0) {
            // Create a quick temporary string and draw it!
            char str[2] = {c, '\0'};
            fb_draw_string(str);
        }
    }

    // 3. Send the End of Interrupt (EOI) signal to the Master PIC.
    // If we don't do this, the PIC assumes we are still processing the key
    // and will refuse to send us any more hardware interrupts!
    outb(0x20, 0x20);
}