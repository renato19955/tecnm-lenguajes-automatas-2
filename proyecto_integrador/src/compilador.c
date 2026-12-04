#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "compilador.h"

typedef struct { char text[256]; int line, col; int kind; } Token;
enum { TK_EOF, TK_KW, TK_ID, TK_NUM, TK_OP, TK_DELIM, TK_BAD };
static Token *ts;
static size_t nt, cap, pos;
static int failed;
static int line_no = 1, col_no = 1;
static char *source;
static const char *filename;

static void add(int kind, const char *start, size_t len, int line, int col) {
    if (nt == cap) {
        size_t nc = cap ? cap * 2 : 64;
        Token *p = realloc(ts, nc * sizeof *ts);
        if (!p) { fputs("sin memoria\n", stderr); exit(2); }
        ts = p;
        cap = nc;
    }
    Token *t = &ts[nt++];
    if (len >= sizeof t->text) len = sizeof t->text - 1;
    memcpy(t->text, start, len);
    t->text[len] = 0;
    t->kind = kind;
    t->line = line;
    t->col = col;
}

static int kw(const char *s) {
    return !strcmp(s, "int") || !strcmp(s, "if") ||
           !strcmp(s, "else") || !strcmp(s, "while") ||
           !strcmp(s, "print");
}

static void tokenize(void) {
    const char *p = source;
    while (*p) {
        if (*p == '\r') { p++; continue; }
        if (*p == '\n') { p++; line_no++; col_no = 1; continue; }
        if (isspace((unsigned char)*p)) { p++; col_no++; continue; }
        if (p[0] == '/' && p[1] == '/') {
            while (*p && *p != '\n') { p++; col_no++; }
            continue;
        }
        int l = line_no, c = col_no;
        const char *start = p;
        int kind;
        if (isalpha((unsigned char)*p) || *p == '_') {
            do { p++; col_no++; }
            while (isalnum((unsigned char)*p) || *p == '_');
            char tmp[256];
            size_t n = (size_t)(p - start);
            if (n > 255) n = 255;
            memcpy(tmp, start, n);
            tmp[n] = 0;
            kind = kw(tmp) ? TK_KW : TK_ID;
        } else if (isdigit((unsigned char)*p)) {
            do { p++; col_no++; } while (isdigit((unsigned char)*p));
            kind = TK_NUM;
        } else if (strchr("+-*/=<>!", *p)) {
            kind = TK_OP;
            char first = *p++;
            col_no++;
            if (*p == '=' && strchr("=<>!", first)) { p++; col_no++; }
            else if (first == '!') kind = TK_BAD;
        } else if (strchr("(){};", *p)) {
            p++; col_no++; kind = TK_DELIM;
        } else {
            p++; col_no++; kind = TK_BAD;
        }
        add(kind, start, (size_t)(p - start), l, c);
    }
    add(TK_EOF, "", 0, line_no, col_no);
}

static const char *kindname(int k) {
    switch (k) {
        case TK_KW: return "KW";
        case TK_ID: return "ID";
        case TK_NUM: return "NUM";
        case TK_OP: return "OP";
        case TK_DELIM: return "DELIM";
        case TK_BAD: return "INVALID";
        default: return "EOF";
    }
}

static Token *cur(void) { return &ts[pos < nt ? pos : nt - 1]; }
static int is(const char *s) { return strcmp(cur()->text, s) == 0; }
static int take(const char *s) { if (is(s)) { pos++; return 1; } return 0; }

/* Diagnosticos con linea y columna, sin anteponer la ruta. */
static void error_at(const Token *t, const char *codigo, const char *mensaje) {
    printf("%s:%d:%d: error %s: %s\n", filename, t->line, t->col, codigo, mensaje);
    failed = 1;
}

static void synerr(const char *msg) { error_at(cur(), "S01", msg); }
static int expect(const char *s) {
    if (take(s)) return 1;
    synerr("token inesperado");
    return 0;
}

