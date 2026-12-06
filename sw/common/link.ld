OUTPUT_ARCH(riscv)
ENTRY(_start) /* entry vào label _start trong crt0.S */

MEMORY
{
    RAM (rwx) : ORIGIN = 0x00000000, LENGTH = 32K /* dp_ram 32KB */
}

SECTIONS
{
    .text : {
        *(.text.init)       /* crt0 nằm ở địa chỉ 0 */
        *(.text .text.*)    /* Code trong file .c nằm ở đây! */
    } > RAM

    .rodata : { *(.rodata .rodata.* .srodata .srodata.*) } > RAM

    .data   : { *(.data .data.* .sdata .sdata.*) } > RAM

    .bss    : {
       . = ALIGN(4);        /* 4Byte xóa vùng sw */  
       _bss_start = .;      /* Lấy địa chỉ hiện tại */
       *(.bss .bss.* .sbss .sbss.* COMMON)
       . = ALIGN(4); 
       _bss_end = .;
    } > RAM

    _stack_top = ORIGIN(RAM) + LENGTH(RAM); /* 0x8000 */
}
