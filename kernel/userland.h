#ifndef ASTER_USERLAND_H
#define ASTER_USERLAND_H

#include <types.h>
#include <idt.h>

/* 系统调用号（int 0x80，参数走寄存器 eax=调用号, ebx/ecx/edx=参数） */
#define SYS_WRITE  1    /* ebx=字符串地址, ecx=长度 -> eax=写入字节数 */
#define SYS_PUTS   2    /* ebx=以0结尾字符串地址 */
#define SYS_GETPID 3    /* -> eax=pid */
#define SYS_EXIT   4    /* ebx=退出码 */
#define SYS_FORK   5    /* -> eax: 父=子进程pid, 子=0 (Linux 0.11/2.6 fork 语义) */
#define SYS_WAIT   6    /* ebx=pid(-1=任意), ecx=status* -> eax=子进程pid 或 -1 */

/* Linux errno 兼容：EFAULT(14) = "Bad address"，见 man7 write(2)/intro(3) */
#define EFAULT 14

/* 初始化 TSS + int 0x80 门 + 启动用户态测试程序 */
void userland_init(void);

/* 更新 TSS.esp0：Ring3 任务被中断时 CPU 用它切换到该任务自己的内核栈 */
void tss_set_kernel_stack(uint32_t esp0);

/* 用户态进程入口（位于 .user 段，Ring3 执行）；tag 通过用户栈参数传入 */
void user_program(uint32_t tag);

/* 由 isr128 调用 */
void syscall_dispatch(registers_t *regs);

#endif