static char *fmt(const char *pattern, ...) {
    va_list ap;
    va_start(ap, pattern);
    va_list cp;
    va_copy(cp, ap);
    int n = vsnprintf(NULL, 0, pattern, cp);
    va_end(cp);
    if (n < 0) { va_end(ap); exit(2); }
    char *out = malloc((size_t)n + 1);
    if (!out) { va_end(ap); exit(2); }
    vsnprintf(out, (size_t)n + 1, pattern, ap);
    va_end(ap);
    return out;
}

static char *expr(void);
static char *primary(void) {
    Token *t = cur();
    if (t->kind == TK_NUM) { pos++; return fmt("(num %s)", t->text); }
    if (t->kind == TK_ID) { pos++; return fmt("(var %s)", t->text); }
    if (take("(")) {
        char *x = expr();
        if (!x) return NULL;
        if (!expect(")")) { free(x); return NULL; }
        return x;
    }
    synerr("se esperaba una expresion");
    return NULL;
}
static char *unary(void) {
    if (take("-")) {
        char *x = unary();
        if (!x) return NULL;
        char *r = fmt("(- %s)", x);
        free(x);
        return r;
    }
    return primary();
}
static char *mul(void) {
    char *a = unary();
    if (!a) return NULL;
    while (is("*") || is("/")) {
        char op[4]; strcpy(op, cur()->text); pos++;
        char *b = unary();
        if (!b) { free(a); return NULL; }
        char *r = fmt("(%s %s %s)", op, a, b);
        free(a); free(b); a = r;
    }
    return a;
}
static char *sum(void) {
    char *a = mul();
    if (!a) return NULL;
    while (is("+") || is("-")) {
        char op[4]; strcpy(op, cur()->text); pos++;
        char *b = mul();
        if (!b) { free(a); return NULL; }
        char *r = fmt("(%s %s %s)", op, a, b);
        free(a); free(b); a = r;
    }
    return a;
}
static char *compare(void) {
    char *a = sum();
    if (!a) return NULL;
    while (is("<") || is(">") || is("<=") || is(">=") ||
           is("==") || is("!=")) {
        char op[4]; strcpy(op, cur()->text); pos++;
        char *b = sum();
        if (!b) { free(a); return NULL; }
        char *r = fmt("(%s %s %s)", op, a, b);
        free(a); free(b); a = r;
    }
    return a;
}
static char *expr(void) { return compare(); }

static char *statement(void);
static char *block(void) {
    if (!expect("{")) return NULL;
    char *all = fmt("(bloque");
    while (!failed && !is("}") && cur()->kind != TK_EOF) {
        char *s = statement();
        if (!s) { free(all); return NULL; }
        char *next = fmt("%s %s", all, s);
        free(all); free(s); all = next;
    }
    if (!expect("}")) { free(all); return NULL; }
    char *result = fmt("%s)", all);
    free(all);
    return result;
}
static char *statement(void) {
    if (take("int")) {
        if (cur()->kind != TK_ID) { synerr("se esperaba identificador"); return NULL; }
        char name[256]; strcpy(name, cur()->text); pos++;
        if (take("=")) {
            char *x = expr();
            if (!x) return NULL;
            if (!expect(";")) { free(x); return NULL; }
            char *r = fmt("(declarar %s %s)", name, x);
            free(x);
            return r;
        }
        if (!expect(";")) return NULL;
        return fmt("(declarar %s)", name);
    }
    if (cur()->kind == TK_ID) {
        char name[256]; strcpy(name, cur()->text); pos++;
        if (!expect("=")) return NULL;
        char *x = expr();
        if (!x) return NULL;
        if (!expect(";")) { free(x); return NULL; }
        char *r = fmt("(asignar %s %s)", name, x);
        free(x);
        return r;
    }
    if (take("print")) {
        if (!expect("(")) return NULL;
        char *x = expr();
        if (!x) return NULL;
        if (!expect(")") || !expect(";")) { free(x); return NULL; }
        char *r = fmt("(print %s)", x);
        free(x);
        return r;
    }
    if (take("while")) {
        if (!expect("(")) return NULL;
        char *x = expr();
        if (!x) return NULL;
        if (!expect(")")) { free(x); return NULL; }
        char *b = statement();
        if (!b) { free(x); return NULL; }
        char *r = fmt("(while %s %s)", x, b);
        free(x); free(b);
        return r;
    }
    if (take("if")) {
        if (!expect("(")) return NULL;
        char *x = expr();
        if (!x) return NULL;
        if (!expect(")")) { free(x); return NULL; }
        char *a = statement();
        if (!a) { free(x); return NULL; }
        char *b = take("else") ? statement() : NULL;
        if (failed) { free(x); free(a); free(b); return NULL; }
        char *r = b ? fmt("(if %s %s %s)", x, a, b)
                    : fmt("(if %s %s)", x, a);
        free(x); free(a); free(b);
        return r;
    }
    if (is("{")) return block();
    synerr("sentencia invalida");
    return NULL;
}
static char *program(void) {
    char *all = fmt("(programa");
    while (!failed && cur()->kind != TK_EOF) {
        char *s = statement();
        if (!s) { free(all); return NULL; }
        char *next = fmt("%s %s", all, s);
        free(all); free(s); all = next;
    }
    char *r = fmt("%s)", all);
    free(all);
    return r;
}


