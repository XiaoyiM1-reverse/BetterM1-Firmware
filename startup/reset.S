.syntax unified
.arm
.section .vectors, "ax", %progbits
.global _start
_start:
    b reset
    .rept 7
    b halt
    .endr

.section .text.reset, "ax", %progbits
reset:
    msr cpsr_c, #0xd3
    ldr sp, =__stack_top
    ldr r0, =__bss_start
    ldr r1, =__bss_end
    mov r2, #0
1:  cmp r0, r1
    strlo r2, [r0], #4
    blo 1b
    bl main
halt:
    b halt
