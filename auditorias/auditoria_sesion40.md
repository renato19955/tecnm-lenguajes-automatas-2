# Bitácora de Requerimientos y Auditoría IA — Sesión 40
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 4: Demostración Final del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Riverio Balam
**Matrícula:**  24531401 
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Compilador Modular Funcional Completo  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue integrar la lectura de instrucciones, el almacenamiento de variables y la evaluación de expresiones aritméticas en un mismo flujo de ejecución, respetando los límites de memoria y evitando errores durante el procesamiento de las asignaciones y la instrucción return
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Reporte Final de Arquitectura y Pruebas |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando la etapa final de un
proyecto integrador de compiladores en C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función ejecutar_programa(),
respetando la firma del archivo api_sesion40.h.

Procesa programas que contengan asignaciones
de variables e instrucciones return.

Reconoce los operadores aritméticos +, - y *,
permitiendo un operador binario por expresión.

Utiliza una tabla de hasta 16 variables,
con identificadores de hasta 15 caracteres.

Las variables no asignadas deben valer cero.

Permite actualizar el valor de una variable
que ya se encuentre registrada.

Procesa las instrucciones en orden y termina
la ejecución cuando encuentres un return.

Valida los identificadores, operadores,
límites de memoria y errores de sintaxis.

Utiliza las funciones de GCC para detectar
desbordamientos aritméticos.

Devuelve cero cuando el programa sea NULL,
esté vacío, no contenga return o sea inválido.

Evita accesos fuera de los límites
y no utilices memoria dinámica.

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
#include "api_sesion40.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_VARIABLES 16

/* Omitir espacios en blanco. */
static const char *espacios(const char *p) {

    while (isspace((unsigned char)*p))
        p++;

    return p;
}

/* Validar el inicio de un identificador. */
static int inicio_nombre(char c) {

    return isalpha((unsigned char)c) || c == '_';
}

/* Validar los caracteres de un identificador. */
static int parte_nombre(char c) {

    return isalnum((unsigned char)c) || c == '_';
}

/* Buscar una variable en la tabla. */
static int posicion(const Variable *vars,
                    int n, const char *nombre) {

    for (int i = 0; i < n; i++) {

        if (strcmp(vars[i].nombre, nombre) == 0)
            return i;
    }

    return -1;
}

/* Leer y validar un identificador. */
static int leer_identificador(const char **cursor,
                              char nombre[16]) {

    const char *p = espacios(*cursor);

    if (!inicio_nombre(*p))
        return 0;

    const char *inicio = p;

    while (parte_nombre(*p))
        p++;

    size_t longitud = (size_t)(p - inicio);

    if (longitud >= 16)
        return 0;

    memcpy(nombre, inicio, longitud);

    nombre[longitud] = '\0';

    *cursor = p;

    return 1;
}

/* Leer un numero o el valor de una variable. */
static int leer_valor(const char **cursor,
                      const Variable *vars,
                      int n, long *valor) {

    const char *p = espacios(*cursor);

    int negativo = 0;

    if (*p == '+' || *p == '-') {

        negativo = (*p == '-');

        p = espacios(p + 1);
    }

    long v = 0;

    if (isdigit((unsigned char)*p)) {

        char *fin;

        errno = 0;

        v = strtol(p, &fin, 10);

        if (errno == ERANGE || fin == p)
            return 0;

        p = fin;

    } else {

        char nombre[16];

        if (!leer_identificador(&p, nombre))
            return 0;

        int i = posicion(vars, n, nombre);

        v = i >= 0 ? vars[i].valor : 0;
    }

    if (negativo) {

        if (__builtin_sub_overflow(0L, v, &v))
            return 0;
    }

    *valor = v;
    *cursor = p;

    return 1;
}

/* Evaluar expresiones aritmeticas. */
static int expresion(const char **cursor,
                     const Variable *vars,
                     int n, long *resultado) {

    long a;
    long b;

    if (!leer_valor(cursor, vars, n, &a))
        return 0;

    const char *p = espacios(*cursor);

    char op = *p;

    if (op == '+' || op == '-' || op == '*') {

        p++;

        if (!leer_valor(&p, vars, n, &b))
            return 0;

        switch (op) {

            case '+':

                if (__builtin_add_overflow(a, b, &a))
                    return 0;

                break;

            case '-':

                if (__builtin_sub_overflow(a, b, &a))
                    return 0;

                break;

            case '*':

                if (__builtin_mul_overflow(a, b, &a))
                    return 0;

                break;
        }
    }

    p = espacios(p);

    if (*p != ';' && *p != '\0')
        return 0;

    *resultado = a;
    *cursor = p;

    return 1;
}

/* Guardar o actualizar una variable. */
static int guardar(Variable *vars, int *n,
                   const char *nombre, long valor) {

    int i = posicion(vars, *n, nombre);

    if (i >= 0) {

        vars[i].valor = valor;

        return 1;
    }

    if (*n >= MAX_VARIABLES)
        return 0;

    strcpy(vars[*n].nombre, nombre);

    vars[*n].valor = valor;

    (*n)++;

    return 1;
}

/* Ejecutar el programa completo. */
long ejecutar_programa(const char *fuente) {

    if (fuente == NULL)
        return 0;

    Variable vars[MAX_VARIABLES] = {0};

    int n = 0;

    const char *p = fuente;

    while (1) {

        p = espacios(p);

        if (*p == '\0')
            return 0;

        if (*p == ';') {

            p++;
            continue;
        }

        char nombre[16];

        if (!leer_identificador(&p, nombre))
            return 0;

        long resultado;

        /* Procesar la instruccion return. */
        if (strcmp(nombre, "return") == 0) {

            if (!expresion(&p, vars, n, &resultado))
                return 0;

            return resultado;
        }

        /* Procesar una asignacion. */
        p = espacios(p);

        if (*p != '=')
            return 0;

        p++;

        if (!expresion(&p, vars, n, &resultado))
            return 0;

        if (!guardar(vars, &n, nombre, resultado))
            return 0;

        if (*p == ';')
            p++;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Batería de 10 programas completos de prueba

### Salida del harness
```text
=== AUDITORIA SESION 40 - Compilador Modular Funcional Completo ===
Caso                               esperado:              obtenido:              resultado
[ 1] x = 5; return x + 3                esperado: 8            obtenido: 8            OK
[ 2] x = 2; y = x * 3; return y - 1     esperado: 5            obtenido: 5            OK
[ 3] a = 4; b = a * a; return b         esperado: 16           obtenido: 16           OK
[ 4] return 7                           esperado: 7            obtenido: 7            OK
[ 5] x = 0; return x                    esperado: 0            obtenido: 0            OK
[ 6] return z                           esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion40.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados por el harness el código incorpora validaciones de sintaxis, límites de variables y desbordamientos aritméticos sin embargo, la lectura de números negativos puede rechazar el valor mínimo representable de tipo long como mejora, se propone corregir la lectura de números con signo y agregar pruebas con valores extremos ambas implementaciones superaron correctamente las seis pruebas, demostrando el funcionamiento del procesamiento de asignaciones y expresiones del mini lenguaje
> 

---
**Firma digital:** [Usuario de GitHub]