typedef struct {
    char name[256];
    int value;
    int initialized;
    int depth;
} Symbol;

static Symbol symbols[4096];
static int ns, scope, steps;

static int lookup(const char *name) {
    for (int i = ns - 1; i >= 0; i--)
        if (!strcmp(symbols[i].name, name))
            return i;
    return -1;
}

static int eval_expr(int active);

static int eval_primary(int active) {
    Token *t = cur();

    if (take("(")) {
        int v = eval_expr(active);
        expect(")");
        return v;
    }

    if (t->kind == TK_NUM) {
        pos++;
        return atoi(t->text);
    }

    if (t->kind == TK_ID) {
        pos++;
        if (!active) return 0;
        int i = lookup(t->text);

        if (i < 0) {
            error_at(t, "E01", "variable no declarada");
            return 0;
        }

        if (!symbols[i].initialized) {
            error_at(t, "E01", "variable sin inicializar");
            return 0;
        }
        return symbols[i].value;
    }

    synerr("expresion invalida");
    return 0;
}

static int eval_unary(int active) {
    if (take("-"))
        return -eval_unary(active);
    return eval_primary(active);
}

static int eval_mul(int active) {
    int a = eval_unary(active);

    while (is("*") || is("/")) {
        Token *op = cur();
        pos++;
        int b = eval_unary(active);

        if (!active) continue;

        if (op->text[0] == '*') {
            a *= b;
        } else if (b == 0) {
            error_at(op, "E04", "division entre cero");
            a = 0;
        } else {
            a /= b;
        }
    }

    return a;
}

static int eval_sum(int active) {
    int a = eval_mul(active);

    while (is("+") || is("-")) {
        int plus = take("+");
        if (!plus) pos++;
        int b = eval_mul(active);
        if (active)
            a = plus ? a + b : a - b;
    }

    return a;
}

static int eval_expr(int active) {
    int a = eval_sum(active);

    while (is("<") || is(">") || is("<=") ||
           is(">=") || is("==") || is("!=")) {

        Token *op = cur();
        pos++;
        int b = eval_sum(active);

        if (!active) continue;

        if (!strcmp(op->text, "<")) a = a < b;
        else if (!strcmp(op->text, ">")) a = a > b;
        else if (!strcmp(op->text, "<=")) a = a <= b;
        else if (!strcmp(op->text, ">=")) a = a >= b;
        else if (!strcmp(op->text, "==")) a = a == b;
        else a = a != b;
    }

    return a;
}

