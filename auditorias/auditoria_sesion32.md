# Bitácora de Requerimientos y Auditoría IA — Sesión 32
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Asignación Ingenua de Registros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Asignador directo de temporales a registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue calcular correctamente los desplazamientos de los temporales en la pila, considerando que cada uno ocupa 8 bytes, y controlar los índices de los registros disponibles para evitar accesos fuera de los límites
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Uso de registros de propósito general |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un asignador de temporales
y registros de trabajo para un compilador
con arquitectura x86-64 en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones slot_temporal()
y registro_de_trabajo(), respetando las firmas
del archivo api_sesion32.h.

Cada temporal tN debe ocupar 8 bytes
en el marco de la pila.

Calcula su desplazamiento mediante:
-8 * (N + 1).

Valida que el nombre del temporal comience
con la letra t seguida únicamente de dígitos.

Devuelve 0 si el temporal es inválido,
NULL o provoca un desbordamiento.

Asigna los registros de trabajo en este orden:

0 = %rax
1 = %rbx
2 = %r10
3 = %r11

Devuelve "ninguno" cuando el índice
sea negativo o mayor o igual a 4.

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
#include "api_sesion32.h"
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

/* Calcular el desplazamiento del temporal. */
int slot_temporal(const char *temporal) {

    if (temporal == NULL || temporal[0] != 't')
        return 0;

    const char *p = temporal + 1;

    if (*p == '\0')
        return 0;

    /* Validar que solamente contenga digitos. */
    while (*p != '\0') {

        if (*p < '0' || *p > '9')
            return 0;

        p++;
    }

    char *fin;

    errno = 0;

    long long numero = strtoll(temporal + 1, &fin, 10);

    if (errno == ERANGE || *fin != '\0')
        return 0;

    /* Evitar desbordamientos aritmeticos. */
    long long limite = -(long long)INT_MIN / 8 - 1;

    if (numero < 0 || numero > limite)
        return 0;

    return (int)(-8LL * (numero + 1));
}

/* Seleccionar un registro de trabajo. */
const char *registro_de_trabajo(int indice) {

    static const char *registros[] = {
        "%rax",
        "%rbx",
        "%r10",
        "%r11"
    };

    /* Validar los limites del arreglo. */
    if (indice < 0 || indice >= 4)
        return "ninguno";

    return registros[indice];
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Mapeo eficiente de registros RAX, RBX

### Salida del harness
```text
=== AUDITORIA SESION 32 - Asignador directo de temporales a registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] slot_temporal("t0")                esperado: -8           obtenido: -8           OK
[ 2] slot_temporal("t7")                esperado: -64          obtenido: -64          OK
[ 3] slot_temporal("x")                 esperado: 0            obtenido: 0            OK
[ 4] registro_de_trabajo(0)             esperado: %rax         obtenido: %rax         OK
[ 5] registro_de_trabajo(3)             esperado: %r11         obtenido: %r11         OK
[ 6] registro_de_trabajo(4)             esperado: ninguno      obtenido: ninguno      OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion32.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código incorpora validaciones para temporales inválidos, índices negativos y desbordamientos aritméticos como mejora, se propone agregar pruebas con temporales extremadamente grandes y punteros NULL para comprobar estas validaciones ambas implementaciones superaron correctamente las seis pruebas del arnés
> 

---
**Firma digital:** [Usuario de GitHub]
