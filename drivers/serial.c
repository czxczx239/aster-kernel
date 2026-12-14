#include <serial.h>
#include <io.h>

/* 初始化 COM1：波特率 38400，8N1，无 FIFO
 * 分频值 = 115200 / 38400 = 3 */
void serial_init(void)
{
    outb(SERIAL_COM1_BASE + 1, 0x00);  /* 关闭中断 */
    outb(SERIAL_COM1_BASE + 3, 0x80);  /* 置 DLAB，设置波特率 */
    outb(SERIAL_COM1_BASE + 0, 0x03);  /* 分频低字节 */
    outb(SERIAL_COM1_BASE + 1, 0x00);  /* 分频高字节 */
    outb(SERIAL_COM1_BASE + 3, 0x03);  /* 8 位数据，1 停止位，无校验 */
    outb(SERIAL_COM1_BASE + 2, 0xC7);  /* 启用 FIFO，清空 */
    outb(SERIAL_COM1_BASE + 4, 0x0B);  /* DTR/RTS 就绪 */
}

/* 等待发送保持寄存器为空 (THR empty, bit 5) */
static int serial_transmit_empty(void)
{
    return inb(SERIAL_COM1_BASE + 5) & 0x20;
}

void serial_putchar(char c)
{
    while (!serial_transmit_empty()) { }
    outb(SERIAL_COM1_BASE, (uint8_t)c);
}

void serial_write(const char *str)
{
    while (*str) {
        serial_putchar(*str++);
    }
}