static void execute_stmt(int active, int output) {
    if (++steps > 1000000) {
        synerr("limite de ejecucion");
        return;
    }

    if (take("{")) {
        int previous = ns;
        scope++;

        while (!is("}") && cur()->kind != TK_EOF) {
            size_t old = pos;
            execute_stmt(active, output);
            if (pos == old) break;
        }

        expect("}");
        ns = previous;
        scope--;
        return;
    }

    if (take("int")) {
        Token *t = cur();
        pos++;

        int value = 0;
        int initialized = take("=");
        if (initialized)
            value = eval_expr(active);

        expect(";");

        if (!active) return;

        int i = lookup(t->text);

        if (i >= 0 && symbols[i].depth == scope) {
            error_at(t, "E02", "redeclaracion");
            return;
        }

        if (ns >= 4096) {
            synerr("tabla de simbolos llena");
            return;
        }

        strcpy(symbols[ns].name, t->text);
        symbols[ns].value = value;
        symbols[ns].initialized = initialized;
        symbols[ns].depth = scope;
        ns++;
        return;
    }

    if (take("print")) {
        expect("(");
        int v = eval_expr(active);
        expect(")");
        expect(";");

        if (active && output && !failed)
            printf("%d\n", v);

        return;
    }

    if (take("if")) {
        expect("(");
        int cond = eval_expr(active);
        expect(")");

        execute_stmt(active && cond, output);

        if (take("else"))
            execute_stmt(active && !cond, output);

        return;
    }

    if (take("while")) {
        expect("(");

        size_t condition = pos;
        int cond = eval_expr(active);

        expect(")");

        size_t body = pos;

        execute_stmt(0, output);
        size_t end = pos;

        int iterations = 0;

        while (active && cond && !failed) {
            if (++iterations > 100000) {
                synerr("limite de iteraciones");
                break;
            }

            pos = body;
            execute_stmt(1, output);

            if (failed) break;

            pos = condition;
            cond = eval_expr(1);
            expect(")");
        }

        pos = end;
        return;
    }

    if (cur()->kind == TK_ID) {
        Token *t = cur();
        pos++;
        expect("=");

        int v = eval_expr(active);
        expect(";");

        if (!active) return;

        int i = lookup(t->text);

        if (i < 0)
            error_at(t, "E01", "variable no declarada");
        else {
            symbols[i].value = v;
            symbols[i].initialized = 1;
        }

        return;
    }

    synerr("sentencia invalida");
    if (cur()->kind != TK_EOF) pos++;
}

static void execute_program(int output) {
    pos = 0;
    ns = scope = steps = 0;

    while (cur()->kind != TK_EOF) {
        size_t old = pos;
        execute_stmt(1, output);
        if (pos == old) break;
    }
}



/* Revision semantica independiente de la ejecucion. */

static void semantic_expr(void) {
    int depth = 0;

    while (cur()->kind != TK_EOF) {
        if (is(";") || (is(")") && depth == 0))
            break;

        if (is("(")) depth++;
        else if (is(")")) depth--;

        if (cur()->kind == TK_ID) {
            Token *t = cur();

            if (lookup(t->text) < 0)
                error_at(t, "E01", "variable no declarada");
        }

        pos++;
    }
}

static void semantic_stmt(void) {
    if (take("{")) {
        int previous = ns;
        scope++;

        while (!is("}") && cur()->kind != TK_EOF) {
            size_t old = pos;
            semantic_stmt();
            if (old == pos) break;
        }

        expect("}");
        ns = previous;
        scope--;
        return;
    }

    if (take("int")) {
        Token *t = cur();
        pos++;

        int i = lookup(t->text);
        int duplicate = i >= 0 && symbols[i].depth == scope;

        if (duplicate)
            error_at(t, "E02", "redeclaracion");

        int initialized = take("=");

        if (initialized)
            semantic_expr();

        expect(";");

        if (!duplicate && ns < 4096) {
            strcpy(symbols[ns].name, t->text);
            symbols[ns].depth = scope;
            symbols[ns].initialized = initialized;
            symbols[ns].value = 0;
            ns++;
        }

        return;
    }

    if (take("print")) {
        expect("(");
        semantic_expr();
        expect(")");
        expect(";");
        return;
    }

    if (take("if")) {
        expect("(");
        semantic_expr();
        expect(")");

        semantic_stmt();

        if (take("else"))
            semantic_stmt();

        return;
    }

    if (take("while")) {
        expect("(");
        semantic_expr();
        expect(")");
        semantic_stmt();
        return;
    }

    if (cur()->kind == TK_ID) {
        Token *t = cur();
        pos++;

        if (lookup(t->text) < 0)
            error_at(t, "E01", "variable no declarada");

        expect("=");
        semantic_expr();
        expect(";");
        return;
    }

    if (cur()->kind != TK_EOF)
        pos++;
}

static void semantic_program(void) {
    pos = 0;
    ns = scope = 0;

    while (cur()->kind != TK_EOF) {
        size_t old = pos;
        semantic_stmt();
        if (old == pos) break;
    }
}


