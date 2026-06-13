#include "../include/idt.h"

extern void isr0();  extern void isr1();  extern void isr2();  extern void isr3();
extern void isr4();  extern void isr5();  extern void isr6();  extern void isr7();
extern void isr8();  extern void isr9();  extern void isr10(); extern void isr11();
extern void isr12(); extern void isr13(); extern void isr14(); extern void isr15();
extern void isr16(); extern void isr17(); extern void isr18(); extern void isr19();
extern void isr20(); extern void isr21(); extern void isr22(); extern void isr23();
extern void isr24(); extern void isr25(); extern void isr26(); extern void isr27();
extern void isr28(); extern void isr29(); extern void isr30(); extern void isr31();
extern void isr32(); extern void isr33();
// Instantiate the array of 256 entries and the IDT pointer
struct idt_entry idt[IDT_ENTRIES];
struct idt_ptr   idtp;

// This is an external Assembly function we will write next!
extern void idt_load(uint32_t ptr);

// This function easily populates a single entry in the IDT
void idt_set_gate(const uint8_t num, const uint32_t base, const uint16_t sel, const uint8_t flags) {
    // We use bitwise AND to extract the bottom 16 bits of the address
    idt[num].base_low = (base & 0xFFFF);

    // We shift the address right by 16 to extract the top 16 bits
    idt[num].base_high = (base >> 16) & 0xFFFF;

    idt[num].sel     = sel;
    idt[num].always0 = 0;

    // Flags tell the CPU if the interrupt is active and what privilege level can call it
    idt[num].flags   = flags;
}

// Sets up the IDT and loads it into the CPU
void idt_init() {
    idtp.limit = (sizeof(struct idt_entry) * IDT_ENTRIES) - 1;
    idtp.base = (uint32_t)&idt;

    // clear
    for (int i = 0; i < IDT_ENTRIES; i++)
        idt_set_gate(i, 0, 0, 0);


    // change to 0x08 for GDT table!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    idt_set_gate(0, (uint32_t)isr0, 0x10, 0x8E);
    idt_set_gate(1, (uint32_t)isr1, 0x10, 0x8E);
    idt_set_gate(2, (uint32_t)isr2, 0x10, 0x8E);
    idt_set_gate(3, (uint32_t)isr3, 0x10, 0x8E);
    idt_set_gate(4, (uint32_t)isr4, 0x10, 0x8E);
    idt_set_gate(5, (uint32_t)isr5, 0x10, 0x8E);
    idt_set_gate(6, (uint32_t)isr6, 0x10, 0x8E);
    idt_set_gate(7, (uint32_t)isr7, 0x10, 0x8E);
    idt_set_gate(8, (uint32_t)isr8, 0x10, 0x8E);
    idt_set_gate(9, (uint32_t)isr9, 0x10, 0x8E);
    idt_set_gate(10, (uint32_t)isr10, 0x10, 0x8E);
    idt_set_gate(11, (uint32_t)isr11, 0x10, 0x8E);
    idt_set_gate(12, (uint32_t)isr12, 0x10, 0x8E);
    idt_set_gate(13, (uint32_t)isr13, 0x10, 0x8E);
    idt_set_gate(14, (uint32_t)isr14, 0x10, 0x8E);
    idt_set_gate(15, (uint32_t)isr15, 0x10, 0x8E);
    idt_set_gate(16, (uint32_t)isr16, 0x10, 0x8E);
    idt_set_gate(17, (uint32_t)isr17, 0x10, 0x8E);
    idt_set_gate(18, (uint32_t)isr18, 0x10, 0x8E);
    idt_set_gate(19, (uint32_t)isr19, 0x10, 0x8E);
    idt_set_gate(20, (uint32_t)isr20, 0x10, 0x8E);
    idt_set_gate(21, (uint32_t)isr21, 0x10, 0x8E);
    idt_set_gate(22, (uint32_t)isr22, 0x10, 0x8E);
    idt_set_gate(23, (uint32_t)isr23, 0x10, 0x8E);
    idt_set_gate(24, (uint32_t)isr24, 0x10, 0x8E);
    idt_set_gate(25, (uint32_t)isr25, 0x10, 0x8E);
    idt_set_gate(26, (uint32_t)isr26, 0x10, 0x8E);
    idt_set_gate(27, (uint32_t)isr27, 0x10, 0x8E);
    idt_set_gate(28, (uint32_t)isr28, 0x10, 0x8E);
    idt_set_gate(29, (uint32_t)isr29, 0x10, 0x8E);
    idt_set_gate(30, (uint32_t)isr30, 0x10, 0x8E);
    idt_set_gate(31, (uint32_t)isr31, 0x10, 0x8E);
    idt_set_gate(32, (uint32_t)isr33, 0x10, 0x8E);
    idt_set_gate(33, (uint32_t)isr33, 0x10, 0x8E);

    idt_load((uint32_t)&idtp);
}