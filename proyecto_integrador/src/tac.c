#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "interno.h"

/* Almacenamiento y eliminacion de codigo muerto TAC */
#include <stdarg.h>
#include <ctype.h>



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


static void tac_flush(int asm_mode) {
    tac_dce();
    if (asm_mode && !failed) asm_generate(tac_ir, tac_n);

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
    if (take("+")) return tac_unary();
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
void tac_program(int asm_mode) {
    pos=0;
    tac_temp=tac_label=0;
    tac_count=tac_scope=tac_serial=0;
    while(cur()->kind!=TK_EOF && !failed) tac_stmt();
    while(tac_count)
        free(tac_symbols[--tac_count].nombre);
    tac_flush(asm_mode);
}


