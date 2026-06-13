#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stdint.h>
#include <stddef.h>

// Global graphics state populated by kmain
extern uint32_t *fb_addr;
extern uint32_t fb_width;
extern uint32_t fb_height;
extern uint32_t fb_pitch;
extern uint8_t  fb_bpp;

// Core graphics functions
void fb_put_pixel(uint32_t x, uint32_t y, uint32_t color);
void fb_clear(uint32_t color);

// Text rendering functions
void fb_set_color(uint32_t fg, uint32_t bg);
void fb_set_cursor(uint32_t x, uint32_t y);
void fb_draw_char(char c);
void fb_draw_string(const char *str);

#endif