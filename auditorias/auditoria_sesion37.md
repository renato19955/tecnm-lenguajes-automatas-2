# Bitácora de Requerimientos y Auditoría IA — Sesión 37
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Integración de Pipeline del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam  
**Matrícula:** 24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Conexión de Frontend, TAC y Backend  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue generar correctamente las instrucciones en ensamblador x86-64, respetando la estructura del prólogo, cuerpo y epílogo de una función, además de controlar la capacidad del buffer para evitar desbordamientos de memoria
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Flujo modular completo sin fisuras |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de generación
de código ensamblador x86-64 para integrar
el backend de un compilador en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función emitir_funcion(),
respetando la firma del archivo api_sesion37.h.

Recibe el nombre de una función, su valor
de retorno, un buffer de salida y su capacidad.

Genera código ensamblador que incluya:

.text
.globl
Etiqueta de la función
pushq %rbp
movq %rsp, %rbp
movq con el valor de retorno en %rax
leave
ret

Cada instrucción debe terminar con
un salto de línea.

Utiliza snprintf() para calcular el espacio
necesario antes de escribir en el buffer.

Devuelve -1 cuando exista un puntero NULL,
capacidad inválida o espacio insuficiente.

Utiliza un buffer temporal para evitar
modificar la salida cuando ocurra un error.

Libera correctamente la memoria dinámica.

Devuelve 0 cuando la generación sea exitosa.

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
#include "api_sesion37.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estructura del codigo ensamblador. */
static const char formato_asm[] =
    ".text\n"
    ".globl %s\n"
    "%s:\n"
    "pushq %%rbp\n"
    "movq %%rsp, %%rbp\n"
    "movq $%d, %%rax\n"
    "leave\n"
    "ret\n";

/* Generar una funcion en ensamblador. */
int emitir_funcion(const char *nombre, int retorno,
                   char *salida, int cap) {

    /* Validar los parametros recibidos. */
    if (nombre == NULL || salida == NULL || cap <= 0)
        return -1;

    /* Calcular el espacio necesario. */
    int necesarios = snprintf(NULL, 0, formato_asm,
                              nombre, nombre, retorno);

    if (necesarios < 0 || necesarios >= cap)
        return -1;

    /* Reservar memoria temporal. */
    size_t tamano = (size_t)necesarios + 1;

    char *temporal = malloc(tamano);

    if (temporal == NULL)
        return -1;

    /* Generar el codigo ensamblador. */
    int escritos = snprintf(temporal, tamano,
                            formato_asm,
                            nombre, nombre, retorno);

    if (escritos != necesarios) {

        free(temporal);
        return -1;
    }

    /* Copiar el resultado al buffer de salida. */
    memcpy(salida, temporal, tamano);

    /* Liberar la memoria utilizada. */
    free(temporal);

    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de código fuente a ASM

### Salida del harness
```text
=== AUDITORIA SESION 37 - Conexion de Frontend, TAC y Backend ===
Caso                               esperado:              obtenido:              resultado
[ 1] emitir_funcion("main", 7)          esperado: 0            obtenido: 0            OK
[ 2] salida .globl main                 esperado: 1            obtenido: 1            OK
[ 3] salida pushq %rbp                  esperado: 1            obtenido: 1            OK
[ 4] salida movq $7, %rax               esperado: 1            obtenido: 1            OK
[ 5] emitir_funcion(NULL)               esperado: -1           obtenido: -1           OK
[ 6] buffer de 16 bytes                 esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion37.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código valida la capacidad del buffer, los punteros NULL y los errores de asignación de memoria sin embargo, no valida que el nombre de la función sea un identificador válido en ensamblador como mejora, se propone incorporar esta validación ambas implementaciones superaron correctamente las seis pruebas del harness
> 

---
**Firma digital:** [Usuario de GitHub]
