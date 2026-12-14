#include <keyboard.h>
#include <idt.h>
#include <io.h>
#include <printk.h>
#include <types.h>

/* 键盘扫描码集 1：按下为 0x00-0x7F，松开为 0x80-0xFF */
static const char scancode_ascii[128] = {
    0,   0,  '1', '2', '3', '4', '5', '6',
   '7', '8', '9', '0', '-', '=', '\b','\t',
   'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
   'o', 'p', '[', ']', '\n', 0,  'a', 's',
   'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',
   '\'', 0,  '`', 0,  '\\','z', 'x', 'c',
   'v', 'b', 'n', 'm', ',', '.', '/', 0,
   '*', 0,  ' ', 0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0,
   0,   0,  0,  0,  0,  0,  0,  0
};

static void keyboard_handler(registers_t *regs)
{
    (void)regs;
    uint8_t scancode = inb(KEYBOARD_DATA_PORT);

    /* 只处理按键按下（最高位为 0）且为可打印/功能字符 */
    if (!(scancode & 0x80)) {
        char c = scancode_ascii[scancode & 0x7F];
        if (c) {
            printk("%c", c);
        }
    }
}

void keyboard_init(void)
{
    irq_register_handler(1, keyboard_handler);
}
