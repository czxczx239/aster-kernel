# 技术规范来源与精确数值

本文件记录 Aster Kernel 使用的所有关键技术数值，以及查证来源。所有数值均来自公开规范文档，不依赖记忆或猜测。

> 查证日期：2026-12-14
> 主要来源：OSDev Wiki（https://wiki.osdev.org）

## 1. Multiboot v1

来源：https://wiki.osdev.org/Multiboot

| 项目 | 数值 | 说明 |
|------|------|------|
| 内核头 magic | `0x1BADB002` | 写入内核前 8KB |
| 引导器回传 magic | `0x2BADB002` | GRUB 置于 EAX |
| checksum | `-(magic + flags)` | 三字段之和为 0 |

multiboot_info 关键字段：

| 字段 | 含义 |
|------|------|
| `flags` bit0 | `mem_lower`/`mem_upper` 有效 |
| `flags` bit6 | 内存映射有效 |
| `mem_lower` | 640KB 以下内存（KB） |
| `mem_upper` | 1MB 以上内存（KB） |

## 2. GDT（全局描述符表）

来源：https://wiki.osdev.org/Global_Descriptor_Table

- 每条目 8 字节，第 0 项必须为 null
- GDTR limit = 表字节数 − 1
- Access byte：`0x9A` = 内核代码段（P=1, DPL=0, S=1, E=1, RW=1）
- Access byte：`0x92` = 内核数据段（P=1, DPL=0, S=1, E=0, RW=1）
- Granularity `0xCF` = 4K 粒度 + 32 位 + limit 高 4 位 0xF → 覆盖 4 GiB
- 用户段 DPL=3：代码 `0xFA`，数据 `0xF2`

## 3. IDT（中断描述符表）

来源：https://wiki.osdev.org/Interrupt_Descriptor_Table

- 门描述符 8 字节：offset_low16 | selector16 | reserved8 | type_attr8 | offset_high16
- 中断门 type_attr = `0x8E`（P=1, DPL=0, GateType=1110 = 32 位中断门）
- 共 256 项，IDTR limit = 256×8 − 1
- 异常向量 0–31 由 CPU 保留

## 4. 8259 PIC

来源：https://wiki.osdev.org/8259_PIC

| 端口 | 用途 |
|------|------|
| `0x20` / `0x21` | 主 PIC 命令 / 数据 |
| `0xA0` / `0xA1` | 从 PIC 命令 / 数据 |

Remap 到 `0x20`/`0x28` 的完整字节序列：

```
outb(0x20, 0x11); outb(0xA0, 0x11);   // ICW1: INIT|ICW4
outb(0x21, 0x20); outb(0xA1, 0x28);   // ICW2: 向量偏移
outb(0x21, 0x04); outb(0xA1, 0x02);   // ICW3: 级联 IRQ2
outb(0x21, 0x01); outb(0xA1, 0x01);   // ICW4: 8086 模式
outb(0x21, 0x00); outb(0xA1, 0x00);   // 取消屏蔽
```

EOI = `0x20`：来自从片（IRQ≥8）需先发从片再发主片。

## 5. VGA 文本模式

来源：https://wiki.osdev.org/Text_mode 与 https://wiki.osdev.org/Text_Mode_Cursor

- 帧缓冲物理地址 `0xB8000`，80×25，每字符 2 字节（ASCII + 属性）
- 属性字节：低 4 位前景色，高 4 位背景色，默认 `0x0F`（黑底浅灰字）
- 颜色：0 黑、2 绿、7 浅灰、10 亮绿、15 白
- 光标端口：索引 `0x3D4`，数据 `0x3D5`；位置 = y×80 + x，分低/高字节写入索引 0x0F/0x0E

## 6. PIT 定时器

- 输入时钟 `1193180 Hz`，通道 0 模式 3（方波）
- 命令端口 `0x43`，数据端口 `0x40`，`0x36` = ch0|LOB/HIB|mode3|binary
- 分频值 = 1193180 / 目标频率

## 7. 交叉编译器

来源：https://github.com/lordmilko/i686-elf-tools/releases/tag/7.1.0

- 本项目使用 7.1.0 稳定版（经测试的原始发布），Win32 预编译包
- 编译参数：`-ffreestanding -fno-builtin -fno-stack-protector -m32`
- 链接参数：`-nostdlib -lgcc -T linker.ld -z max-page-size=0x1000`

---

## 8. 栈布局（重要实践）

栈在 x86 上**向低地址增长**。链接脚本中必须把 `_stack_top` 放在所有 `.bss` 数据之后，并在其下方预留足够空间：

```
.bss : ALIGN(4K)
{
    *(COMMON)
    *(.bss .bss.*)
    _kernel_end = .;
    . += 16384;          /* 预留栈空间 */
    _stack_top = .;      /* 栈顶在最高处 */
}
```

**踩坑记录**：若把 `_stack_top` 放在 `.bss` 数据之前（栈顶紧贴数据），栈向低地址增长会覆盖 GDT/IDT 等已初始化数据，引发 `Exception 6 (#UD)` 等诡异故障。本内核 v0.1.0 开发时曾遇到此问题，已按上述方式修正。

**另**：用 clang 编译时需加 `-mno-sse -mno-mmx`，否则编译器可能生成 `movaps`（要求 16 字节对齐的 SSE 指令）优化结构体拷贝，内核态未启用 SSE 时会触发 `Exception 13 (#GP)`。

---

**说明**：以上数值均已逐项对照 OSDev Wiki 原文核实。若文档中数值与该 Wiki 冲突，以 Wiki 最新规范为准并更新本文件。
