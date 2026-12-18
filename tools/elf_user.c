/* Aster Kernel - ELF exec 演示用户程序
 * 编译为静态 ELF32，链接到 0x08048000（与内核 ELF 加载区一致）。
 * 只用 int 0x80 系统调用，不依赖 libc。 */
#define SYS_PUTS 2
#define SYS_EXIT 4

/* 入口：打印一句话然后退出 */
void _start(void)
{
    const char *msg = "Hello from an ELF loaded off disk!\n";

    __asm__ volatile (
        "int $0x80"
        :
        : "a"(SYS_PUTS), "b"(msg)
        : "memory"
    );

    __asm__ volatile (
        "int $0x80"
        :
        : "a"(SYS_EXIT), "b"(0)
        : "memory"
    );

    for (;;) { __asm__ volatile ("hlt"); }
}
