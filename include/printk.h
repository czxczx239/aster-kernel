#ifndef ASTER_PRINTK_H
#define ASTER_PRINTK_H

#include <types.h>

/* 内核自研格式化输出，同时写到 VGA 与串口，不依赖 libc */
void printk(const char *fmt, ...);
void printk_set_color(uint8_t fg, uint8_t bg);

#endif
