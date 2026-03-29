.set IRQ_BASE, 0x20

.section .text

.extern Interrupts_HandleInterrupt

.macro HandleException num
.global Interrupts_HandleException\num\()
Interrupts_HandleException\num\():
    movb $\num, (interruptnumber)
    jmp int_bottom
.endm

.macro HandleInterruptRequest num
.global Interrupts_HandleInterruptRequest\num\()
Interrupts_HandleInterruptRequest\num\():
    movb $\num + IRQ_BASE, (interruptnumber)
    jmp int_bottom
.endm

HandleInterruptRequest 0x00
HandleInterruptRequest 0x01

int_bottom:
    pusha
    pushl %ds
    pushl %es
    pushl %fs
    pushl %gs

    pushl %esp
    push (interruptnumber)
    call Interrupts_HandleInterrupt
    # addl $5, %esp # Not needed
    movl %eax, %esp

    pop %gs
    pop %fs
    pop %es
    pop %ds
    popa

.global Interrupts_IgnoreInterruptRequest
Interrupts_IgnoreInterruptRequest:
    iret

.data
    interruptnumber: .byte 0
