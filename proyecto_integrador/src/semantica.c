#include <string.h>
#include "interno.h"

static void semantic_expr(void) {
    int depth = 0;

    while (cur()->kind != TK_EOF) {
        if (is(";") || (is(")") && depth == 0))
            break;

        if (is("(")) depth++;
        else if (is(")")) depth--;

        if (cur()->kind == TK_ID) {
            Token *t = cur();

            int i = lookup(t->text);
            if (i < 0)
                error_at(t, "E01", "variable no declarada");
            else if (!symbols[i].initialized)
                error_at(t, "E01", "variable sin inicializar");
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

        int count = ns;
        unsigned char before[4096];
        unsigned char then_state[4096];

        for (int i = 0; i < count; i++)
            before[i] = symbols[i].initialized;

        semantic_stmt();

        for (int i = 0; i < count; i++) {
            then_state[i] = symbols[i].initialized;
            symbols[i].initialized = before[i];
        }

        if (take("else"))
            semantic_stmt();

        for (int i = 0; i < count; i++)
            symbols[i].initialized =
                then_state[i] && symbols[i].initialized;

        return;
    }

    if (take("while")) {
        expect("(");
        semantic_expr();
        expect(")");

        int count = ns;
        unsigned char before[4096];

        for (int i = 0; i < count; i++)
            before[i] = symbols[i].initialized;

        semantic_stmt();

        for (int i = 0; i < count; i++)
            symbols[i].initialized = before[i];

        return;
    }

    if (cur()->kind == TK_ID) {
        Token *t = cur();
        pos++;

        int i = lookup(t->text);
        if (i < 0)
            error_at(t, "E01", "variable no declarada");

        expect("=");
        semantic_expr();
        expect(";");
        if (i >= 0) symbols[i].initialized = 1;
        return;
    }

    if (cur()->kind != TK_EOF)
        pos++;
}

void semantic_program(void) {
    pos = 0;
    ns = scope = 0;

    while (cur()->kind != TK_EOF) {
        size_t old = pos;
        semantic_stmt();
        if (old == pos) break;
    }
}

