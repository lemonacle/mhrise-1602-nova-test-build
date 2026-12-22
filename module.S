.section .text.start,"ax"
.global module_start
.hidden module_start
module_start:
    ret
    .word module_header - module_start
    .quad 0
module_header:
    .ascii "MOD0"
    .word _DYNAMIC - module_header
    .word __bss_start__ - module_header
    .word __bss_end__ - module_header
    .word 0
    .word 0
    .word 0

.section .text.svc,"ax"
.global mod_query
.hidden mod_query
mod_query:
    mov x2, x1
    mov x1, xzr
    svc #0x06
    ret

.global mod_info
.hidden mod_info
mod_info:
    mov w1, w0
    mov x0, xzr
    mov w2, #0xffff8001
    mov x3, xzr
    svc #0x29
    cmp w0, #0
    csel x0, x1, xzr, eq
    ret

.global mod_map
.hidden mod_map
mod_map:
    svc #0x74
    ret

.global mod_unmap
.hidden mod_unmap
mod_unmap:
    svc #0x75
    ret

.global mod_log
.hidden mod_log
mod_log:
    svc #0x27
    ret

.section .rodata.module_name,"a"
.balign 8
    .word 0
    .word 10
    .asciz "Nova 4x3"
.section .rodata.hook_marker,"a"
    .asciz "exlaunch-compatible Peanuts Native layout module"
