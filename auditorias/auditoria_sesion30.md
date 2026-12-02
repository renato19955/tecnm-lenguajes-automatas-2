# Bitácora de Requerimientos y Auditoría IA — Sesión 30
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 3: Generador de TAC End-to-End  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam  
**Matrícula:**  24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor completo de AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad consiste en recorrer recursivamente el AST, identificar las expresiones constantes, generar únicamente las instrucciones necesarias y administrar correctamente los temporales sin superar la capacidad del arreglo
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato de Emisión Lineal Optimizada |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un generador optimizado
de código de tres direcciones (TAC) en C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función generar_tac_opt(),
respetando la firma de api_sesion30.h.

Recorre recursivamente el árbol sintáctico AST.

Identifica los nodos numéricos (N),
las variables (V) y los operadores binarios (B).

Aplica plegado de constantes en operaciones
de suma, resta, multiplicación y división.

Aplica las identidades algebraicas:
x + 0 = x
x * 1 = x
x * 0 = 0

No optimices divisiones entre cero.

Genera temporales consecutivos:
_t0, _t1, _t2, etc.

Emite únicamente las instrucciones necesarias
y almacena el resultado final en resultado.

Respeta la capacidad máxima de instrucciones
y los límites de los búferes.

Evita desbordamientos aritméticos y
accesos inválidos a memoria.

Devuelve la cantidad de instrucciones emitidas.

Salida:
Entrega únicamente código modular en C
y su análisis de complejidad.
No incluyas la función main().
El código debe compilar con
-Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion30.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>

typedef struct {
    char (*lineas)[64];
    int max;
    int total;
} Contexto;

/* Verificar si una cadena contiene un entero. */
static int es_entero(const char *texto, long *valor) {

    char *fin;

    errno = 0;

    long numero = strtol(texto, &fin, 10);

    if (fin == texto || *fin != '\0' ||
        errno == ERANGE)
        return 0;

    *valor = numero;

    return 1;
}

/* Plegado seguro de constantes. */
static int calcular(long a, long b,
                    char op, long *r) {

    switch (op) {

        case '+':
            return !__builtin_add_overflow(a, b, r);

        case '-':
            return !__builtin_sub_overflow(a, b, r);

        case '*':
            return !__builtin_mul_overflow(a, b, r);

        case '/':

            if (b == 0 ||
                (a == LONG_MIN && b == -1))
                return 0;

            *r = a / b;

            return 1;

        default:
            return 0;
    }
}

/* Recorrido recursivo del AST. */
static int traducir(const Nodo *n,
                    Contexto *ctx,
                    char salida[32]) {

    if (n == NULL)
        return 0;

    /* Hojas numericas y variables. */
    if (n->tipo == 'N' || n->tipo == 'V') {

        snprintf(salida, 32, "%.15s", n->valor);

        return 1;
    }

    if (n->tipo != 'B')
        return 0;

    if (n->op != '+' && n->op != '-' &&
        n->op != '*' && n->op != '/')
        return 0;

    char izquierda[32];
    char derecha[32];

    if (!traducir(n->izq, ctx, izquierda))
        return 0;

    if (!traducir(n->der, ctx, derecha))
        return 0;

    long a = 0;
    long b = 0;
    long valor = 0;

    int constante_a = es_entero(izquierda, &a);
    int constante_b = es_entero(derecha, &b);

    /* Optimizar operaciones constantes. */
    if (constante_a && constante_b &&
        calcular(a, b, n->op, &valor)) {

        snprintf(salida, 32, "%ld", valor);

        return 1;
    }

    /* Identidad: x + 0 = x. */
    if (n->op == '+' && constante_b && b == 0) {

        strcpy(salida, izquierda);

        return 1;
    }

    /* Identidad: x * 1 = x. */
    if (n->op == '*' && constante_b && b == 1) {

        strcpy(salida, izquierda);

        return 1;
    }

    /* Identidad: x * 0 = 0. */
    if (n->op == '*' && constante_b && b == 0) {

        strcpy(salida, "0");

        return 1;
    }

    /* Verificar espacio disponible. */
    if (ctx->total >= ctx->max)
        return 0;

    /* Generar un nuevo temporal. */
    snprintf(salida, 32, "_t%d", ctx->total);

    /* Emitir la instruccion TAC. */
    int escritos = snprintf(
        ctx->lineas[ctx->total],
        64,
        "%s = %s %c %s",
        salida,
        izquierda,
        n->op,
        derecha
    );

    if (escritos < 0 || escritos >= 64)
        return 0;

    ctx->total++;

    return 1;
}

/* Generador principal de TAC optimizado. */
int generar_tac_opt(const Nodo *raiz,
                    char lineas[][64],
                    int max,
                    char *resultado,
                    int cap) {

    if (resultado == NULL || cap <= 0)
        return 0;

    resultado[0] = '\0';

    if (raiz == NULL || max < 0 ||
        (lineas == NULL && max > 0))
        return 0;

    Contexto ctx = {lineas, max, 0};

    char final[32];

    if (!traducir(raiz, &ctx, final))
        return 0;

    int escritos = snprintf(
        resultado,
        (size_t)cap,
        "%s",
        final
    );

    if (escritos < 0 || escritos >= cap) {

        resultado[0] = '\0';

        return 0;
    }

    return ctx.total;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Suite de 5 programas complejos

### Salida del harness
```text
=== AUDITORIA SESION 30 - AST a TAC optimizado de punta a punta ===
Caso                               esperado:              obtenido:              resultado
[ 1] x + 2 * 3 (linea)                  esperado: _t0 = x + 6  obtenido: _t0 = x + 6  OK
[ 2] x + 2 * 3 (resultado)              esperado: _t0          obtenido: _t0          OK
[ 3] x * y + 2 * 3
     esperado: _t1 = _t0 + 6
     obtenido: _t1 = _t0 + 6
     -> OK
[ 4] todo constante: sin lineas         esperado: 0            obtenido: 0            OK
[ 5] todo constante: resultado          esperado: 45           obtenido: 45           OK
[ 6] x + 0 (identidad)                  esperado: x            obtenido: x            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion30.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
Se identificó el riesgo de realizar divisiones entre cero y desbordamientos durante el plegado de constantes para prevenirlo, se incorporaron validaciones aritméticas que conservan estas operaciones como instrucciones TAC como mejora adicional, se propone implementar un diagnóstico cuando la capacidad del arreglo sea insuficiente, evitando que queden instrucciones parciales
> 

---
**Firma digital:** [Usuario de GitHub]
