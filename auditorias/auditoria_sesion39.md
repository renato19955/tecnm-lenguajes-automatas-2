# Bitácora de Requerimientos y Auditoría IA — Sesión 39
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Auditoría de Rendimiento y Memoria  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam 
**Matrícula:**  24531401  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Inspección de tiempos y fugas de memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue calcular correctamente la cantidad de bloques de memoria necesarios, evitando desbordamientos aritméticos, además de identificar las reservas que permanecen sin liberar y detectar operaciones de liberación inconsistentes
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Compilador sin memory leaks en Heap |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de auditoría
de rendimiento y administración de memoria
para un compilador utilizando lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones bloques_arena()
y fugas_en_log(), respetando las firmas
del archivo api_sesion39.h.

La función bloques_arena() debe calcular
la cantidad de bloques necesarios para
almacenar un conjunto de objetos.

Redondea el resultado hacia arriba.

Utiliza variables long long para evitar
desbordamientos aritméticos intermedios.

Devuelve -1 cuando los parámetros sean
inválidos o el resultado supere INT_MAX.

La función fugas_en_log() debe analizar
una cadena de eventos separados por espacios.

El carácter 'm' representa una reserva
de memoria y 'f' una liberación.

Devuelve la cantidad de reservas pendientes.

Devuelve -1 cuando existan liberaciones
sin reservas previas, tokens inválidos,
punteros NULL o desbordamientos.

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
#include "api_sesion39.h"
#include <stddef.h>
#include <ctype.h>
#include <limits.h>

/* Calcular los bloques de memoria necesarios. */
int bloques_arena(int objetos, int tamano, int bloque) {

    /* Validar los parametros recibidos. */
    if (objetos < 0 || tamano <= 0 || bloque <= 0)
        return -1;

    /* Calcular el total de bytes. */
    long long bytes = (long long)objetos * tamano;

    /* Redondear hacia arriba. */
    long long resultado =
        (bytes + bloque - 1) / bloque;

    /* Evitar desbordamientos. */
    return resultado > INT_MAX ? -1 : (int)resultado;
}

/* Procesar las reservas y liberaciones. */
static int procesar_evento(char evento, int *vivas) {

    switch (evento) {

        case 'm':

            if (*vivas == INT_MAX)
                return -1;

            (*vivas)++;
            return 0;

        case 'f':

            if (*vivas == 0)
                return -1;

            (*vivas)--;
            return 0;

        default:
            return -1;
    }
}

/* Identificar reservas de memoria sin liberar. */
int fugas_en_log(const char *log) {

    /* Validar el puntero recibido. */
    if (log == NULL)
        return -1;

    int vivas = 0;
    const char *p = log;

    /* Recorrer la bitacora de eventos. */
    while (*p != '\0') {

        if (isspace((unsigned char)*p)) {

            p++;
            continue;
        }

        char evento = *p++;

        /* Validar que el token sea correcto. */
        if (*p != '\0' &&
            !isspace((unsigned char)*p))
            return -1;

        /* Procesar la reserva o liberacion. */
        if (procesar_evento(evento, &vivas) == -1)
            return -1;
    }

    return vivas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de programas largos

### Salida del harness
```text
=== AUDITORIA SESION 39 - Inspeccion de tiempos y fugas de memoria ===
Caso                               esperado:              obtenido:              resultado
[ 1] bloques_arena(1000, 32, 4096)      esperado: 8            obtenido: 8            OK
[ 2] bloques_arena(10, 32, 1024)        esperado: 1            obtenido: 1            OK
[ 3] bloques_arena(0, 32, 4096)         esperado: 0            obtenido: 0            OK
[ 4] fugas_en_log("m f")                esperado: 0            obtenido: 0            OK
[ 5] fugas_en_log("m m f")              esperado: 1            obtenido: 1            OK
[ 6] fugas_en_log("f")                  esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion39.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código incorpora validaciones para parámetros incorrectos, desbordamientos, tokens inválidos y liberaciones sin reservas previas como mejora, se propone agregar pruebas con bitácoras extensas, bloques de tamaño cero y eventos desconocidos ambas implementaciones superaron correctamente las seis pruebas del harness
> 

---
**Firma digital:** [Usuario de GitHub]
