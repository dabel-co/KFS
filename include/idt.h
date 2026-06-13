#ifndef IDT_H
#define IDT_H

#include <stdint.h>

// A struct describing a single Interrupt Gate
struct idt_entry {
    uint16_t base_low;      // The lower 16 bits of the ISR's memory address
    uint16_t sel;           // The GDT Segment Selector (Usually 0x08 for Kernel Code)
    uint8_t  always0;       // The CPU requires this byte to be exactly 0
    uint8_t  flags;         // Flags: Present bit, Privilege level, and Gate type
    uint16_t base_high;     // The upper 16 bits of the ISR's memory address
} __attribute__((packed));

// A struct describing the pointer to the entire IDT
// This is exactly what we will hand to the CPU's `lidt` instruction
struct idt_ptr {
    uint16_t limit;         // The size of the IDT array minus 1
    uint32_t base;          // The memory address of the first element in our IDT array
} __attribute__((packed));

// The CPU supports exactly 256 interrupts
#define IDT_ENTRIES 256

// Public functions
void idt_init(void);
void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags);

#endif