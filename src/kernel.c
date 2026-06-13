#include <stdint.h>
#include "../include/multiboot.h"
#include "../include/framebuffer.h"


uint32_t *fb_addr = NULL;
uint32_t fb_width = 0;
uint32_t fb_height = 0;
uint32_t fb_pitch = 0;
uint8_t  fb_bpp = 0;

void kmain(const uint32_t magic, const multiboot_info_t* mbi) {

    // 1. Verify we were actually booted by a Multiboot-compliant bootloader (GRUB)
    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        return;
    }

    // 2. Check if GRUB actually gave us the framebuffer info we asked for
    if (!(mbi->flags & (1 << 12))) {
        return;
    }

    // 3. Extract the physical address and dimensions of the screen
    // We are assigning these directly to the global variables living in framebuffer.c!
    fb_addr   = (uint32_t*)(uintptr_t)mbi->framebuffer_addr;
    fb_width  = mbi->framebuffer_width;
    fb_height = mbi->framebuffer_height;
    fb_pitch  = mbi->framebuffer_pitch;
    fb_bpp    = mbi->framebuffer_bpp;

    // 4. Paint the entire screen a solid color and print text!
    fb_clear(0x001122AA);
    fb_set_color(0xFFFFFF, 0x001122AA);

    fb_draw_string("Kernel From Scratch initialized.\n");
    fb_draw_string("Framebuffer rendering online...\n");

    // Loop forever so the kernel doesn't exit
    while(1) {
        // In the future, this will be your idle loop, waiting for hardware interrupts.
    }
}