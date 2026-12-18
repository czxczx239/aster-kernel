/* ELF 演示用户程序链接脚本：把一切放进 0x08048000 起的一页 */
ENTRY(_start)
OUTPUT_FORMAT(elf32-i386)
SECTIONS
{
    . = 0x08048000;
    .text :
    {
        *(.text .text.*)
        *(.rodata .rodata.*)
        *(.data .data.*)
        *(.bss .bss.*)
        *(COMMON)
    }
    /DISCARD/ : { *(.comment) *(.note .note.*) *(.eh_frame) }
}
