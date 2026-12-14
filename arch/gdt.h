#ifndef ASTER_GDT_H
#define ASTER_GDT_H

#include <types.h>

/* GDT 段选择子 */
#define GDT_KERNEL_CODE 0x08
#define GDT_KERNEL_DATA 0x10
#define GDT_USER_CODE   0x1B
#define GDT_USER_DATA   0x23
#define GDT_TSS         0x28   /* 条目5：TSS 描述符 */

void gdt_init(void);

/* 汇编桥接：lgdt + 刷新段寄存器 */
void gdt_flush(uint32_t gdt_ptr);

#endif
