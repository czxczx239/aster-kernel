#ifndef ASTER_SERIAL_H
#define ASTER_SERIAL_H

#include <types.h>

/* COM1 串口端口 */
#define SERIAL_COM1_BASE 0x3F8

void serial_init(void);
void serial_putchar(char c);
void serial_write(const char *str);

#endif
