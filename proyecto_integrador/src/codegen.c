#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "interno.h"

static char asm_names[8192][256];
static unsigned asm_count;


static unsigned asm_slot(const char *name) {
    for (unsigned i = 0; i < asm_count; i++)
        if (!strcmp(asm_names[i], name))
            return i;

    if (asm_count >= 8192)
        exit(EXIT_FAILURE);

    snprintf(asm_names[asm_count], 256, "%s", name);
    return asm_count++;
}

static void asm_load(const char *value, const char *reg) {
    char *end;
    long n = strtol(value, &end, 10);

    if (*value && !*end)
        printf("    movl $%ld, %s\n", n, reg);
    else
        printf("    movl .LV%u(%%rip), %s\n",
               asm_slot(value), reg);
}

void asm_generate(const TacInstr *tac_ir, size_t tac_n) {
    asm_count = 0;

    puts(".section .rodata");
    puts(".LFMT:");
    puts("    .string \"%d\\n\"");
    puts(".text");
    puts(".globl main");
    puts("main:");
    puts("    pushq %rbp");
    puts("    movq %rsp, %rbp");

    for (size_t i = 0; i < tac_n; i++) {
        if (tac_ir[i].eliminado) continue;

        const char *line = tac_ir[i].texto;
        char dst[256], a[256], b[256], op[16];
        unsigned label;
        int label_end = 0;

        if (strncmp(line, "ifFalso ", 8) == 0 &&
            sscanf(line, "ifFalso %255s goto L%u",
                   a, &label) == 2) {
            asm_load(a, "%eax");
            puts("    testl %eax, %eax");
            printf("    je .LJ%u\n", label);
        }
        else if (strncmp(line, "goto ", 5) == 0 &&
                 sscanf(line, "goto L%u", &label) == 1) {
            printf("    jmp .LJ%u\n", label);
        }
        else if (sscanf(line, "L%u:%n", &label, &label_end) == 1
                 && label_end > 0) {
            printf(".LJ%u:\n", label);
        }
        else if (strncmp(line, "print ", 6) == 0 &&
                 sscanf(line, "print %255s", a) == 1) {
            asm_load(a, "%esi");
            puts("    leaq .LFMT(%rip), %rdi");
            puts("    xorl %eax, %eax");
            puts("    call printf@PLT");
        }
        else if (sscanf(line, "%255s = %255s %15s %255s",
                        dst, a, op, b) == 4) {
            asm_load(a, "%eax");
            asm_load(b, "%ecx");

            if (!strcmp(op, "+"))
                puts("    addl %ecx, %eax");
            else if (!strcmp(op, "-"))
                puts("    subl %ecx, %eax");
            else if (!strcmp(op, "*"))
                puts("    imull %ecx, %eax");
            else if (!strcmp(op, "/")) {
                puts("    cltd");
                puts("    idivl %ecx");
            }
            else {
                const char *cc = NULL;

                if (!strcmp(op, "<")) cc = "l";
                else if (!strcmp(op, ">")) cc = "g";
                else if (!strcmp(op, "<=")) cc = "le";
                else if (!strcmp(op, ">=")) cc = "ge";
                else if (!strcmp(op, "==")) cc = "e";
                else if (!strcmp(op, "!=")) cc = "ne";

                if (!cc) exit(EXIT_FAILURE);

                puts("    cmpl %ecx, %eax");
                printf("    set%s %%al\n", cc);
                puts("    movzbl %al, %eax");
            }

            printf("    movl %%eax, .LV%u(%%rip)\n",
                   asm_slot(dst));
        }
        else if (sscanf(line, "%255s = %255s", dst, a) == 2) {
            if (a[0] == '-' &&
                !isdigit((unsigned char)a[1])) {
                asm_load(a + 1, "%eax");
                puts("    negl %eax");
            } else {
                asm_load(a, "%eax");
            }

            printf("    movl %%eax, .LV%u(%%rip)\n",
                   asm_slot(dst));
        }
        else {
            fprintf(stderr, "TAC no reconocido: %s", line);
            exit(EXIT_FAILURE);
        }
    }

    puts("    xorl %eax, %eax");
    puts("    leave");
    puts("    ret");

    puts(".bss");
    puts(".align 4");

    for (unsigned i = 0; i < asm_count; i++) {
        printf(".LV%u:\n", i);
        puts("    .zero 4");
    }

    puts(".section .note.GNU-stack,\"\",@progbits");
}
