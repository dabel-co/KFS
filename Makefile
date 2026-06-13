NAME      := kernel.bin
ISO_NAME  := kfs.iso
SRCDIR    := src

# Dynamically find all .c files in the src directory
SRCS_C    := $(wildcard $(SRCDIR)/*.c)

# Convert the .c and .asm source lists into .o object lists
OBJS_C    := $(SRCS_C:.c=.o)
OBJ_ASM   := $(SRCDIR)/boot.o $(SRCDIR)/idt_load.o $(SRCDIR)/interrupts.o

# Combine them into one master OBJS list
OBJS      := $(OBJ_ASM) $(OBJS_C)

CC        := gcc
AS        := nasm
LD        := ld

# Added flags to meet project requirements
CFLAGS    := -m32 -ffreestanding -nostdlib -nodefaultlibs -fno-builtin \
             -fno-exceptions -fno-stack-protector -Wall -Wextra -Werror
ASFLAGS   := -f elf32
LDFLAGS   := -m elf_i386 -T $(SRCDIR)/linker.ld

# ------------ default target -------------------------------------------------
all: $(ISO_NAME)

# ------------ build rules ----------------------------------------------------
# Pattern rule for assembly files
$(SRCDIR)/%.o: $(SRCDIR)/%.asm
	$(AS) $(ASFLAGS) $< -o $@

# Pattern rule for C files
$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link the kernel binary
$(NAME): $(OBJS) $(SRCDIR)/linker.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

# Build the GRUB ISO (Line 49 flags takes out stuff we don't need, making the iso under 10Mb)
$(ISO_NAME): $(NAME)
	@echo "=> Building GRUB ISO..."
	@mkdir -p isodir/boot/grub
	@cp $(NAME) isodir/boot/$(NAME)
	@echo 'menuentry "Kernel From Scratch" {' > isodir/boot/grub/grub.cfg
	@echo '    multiboot /boot/$(NAME)' >> isodir/boot/grub/grub.cfg
	@echo '}' >> isodir/boot/grub/grub.cfg
	@grub2-mkrescue -o $(ISO_NAME) isodir -d /usr/lib/grub/i386-pc --locales="" --themes="" --fonts=""
	@rm -rf isodir

# ------------ run ------------------------------------------------------------
run: $(ISO_NAME)
	@echo "=> Booting via QEMU..."
	qemu-system-i386 -cdrom $(ISO_NAME) -monitor stdio -no-reboot -d int

# ------------ housekeeping ---------------------------------------------------
clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME) $(ISO_NAME)
	$(RM) -r isodir

re: fclean all

.PHONY: all clean fclean re run