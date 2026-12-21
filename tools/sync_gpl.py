#!/usr/bin/env python3
"""把 MIT 版本次新增/修改的文件同步到 GPL 版，并加 GPL-2.0 文件头。
约定：GPL 版 = GPL 头 + MIT 版原文（剥头后字节一致）。"""
import os
import shutil

MIT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GPL = r"D:\Projects\aster-kernel-gpl"

GPL_C = """/* Aster Kernel (GPL Edition)
 * Copyright (C) 2026 Aster Kernel contributors
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; version 2 of the License.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see <https://www.gnu.org/licenses/>.
 */

"""

GPL_HASH = """# Aster Kernel (GPL Edition)
# Copyright (C) 2026 Aster Kernel contributors
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; version 2 of the License.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, see <https://www.gnu.org/licenses/>.

"""

# 本次改动的文件
FILES = [
    "drivers/ata.h", "drivers/ata.c",
    "fs/fat12.h", "fs/fat12.c", "fs/elf32.h", "fs/elf32.c",
    "include/string.h", "include/memory.h",
    "kernel/kernel.c", "kernel/memory.c",
    "boot/boot_high.S", "linker_high.ld",
    "tools/make_image.py", "tools/elf_user.c", "tools/elf_user.ld",
    "build-llvm.ps1", "Makefile",
    # v0.8.0 进程管理（fork/wait/exit）
    "arch/user.S", "kernel/sched.c", "kernel/sched.h",
    "kernel/userland.c", "kernel/userland.h",
    # kernel.c 也纳入同步：此前漏在列表外，banner 之类的改动要手工搬，
    # 容易两边不一致（本次就把 v0.1.0 -> v0.9.0 的 banner 改动漏掉了）
    "kernel/kernel.c",
    # v0.9.0 交互式 Shell + 键盘 IRQ1 修复 + 文档
    "drivers/keyboard.c", "drivers/keyboard.h",
    "kernel/shell.c", "kernel/shell.h",
    "README.md", "README.en.md",
    "docs/ARCHITECTURE.md", "docs/ROADMAP.md", "docs/LINUX-REFERENCES.md",
    "tools/verify_shell.py", "tools/regress_check.py",
]

C_EXTS = (".c", ".h", ".S")


def main():
    for rel in FILES:
        src = os.path.join(MIT, rel)
        dst = os.path.join(GPL, rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        # utf-8-sig 读取：剥掉 MIT 源文件开头可能存在的 UTF-8 BOM（如 build-llvm.ps1），
        # 否则 BOM 会作为 U+FEFF 落进 GPL 正文中间，导致 PowerShell 5.1 按 GBK 解析报错。
        with open(src, 'r', encoding='utf-8-sig') as f:
            data = f.read()
        ext = os.path.splitext(rel)[1]
        header = GPL_C if ext in C_EXTS else GPL_HASH
        # .ps1 需 UTF-8 BOM 才能在 PowerShell 5.1 下正确解析中文；BOM 由 utf-8-sig
        # 写在文件最前面（GPL 头之前）。其余文件保持普通 UTF-8，避免编译器受 BOM 干扰。
        out_enc = 'utf-8-sig' if ext == '.ps1' else 'utf-8'
        with open(dst, 'w', encoding=out_enc, newline='') as f:
            f.write(header + data)
        print("synced", rel)


if __name__ == '__main__':
    main()
