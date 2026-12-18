# Aster Kernel - 构建系统
# 使用 i686-elf 交叉编译器，freestanding 环境，不链接标准库

TOOLCHAIN ?= C:/toolchains/i686-elf-tools/bin
CC      := $(TOOLCHAIN)/i686-elf-gcc
AS      := $(TOOLCHAIN)/i686-elf-as
LD      := $(TOOLCHAIN)/i686-elf-ld

CFLAGS  := -ffreestanding -fno-builtin -fno-stack-protector -m32 \
           -fno-pic -fno-pie -mno-sse -mno-mmx \
           -Wall -Wextra -O2 -Iinclude -Idrivers -Ikernel -Iarch -Ilib -Ifs
ASFLAGS :=
LDFLAGS := -T linker.ld -ffreestanding -nostdlib -lgcc -z max-page-size=0x1000

SOURCES := boot/boot.S arch/gdt.S arch/isr.S \
           kernel/kernel.c kernel/printk.c kernel/exception.c \
           drivers/vga.c drivers/serial.c drivers/keyboard.c \
           arch/gdt.c arch/idt.c arch/pic.c arch/pit.c

OBJECTS := $(SOURCES:.c=.o)
OBJECTS := $(OBJECTS:.S=.o)

KERNEL  := aster-kernel.bin

.PHONY: all clean run iso

all: $(KERNEL)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(AS) $(ASFLAGS) $< -o $@

$(KERNEL): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $(OBJECTS)

# 用 QEMU 直接加载 Multiboot 内核（-kernel 支持 multiboot v1）
run: $(KERNEL)
	"C:/Program Files/QEMU/qemu-system-i386.exe" -kernel $(KERNEL) -serial stdio -no-reboot

clean:
	rm -f $(OBJECTS) $(KERNEL)
