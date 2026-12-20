#ifndef ASTER_KEYBOARD_H
#define ASTER_KEYBOARD_H

#include <types.h>

#define KEYBOARD_DATA_PORT 0x60

void keyboard_init(void);

/* 非阻塞读一个按键字符。返回 1=读到（*out 为 ASCII），0=缓冲空。 */
int keyboard_getc(char *out);

#endif