/* Almacenamiento y eliminacion de codigo muerto TAC */
#include <stdarg.h>
#include <ctype.h>

typedef struct {
    char *texto;
    int eliminado;
} TacInstr;

static TacInstr *tac_ir = NULL;
static size_t tac_n = 0, tac_cap = 0;

static void tac_emit(const char *formato, ...) {
    va_list ap, copia;
    va_start(ap, formato);
    va_copy(copia, ap);
    int n = vsnprintf(NULL, 0, formato, copia);
    va_end(copia);

    if (n < 0) {
        va_end(ap);
        exit(EXIT_FAILURE);
    }

    char *texto = malloc((size_t)n + 1);
    if (!texto) exit(EXIT_FAILURE);

    vsnprintf(texto, (size_t)n + 1, formato, ap);
    va_end(ap);

    if (tac_n == tac_cap) {
        size_t nueva = tac_cap ? tac_cap * 2 : 64;
        TacInstr *aux = realloc(
            tac_ir, nueva * sizeof(*tac_ir)
        );
        if (!aux) exit(EXIT_FAILURE);
        tac_ir = aux;
        tac_cap = nueva;
    }

    tac_ir[tac_n++] = (TacInstr){texto, 0};
}

static int tac_usa(const char *texto, const char *nombre) {
    size_t n = strlen(nombre);
    const char *p = texto;

    while ((p = strstr(p, nombre)) != NULL) {
        int izquierda = p == texto ||
            !(isalnum((unsigned char)p[-1]) ||
              p[-1] == '_');

        int derecha =
            !(isalnum((unsigned char)p[n]) ||
              p[n] == '_');

        if (izquierda && derecha) return 1;
        p += n;
    }
    return 0;
}

static void tac_dce(void) {
    int cambio;

    do {
        cambio = 0;

        for (size_t i = tac_n; i > 0; i--) {
            size_t k = i - 1;
            if (tac_ir[k].eliminado) continue;

            char nombre[64];
            unsigned numero;
            int offset = 0;

            if (sscanf(tac_ir[k].texto,
                       "_t%u = %n",
                       &numero, &offset) != 1 ||
                offset == 0)
                continue;

            /* Conservar divisiones por posibles errores. */
            if (strchr(tac_ir[k].texto + offset, '/'))
                continue;

            snprintf(nombre, sizeof(nombre),
                     "_t%u", numero);

            int usado = 0;

            for (size_t j = 0; j < tac_n; j++) {
                if (j != k && !tac_ir[j].eliminado &&
                    tac_usa(tac_ir[j].texto, nombre)) {
                    usado = 1;
                    break;
                }
            }

            if (!usado) {
                tac_ir[k].eliminado = 1;
                cambio = 1;
            }
        }
    } while (cambio);
}


static char asm_names[8192][256];
static unsigned asm_count;
static int asm_mode;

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

