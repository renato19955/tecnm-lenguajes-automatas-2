# Bitácora de Requerimientos y Auditoría IA — Sesión 38
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Enlace y Creación de Binarios ELF  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam 
**Matrícula:**  24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Llamada a ensamblador as y enlazador gcc  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue calcular correctamente el código de salida de un programa utilizando únicamente ocho bits, además de recorrer la tabla de símbolos e identificar aquellos que permanecen indefinidos sin realizar accesos fuera de los límites de la cadena
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Generación de binario ejecutable nativo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo relacionado
con el enlace y la creación de binarios
ejecutables ELF en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones codigo_salida()
y simbolos_sin_resolver(), respetando
las firmas del archivo api_sesion38.h.

La función codigo_salida() debe obtener
los ocho bits inferiores del valor
de retorno de main mediante la máscara 0xFF.

Considera valores negativos y mayores a 255.

La función simbolos_sin_resolver() debe
recorrer una tabla de símbolos y contar
únicamente los tokens terminados en ":U".

Los símbolos terminados en ":T" representan
símbolos definidos y no deben contarse.

Devuelve 0 cuando la tabla sea NULL o vacía.

Considera los espacios en blanco como
separadores de símbolos.

Evita desbordamientos del contador
mediante la validación de INT_MAX.

No utilices memoria dinámica ni realices
accesos fuera de los límites de la cadena.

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
#include "api_sesion38.h"
#include <stddef.h>
#include <ctype.h>
#include <limits.h>

/* Obtener el codigo de salida de 8 bits. */
int codigo_salida(int retorno_main) {

    return (int)((unsigned int)retorno_main & 0xFFu);
}

/* Identificar un simbolo indefinido. */
static int es_indefinido(char anterior, char ultimo) {

    return anterior == ':' && ultimo == 'U';
}

/* Contar los simbolos sin resolver. */
int simbolos_sin_resolver(const char *tabla) {

    /* Validar el puntero recibido. */
    if (tabla == NULL)
        return 0;

    int total = 0;

    char anterior = '\0';
    char ultimo = '\0';

    /* Recorrer la tabla de simbolos. */
    for (const char *p = tabla; ; p++) {

        if (*p == '\0' ||
            isspace((unsigned char)*p)) {

            if (es_indefinido(anterior, ultimo)) {

                /* Evitar desbordamientos. */
                if (total == INT_MAX)
                    return INT_MAX;

                total++;
            }

            anterior = '\0';
            ultimo = '\0';

            if (*p == '\0')
                break;

        } else {

            anterior = ultimo;
            ultimo = *p;
        }
    }

    return total;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Comprobación de código de salida ($?)

### Salida del harness
```text
=== AUDITORIA SESION 38 - Llamada a ensamblador as y enlazador gcc ===
Caso                               esperado:              obtenido:              resultado
[ 1] codigo_salida(42)                  esperado: 42           obtenido: 42           OK
[ 2] codigo_salida(256)                 esperado: 0            obtenido: 0            OK
[ 3] codigo_salida(-1)                  esperado: 255          obtenido: 255          OK
[ 4] simbolos_sin_resolver("printf:U malloc:U main:T") esperado: 2            obtenido: 2            OK
[ 5] simbolos_sin_resolver("")          esperado: 0            obtenido: 0            OK
[ 6] simbolos_sin_resolver("main:T")    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion38.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código utiliza una máscara binaria para limitar el código de salida a ocho bits e incorpora validaciones para punteros NULL y desbordamientos del contador como mejora, se propone agregar pruebas con múltiples espacios, tabulaciones y símbolos con terminaciones incorrectas ambas implementaciones superaron correctamente las seis pruebas del harness
> 

---
**Firma digital:** [Usuario de GitHub]
