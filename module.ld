OUTPUT_FORMAT("elf64-littleaarch64")
OUTPUT_ARCH(aarch64)
ENTRY(module_start)

PHDRS
{
    text PT_LOAD FLAGS(5);
    ro PT_LOAD FLAGS(4);
    data PT_LOAD FLAGS(6);
    dyn PT_DYNAMIC FLAGS(6);
}

SECTIONS
{
    . = 0;
    .text : {
        KEEP(*(.text.start))
        *(.text .text.*)
    } :text
    . = ALIGN(0x4000);
    .rodata : { *(.rodata .rodata.*) } :ro
    .dynsym : { *(.dynsym) } :ro
    .dynstr : { *(.dynstr) } :ro
    .hash : { *(.hash) } :ro
    .rela.dyn : { *(.rela.dyn) } :ro
    .note.gnu.build-id : { *(.note.gnu.build-id) } :ro
    . = ALIGN(0x4000);
    .data : { *(.data .data.*) *(.got .got.*) } :data
    .dynamic : { *(.dynamic) } :data :dyn
    .bss (NOLOAD) : {
        HIDDEN(__bss_start__ = .);
        *(.bss .bss.*)
        HIDDEN(__bss_end__ = .);
    } :data
    /DISCARD/ : { *(.comment) *(.note.GNU-stack) *(.eh_frame*) }
}
