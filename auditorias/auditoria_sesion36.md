# Bitácora de Requerimientos y Auditoría IA — Sesión 36
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Traducción de Comparaciones y Saltos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam 
**Matrícula:** 24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones cmp, jmp y saltos condicionales  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue identificar las instrucciones de salto correspondientes a cada operador relacional, diferenciando las comparaciones con signo y sin signo, además de validar correctamente los operadores desconocidos
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Mapeo de banderas de estado de CPU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de traducción
de comparaciones y saltos condicionales
para un compilador x86-64 en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones salto_para()
y evaluar_salto(), respetando las firmas
del archivo api_sesion36.h.

Reconoce los operadores relacionales:
<, <=, >, >=, == y !=.

Para comparaciones con signo utiliza:
jl, jle, jg, jge, je y jne.

Para comparaciones sin signo utiliza:
jb, jbe, ja, jae, je y jne.

Devuelve "nop" cuando el operador
sea desconocido o NULL.

La función evaluar_salto() debe comparar
dos valores de tipo long y devolver 1
si la condición es verdadera o 0 si es falsa.

Utiliza arreglos de tamaño fijo para
organizar los operadores y saltos.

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
#include "api_sesion36.h"
#include <string.h>

/* Identificar el operador relacional. */
static int identificar_operador(const char *operador) {

    static const char *operadores[] = {
        "<", "<=", ">", ">=", "==", "!="
    };

    /* Validar el puntero. */
    if (operador == NULL)
        return -1;

    /* Buscar el operador correspondiente. */
    for (int i = 0; i < 6; i++) {

        if (strcmp(operador, operadores[i]) == 0)
            return i;
    }

    return -1;
}

/* Seleccionar la instruccion de salto. */
const char *salto_para(const char *operador, int con_signo) {

    /* Saltos para comparaciones con signo. */
    static const char *saltos_signo[] = {
        "jl", "jle", "jg", "jge", "je", "jne"
    };

    /* Saltos para comparaciones sin signo. */
    static const char *saltos_sin_signo[] = {
        "jb", "jbe", "ja", "jae", "je", "jne"
    };

    int indice = identificar_operador(operador);

    /* Validar operadores desconocidos. */
    if (indice < 0)
        return "nop";

    return con_signo ?
           saltos_signo[indice] :
           saltos_sin_signo[indice];
}

/* Evaluar la condicion de salto. */
int evaluar_salto(const char *operador, long a, long b) {

    switch (identificar_operador(operador)) {

        case 0: return a < b;

        case 1: return a <= b;

        case 2: return a > b;

        case 3: return a >= b;

        case 4: return a == b;

        case 5: return a != b;

        default: return 0;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estructuras if y ciclos en ensamblador

### Salida del harness
```text
=== AUDITORIA SESION 36 - Instrucciones cmp, jmp y saltos condicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] salto_para("<", 1)                 esperado: jl           obtenido: jl           OK
[ 2] salto_para("<", 0)                 esperado: jb           obtenido: jb           OK
[ 3] salto_para("==", 0)                esperado: je           obtenido: je           OK
[ 4] evaluar_salto("<", 3, 5)           esperado: 1            obtenido: 1            OK
[ 5] evaluar_salto(">=", 5, 5)          esperado: 1            obtenido: 1            OK
[ 6] evaluar_salto("!=", 7, 7)          esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion36.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código incorpora validaciones para operadores desconocidos y punteros NULL como mejora, se propone agregar pruebas con números negativos y operadores inválidos para comprobar estas condiciones ambas implementaciones superaron correctamente las seis pruebas del arnés
> 

---
**Firma digital:** [Usuario de GitHub]