static void asm_generate(void) {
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

        if (sscanf(line, "ifFalso %255s goto L%u",
                   a, &label) == 2) {
            asm_load(a, "%eax");
            puts("    testl %eax, %eax");
            printf("    je .LJ%u\n", label);
        }
        else if (sscanf(line, "goto L%u", &label) == 1) {
            printf("    jmp .LJ%u\n", label);
        }
        else if (sscanf(line, "L%u:", &label) == 1) {
            printf(".LJ%u:\n", label);
        }
        else if (sscanf(line, "print %255s", a) == 1) {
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

static void tac_flush(void) {
    tac_dce();
    if (asm_mode && !failed) asm_generate();

    for (size_t i = 0; i < tac_n; i++) {
        if (!asm_mode && !tac_ir[i].eliminado)
            fputs(tac_ir[i].texto, stdout);

        free(tac_ir[i].texto);
    }

    free(tac_ir);
    tac_ir = NULL;
    tac_n = tac_cap = 0;
}

/* TAC: genera valores bajo demanda; las constantes se pliegan antes de emitir. */
typedef struct { char *s; int constant; int value; } TacValue;
static unsigned tac_temp, tac_label;
typedef struct {
    const char *original;
    char *nombre;
    unsigned nivel;
} TacSymbol;

static TacSymbol tac_symbols[4096];
static unsigned tac_count, tac_scope, tac_serial;

static const char *tac_lookup(const char *name) {
    for (unsigned i = tac_count; i > 0; i--)
        if (!strcmp(tac_symbols[i-1].original, name))
            return tac_symbols[i-1].nombre;
    return name;
}

static const char *tac_declare(const char *name) {
    if (tac_count >= 4096) {
        error_at(cur(), "E04", "tabla TAC llena");
        return name;
    }
    char *alias;

    if (!strncmp(name, "_t", 2))
        alias = fmt("var@%s@%u", name, ++tac_serial);
    else if (tac_scope)
        alias = fmt("%s@%u", name, ++tac_serial);
    else
        alias = fmt("%s", name);
    tac_symbols[tac_count++] =
        (TacSymbol){name, alias, tac_scope};
    return alias;
}

static void tac_leave(void) {
    while (tac_count &&
           tac_symbols[tac_count-1].nivel == tac_scope)
        free(tac_symbols[--tac_count].nombre);
    if (tac_scope) tac_scope--;
}
static TacValue tac_expr(void);
static TacValue tac_const(int v) { return (TacValue){fmt("%d", v), 1, v}; }
static TacValue tac_bin(const char *op, TacValue a, TacValue b) {
    TacValue r;

    /* Simplificaciones algebraicas */
    if (!strcmp(op,"*") &&
        ((a.constant && a.value == 0) ||
         (b.constant && b.value == 0))) {
        free(a.s);
        free(b.s);
        return tac_const(0);
    }

    if (a.constant && b.constant) {
        int x=a.value,y=b.value,v=0;
        if (!strcmp(op,"+")) v=(int)((unsigned)x+(unsigned)y);
        else if (!strcmp(op,"-")) v=(int)((unsigned)x-(unsigned)y);
        else if (!strcmp(op,"*")) v=(int)((unsigned)x*(unsigned)y);
        else if (!strcmp(op,"/")) { if (!y) { error_at(cur(), "E04", "division entre cero constante"); } else v=(int)((long long)x/y); }
        else if (!strcmp(op,"<")) v=x<y;
        else if (!strcmp(op,">")) v=x>y;
        else if (!strcmp(op,"<=")) v=x<=y;
        else if (!strcmp(op,">=")) v=x>=y;
        else if (!strcmp(op,"==")) v=x==y;
        else v=x!=y;
        r=tac_const(v);
    } else {
        r=(TacValue){fmt("_t%u",tac_temp++),0,0};
        tac_emit("%s = %s %s %s\n",r.s,a.s,op,b.s);
    }
    free(a.s); free(b.s); return r;
}
static TacValue tac_unary(void) {
    if (take("-")) {
        TacValue a=tac_unary(),r;
        if(a.constant) r=tac_const((int)(0u-(unsigned)a.value));
        else { r=(TacValue){fmt("_t%u",tac_temp++),0,0}; tac_emit("%s = -%s\n",r.s,a.s); }
        free(a.s); return r;
    }
    if(take("(")) { TacValue a=tac_expr(); expect(")"); return a; }
    Token *t=cur(); pos++;
    if(t->kind==TK_NUM) return tac_const(atoi(t->text));
    return (TacValue){fmt("%s",tac_lookup(t->text)),0,0};
}
static TacValue tac_mul(void) {
    TacValue a=tac_unary();
    while(is("*")||is("/")) { const char *op=cur()->text; pos++; TacValue b=tac_unary(); a=tac_bin(op,a,b); }
    return a;
}
static TacValue tac_sum(void) {
    TacValue a=tac_mul();
    while(is("+")||is("-")) { const char *op=cur()->text; pos++; TacValue b=tac_mul(); a=tac_bin(op,a,b); }
    return a;
}
static TacValue tac_expr(void) {
    TacValue a=tac_sum();
    while(is("<")||is(">")||is("<=")||is(">=")||is("==")||is("!=")) { const char *op=cur()->text; pos++; TacValue b=tac_sum(); a=tac_bin(op,a,b); }
    return a;
}
static void tac_stmt(void) {
    if(take("{")) {
        tac_scope++;
        while(!is("}")&&cur()->kind!=TK_EOF) tac_stmt();
        expect("}");
        tac_leave();
        return;
    }
    if(take("if")) {
        unsigned l=++tac_label; expect("("); TacValue a=tac_expr(); expect(")");
        tac_emit("ifFalso %s goto L%u\n",a.s,l); free(a.s); tac_stmt();
        if(take("else")) { unsigned e=++tac_label; tac_emit("goto L%u\n",e); tac_emit("L%u:\n",l); tac_stmt(); tac_emit("L%u:\n",e); }
        else tac_emit("L%u:\n",l);
        return;
    }
    if(take("while")) {
        unsigned l=++tac_label,e=++tac_label; tac_emit("L%u:\n",l);
        expect("("); TacValue a=tac_expr(); expect(")"); tac_emit("ifFalso %s goto L%u\n",a.s,e); free(a.s);
        tac_stmt(); tac_emit("goto L%u\n",l); tac_emit("L%u:\n",e); return;
    }
    if(take("print")) { expect("("); TacValue a=tac_expr(); expect(")"); expect(";"); tac_emit("print %s\n",a.s); free(a.s); return; }
    int decl=take("int"); const char *name=cur()->text; pos++;
    name = decl ? tac_declare(name) : tac_lookup(name);
    if(!decl || is("=")) { expect("="); TacValue a=tac_expr(); tac_emit("%s = %s\n",name,a.s); free(a.s); }
    expect(";");
}
static void tac_program(void) {
    pos=0;
    tac_temp=tac_label=0;
    tac_count=tac_scope=tac_serial=0;
    while(cur()->kind!=TK_EOF && !failed) tac_stmt();
    while(tac_count)
        free(tac_symbols[--tac_count].nombre);
    tac_flush();
}


int compilar(const char *ruta, const char *modo) {
    filename = ruta;
    FILE *f = fopen(ruta, "rb");
    if (!f) { fprintf(stderr, "No se pudo abrir: %s\n", ruta); return 1; }
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return 1; }
    long len = ftell(f);
    if (len < 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return 1; }
    source = malloc((size_t)len + 1);
    if (!source) { fclose(f); return 2; }
    size_t readn = fread(source, 1, (size_t)len, f);
    fclose(f);
    source[readn] = 0;
    tokenize();
    int tokensmode = !strcmp(modo, "--tokens");
    if (tokensmode) {
        for (size_t i = 0; i < nt; i++) {
            Token *t = &ts[i];
            if (t->kind == TK_EOF) printf("%d:%d EOF\n", t->line, t->col);
            else printf("%d:%d %s %s\n", t->line, t->col,
                        kindname(t->kind), t->text);
        }
        free(source); free(ts);
        source = NULL; ts = NULL;
        nt = cap = pos = 0; failed = 0; line_no = col_no = 1;
        return 0;
    }
    for (size_t i = 0; i < nt; i++) {
        if (ts[i].kind == TK_BAD) {
            error_at(&ts[i], "E01", "caracter invalido");
            break;
        }
    }
    char *ast = NULL;
    if (!failed) ast = program();

    int rc = failed ? 1 : 0;

    if (!rc && !strcmp(modo, "--ast")) {
        puts(ast);
    } else if (!rc && !strcmp(modo, "--check")) {
        semantic_program();
        if (!failed)
            execute_program(0);
    } else if (!rc && !strcmp(modo, "--run")) {
        semantic_program();
        if (!failed)
            execute_program(0);
        if (!failed)
            execute_program(1);
    } else if (!rc && !strcmp(modo, "--asm")) {
        semantic_program();
        asm_mode = 1;
        if (!failed) tac_program();
        asm_mode = 0;
    } else if (!rc && !strcmp(modo, "--tac")) {
        semantic_program();
        if (!failed) tac_program();
    } else if (!rc) {
        fprintf(stderr, "Modo pendiente: %s\n", modo);
        rc = 1;
    }

    if (failed) rc = 1;

    free(ast); free(source); free(ts);
    source = NULL; ts = NULL;
    nt = cap = pos = 0; failed = 0; line_no = col_no = 1;
    return rc;
}