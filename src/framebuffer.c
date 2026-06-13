#include "../include/framebuffer.h"
#include "../include/font8x8.h" // Your downloaded font array

// Define the globals here. kmain will set these values.


// Internal state for our text renderer
static uint32_t cursor_x = 0;
static uint32_t cursor_y = 0;
static uint32_t current_fg = 0xFFFFFF; // White
static uint32_t current_bg = 0x000000; // Black

void fb_set_color(const uint32_t fg, const uint32_t bg) {
    current_fg = fg;
    current_bg = bg;
}

void fb_set_cursor(const uint32_t x, const uint32_t y) {
    cursor_x = x;
    cursor_y = y;
}

void fb_clear(const uint32_t color) {
    for (uint32_t y = 0; y < fb_height; y++) {
        for (uint32_t x = 0; x < fb_width; x++) {
            fb_put_pixel(x, y, color);
        }
    }
    fb_set_cursor(0, 0); // Reset cursor to top-left
}

void fb_put_pixel(const uint32_t x, const uint32_t y, const uint32_t color) {
    // Bounds checking to prevent writing memory outside the screen
    if (x >= fb_width || y >= fb_height) return;

    // Pitch is bytes-per-row. We use a byte pointer (uint8_t*) to do exact math,
    // then cast back to a 32-bit pointer to write the hex color.
    const uint32_t offset = (y * fb_pitch) + (x * (fb_bpp / 8));
    *(uint32_t*)((uint8_t*)fb_addr + offset) = color;
}

void fb_draw_char(const char c) {
    // Handle newlines natively
    if (c == '\n') {
        cursor_x = 0;
        cursor_y += 8; // Drop down one character height
        return;
    }

    // Only print basic ASCII
    if ((uint8_t)c > 127) return;

    // Grab the 8-byte array for this specific character
    const uint8_t *glyph = font8x8_basic[(uint8_t)c];

    for (int cy = 0; cy < 8; cy++) {
        for (int cx = 0; cx < 8; cx++) {
            // Bitwise magic: check if the bit at the current pixel is a 1 or 0
            // 1 << (7 - cx) isolates the exact bit for the column we are on
            if (glyph[cy] & (1 << cx)) {
                fb_put_pixel(cursor_x + cx, cursor_y + cy, current_fg);
            } else {
                fb_put_pixel(cursor_x + cx, cursor_y + cy, current_bg);
            }
        }
    }

    // Move the cursor forward by the width of the character
    cursor_x += 8;

    // Line wrap if we hit the edge of the screen
    if (cursor_x >= fb_width) {
        cursor_x = 0;
        cursor_y += 8;
    }
}

void fb_draw_string(const char *str) {
    while (*str) {
        fb_draw_char(*str++);
    }
}