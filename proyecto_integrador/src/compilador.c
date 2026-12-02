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
    if (!rc && !strcmp(modo, "--ast")) puts(ast);
    else if (!rc && strcmp(modo, "--check")) {
        fprintf(stderr, "Modo %s pendiente de implementar\n", modo);
        rc = 1;
    }
    free(ast); free(source); free(ts);
    source = NULL; ts = NULL;
    nt = cap = pos = 0; failed = 0; line_no = col_no = 1;
    return rc;
}