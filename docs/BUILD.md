# 构建与运行指南

## 方式 A：LLVM 快捷构建（本机已验证）

本机如装有 LLVM（clang + lld，已验证 clang 23.1.6），无需下载交叉工具链，直接：

```powershell
powershell -ExecutionPolicy Bypass -File build-llvm.ps1
```

脚本用 `clang -target i686-elf -m32 -ffreestanding -mno-sse -mno-mmx` 编译全部源码，用 `ld.lld -T linker.ld` 链接，输出 `build-llvm/aster-kernel.elf`，并校验 Multiboot 头。加 `-Run` 参数构建后自动启动 QEMU。LLVM 路径写死为 `C:\Program Files\LLVM\bin`，如不同请修改脚本顶部 `$LLVM`。

---

## 方式 B：i686-elf GCC 构建

## 前置条件

### 1. 交叉编译器

内核必须使用 **i686-elf 交叉编译器**，不能用系统自带的 gcc（它面向 Windows/MinGW，无法生成裸机 ELF）。

本项目推荐 `i686-elf-tools` 7.1.0 Win32 预编译版：

- 下载地址：https://github.com/lordmilko/i686-elf-tools/releases/tag/7.1.0
- 文件：`i686-elf-tools-windows.zip`
- 解压后应包含 `bin/i686-elf-gcc.exe`、`bin/i686-elf-as.exe`、`bin/i686-elf-ld.exe`

把 zip 解压到 `C:\toolchains\` 后，目录结构应为：

```
C:\toolchains\i686-elf-tools\bin\i686-elf-gcc.exe
```

若解压到其他位置，编译时用 `TOOLCHAIN` 变量指定 bin 目录。

验证工具链：

```bash
C:/toolchains/i686-elf-tools/bin/i686-elf-gcc --version
```

### 2. 构建工具

- `make`（GNU Make for Windows，或从 MSYS2/MinGW 获取）
- 若无 make，可按 Makefile 中的命令手动逐条编译

### 3. QEMU

已验证 QEMU 11.1.0，位于 `C:\Program Files\QEMU\qemu-system-i386.exe`。

## 编译步骤

在项目根目录执行：

```bash
make
```

自定义工具链路径：

```bash
make TOOLCHAIN=D:/toolchains/i686-elf-tools/bin
```

Make 会依次：
1. 用 `i686-elf-as` 汇编 `boot.S`、`gdt.S`、`isr.S`
2. 用 `i686-elf-gcc` 以 `-ffreestanding -m32` 编译各 `.c`
3. 用链接脚本 `linker.ld` 链接成 `aster-kernel.bin`

编译成功标志：生成 `aster-kernel.bin`，无 error。

## 运行

```bash
make run
```

或手动：

```bash
"C:/Program Files/QEMU/qemu-system-i386.exe" -kernel aster-kernel.bin -serial stdio -no-reboot
```

参数说明：
- `-kernel aster-kernel.bin`：QEMU 识别 Multiboot v1 头并直接加载，无需制作 ISO
- `-serial stdio`：把 COM1 串口输出重定向到终端，方便抓取内核日志
- `-no-reboot`：内核 Panic 时停机而非重启，便于观察错误

## 预期输出

屏幕（VGA）显示：

```
  ___    ____  _____ ____ ____
 / _ \  / ___|| ____/ ___/ ___|
| | | | \___ \|  _|| |   \___ \
| |_| |  ___) | |__| |___ ___) |
 \___/  |____/|_____\____|____/

Aster Kernel v0.1.0 - built from scratch
[OK] GDT initialized (4GiB flat segments)
[OK] IDT initialized (256 entries)
[OK] PIC remapped to INT 0x20-0x2F
[MEM] Lower: 639 KB, Upper: 130048 KB
[OK] PIT timer @ 100Hz (IRQ0)
[OK] Keyboard driver ready (IRQ1)

System ready. Type to echo. Time shown top-right.
```

右上角显示 `MM:SS` 计时，键盘按键在屏幕回显。

## 常见问题

**Q：链接报错 `undefined reference`**
A：检查 Makefile 的 SOURCES 是否包含全部 `.c`，且 `-lgcc` 在对象文件之后。

**Q：QEMU 黑屏无输出**
A：确认内核含合法 Multiboot 头（checksum 正确）。可用 `objdump -h aster-kernel.bin` 检查 `.multiboot` 段。

**Q：出现 Kernel Panic 和 Exception 号**
A：对照 `docs/REFERENCES.md` 的异常向量表定位。常见为 Exception 13（GDT 段选择子错误）或 14（分页，当前未启用）。

**Q：Windows 下 make 不可用**
A：可用 Git Bash 或 MSYS2 环境执行，或按 Makefile 命令手动编译。
