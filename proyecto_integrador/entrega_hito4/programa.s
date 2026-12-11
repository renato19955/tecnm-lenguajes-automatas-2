.section .rodata
.LFMT:
    .string "%d\n"
.text
.globl main
main:
    pushq %rbp
    movq %rsp, %rbp
    movl $1, %eax
    movl %eax, .LV0(%rip)
.LJ1:
    movl .LV0(%rip), %eax
    movl $3, %ecx
    cmpl %ecx, %eax
    setle %al
    movzbl %al, %eax
    movl %eax, .LV1(%rip)
    movl .LV1(%rip), %eax
    testl %eax, %eax
    je .LJ2
    movl $1, %eax
    movl %eax, .LV2(%rip)
.LJ3:
    movl .LV2(%rip), %eax
    movl .LV0(%rip), %ecx
    cmpl %ecx, %eax
    setle %al
    movzbl %al, %eax
    movl %eax, .LV3(%rip)
    movl .LV3(%rip), %eax
    testl %eax, %eax
    je .LJ4
    movl .LV0(%rip), %eax
    movl .LV2(%rip), %ecx
    imull %ecx, %eax
    movl %eax, .LV4(%rip)
    movl .LV4(%rip), %esi
    leaq .LFMT(%rip), %rdi
    xorl %eax, %eax
    call printf@PLT
    movl .LV2(%rip), %eax
    movl $1, %ecx
    addl %ecx, %eax
    movl %eax, .LV5(%rip)
    movl .LV5(%rip), %eax
    movl %eax, .LV2(%rip)
    jmp .LJ3
.LJ4:
    movl .LV0(%rip), %eax
    movl $1, %ecx
    addl %ecx, %eax
    movl %eax, .LV6(%rip)
    movl .LV6(%rip), %eax
    movl %eax, .LV0(%rip)
    jmp .LJ1
.LJ2:
    xorl %eax, %eax
    leave
    ret
.bss
.align 4
.LV0:
    .zero 4
.LV1:
    .zero 4
.LV2:
    .zero 4
.LV3:
    .zero 4
.LV4:
    .zero 4
.LV5:
    .zero 4
.LV6:
    .zero 4
.section .note.GNU-stack,"",@progbits
