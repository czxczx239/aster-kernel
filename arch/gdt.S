/* GDT 加载桥接：gdt_flush(gdt_ptr)
 * gdt_ptr 指向 6 字节 GDTR（2 字节 limit + 4 字节 base） */
.section .text
.global gdt_flush
.type gdt_flush, @function
gdt_flush:
    mov 4(%esp), %eax       /* 取参数 gdt_ptr */
    lgdt (%eax)

    /* 刷新数据段寄存器：0x10 = GDT_KERNEL_DATA */
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss

    /* 远跳转刷新 CS：0x08 = GDT_KERNEL_CODE */
    ljmp $0x08, $flush_cs
flush_cs:
    ret

.size gdt_flush, . - gdt_flush
