# Bitácora de Requerimientos y Auditoría IA — Sesión 31
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Introducción a Ensamblador x86-64  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesr Renato Rivero Balam
**Matrícula:** 24531401  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo de TAC a instrucciones mov/add/sub  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue relacionar los operadores aritméticos del TAC con las instrucciones de ensamblador x86-64, identificar correctamente los operandos negativos y validar la sintaxis de las expresiones para evitar operaciones inválidas
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Sintaxis estándar de ensamblador GNU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de traducción
de código TAC a operaciones de ensamblador
x86-64 utilizando lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas, compiladores y arquitectura de CPU.

Especificación:
Implementa las funciones mnemonico()
y ejecutar_tac(), respetando las firmas
del archivo api_sesion31.h.

Relaciona los operadores aritméticos
con sus respectivos mnemónicos AT&T:

+ = addq
- = subq
* = imulq

Para operadores desconocidos devuelve nop.

La función ejecutar_tac() debe interpretar
instrucciones con el formato tN = A op B.

Permite operandos enteros decimales
positivos y negativos.

Utiliza strtol() para convertir los operandos.

Valida punteros NULL, operadores desconocidos,
espacios y expresiones mal formadas.

Utiliza las funciones de GCC para obtener
resultados aritméticos sin provocar
comportamiento indefinido por desbordamiento.

Devuelve 0 cuando la instrucción sea inválida.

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
#include "api_sesion31.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

/* Relacionar operadores con instrucciones x86-64. */
const char *mnemonico(char op) {

    switch (op) {

        case '+':
            return "addq";

        case '-':
            return "subq";

        case '*':
            return "imulq";

        default:
            return "nop";
    }
}

/* Omitir espacios en blanco. */
static const char *omitir(const char *p) {

    while (isspace((unsigned char)*p))
        p++;

    return p;
}

/* Leer y validar un numero entero. */
static int leer_entero(const char **p, long *valor) {

    char *fin;

    errno = 0;

    *valor = strtol(*p, &fin, 10);

    if (fin == *p || errno == ERANGE)
        return 0;

    *p = fin;

    return 1;
}

/* Interpretar y ejecutar una instruccion TAC. */
long ejecutar_tac(const char *tac) {

    if (tac == NULL)
        return 0;

    const char *p = omitir(tac);

    if (*p != 't')
        return 0;

    p++;

    if (!isdigit((unsigned char)*p))
        return 0;

    while (isdigit((unsigned char)*p))
        p++;

    p = omitir(p);

    if (*p != '=')
        return 0;

    p++;

    long a;
    long b;
    long resultado;

    /* Leer el primer operando. */
    if (!leer_entero(&p, &a))
        return 0;

    p = omitir(p);

    char op = *p;

    /* Validar el operador. */
    if (op != '+' && op != '-' && op != '*')
        return 0;

    p++;

    /* Leer el segundo operando. */
    if (!leer_entero(&p, &b))
        return 0;

    p = omitir(p);

    if (*p != '\0')
        return 0;

    /* Ejecutar la operacion aritmetica. */
    switch (op) {

        case '+':
            __builtin_add_overflow(a, b, &resultado);
            return resultado;

        case '-':
            __builtin_sub_overflow(a, b, &resultado);
            return resultado;

        case '*':
            __builtin_mul_overflow(a, b, &resultado);
            return resultado;

        default:
            return 0;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Ejecución de operaciones aritméticas en CPU

### Salida del harness
```text
=== AUDITORIA SESION 31 - Mapeo de TAC a instrucciones mov/add/sub ===
Caso                               esperado:              obtenido:              resultado
[ 1] mnemonico('+')                     esperado: addq         obtenido: addq         OK
[ 2] mnemonico('*')                     esperado: imulq        obtenido: imulq        OK
[ 3] mnemonico('?')                     esperado: nop          obtenido: nop          OK
[ 4] ejecutar_tac("t0 = 4 + 5")         esperado: 9            obtenido: 9            OK
[ 5] ejecutar_tac("t1 = 10 - 25")       esperado: -15          obtenido: -15          OK
[ 6] ejecutar_tac("t2 = 7 * 6")         esperado: 42           obtenido: 42           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion31.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados sin embargo, aunque utiliza funciones de GCC para controlar el desbordamiento aritmético, no comprueba el indicador de desbordamiento que estas devuelven como mejora, se propone incorporar un diagnóstico que permita identificar cuándo el resultado supera los límites del tipo long ambas implementaciones superaron correctamente las seis pruebas del arnés
> 

---
**Firma digital:** [Usuario de GitHub]
