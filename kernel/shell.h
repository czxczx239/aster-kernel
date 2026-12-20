#ifndef ASTER_SHELL_H
#define ASTER_SHELL_H

/* 交互式内核 Shell：从键盘读命令，走 printk 输出到 VGA + 串口。
 * 由 -Shell 构建开关启用，进入后不返回（独占主循环）。 */
void shell_run(void);

#endif
