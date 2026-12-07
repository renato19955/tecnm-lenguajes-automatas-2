#ifndef INTERNO_H
#define INTERNO_H
#include <stddef.h>

typedef struct {
    char text[256];
    int line, col, kind;
} Token;

enum { TK_EOF, TK_KW, TK_ID, TK_NUM, TK_OP, TK_DELIM, TK_BAD };

typedef struct {
    char name[256];
    int value;
    int initialized;
    int depth;
} Symbol;

extern Symbol symbols[4096];
extern int ns, scope;
extern size_t pos;

Token *cur(void);
int is(const char *s);
int take(const char *s);
int expect(const char *s);
int lookup(const char *name);
void error_at(const Token *t, const char *codigo, const char *mensaje);
void semantic_program(void);

#endif
