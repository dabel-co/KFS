#include <stdint.h>
#include "../include/multiboot.h"
#include "../include/framebuffer.h"
#include "../include/idt.h"
#include "../include/io.h"


uint32_t *fb_addr = NULL;
uint32_t fb_width = 0;
uint32_t fb_height = 0;
uint32_t fb_pitch = 0;
uint8_t  fb_bpp = 0;

void kmain(const uint32_t magic, const multiboot_info_t* mbi) {

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) // verify multiboot
        return;

    if (!(mbi->flags & (1 << 12)))  // verify framebuffer
        return;

    // extract framebuffer address and parameters
    fb_addr   = (uint32_t*)(uintptr_t)mbi->framebuffer_addr;
    fb_width  = mbi->framebuffer_width;
    fb_height = mbi->framebuffer_height;
    fb_pitch  = mbi->framebuffer_pitch;
    fb_bpp    = mbi->framebuffer_bpp;

    // draw background and set color
    fb_clear(0x008510B7);
    fb_set_color(0xFFFFFF, 0x008510B7);

    fb_draw_string("Kernel From Scratch initialized.\n");
    fb_draw_string("Framebuffer rendering online...\n");

    fb_draw_string("Remapping PIC hardware...\n");
    pic_remap();

    fb_draw_string("Loading IDT...\n");
    idt_init();
    fb_draw_string("IDT successfully loaded into the CPU!\n");

    fb_draw_string("Enabling Hardware Interrupts...\n");
    __asm__ volatile("sti"); // Turn the interrupt pipeline ON!
    // Loop forever so the kernel doesn't exit
    while(1) {
        // In the future, this will be your idle loop, waiting for hardware interrupts.
    }
}