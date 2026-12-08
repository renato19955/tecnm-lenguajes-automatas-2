# Bitácora de Requerimientos y Auditoría IA — Sesión 35
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Paso de Argumentos por Registro  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** [Nombre Completo]  
**Matrícula:** [No. de Control]  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo a registros RDI, RSI, RDX, RCX, R8, R9  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue asignar correctamente los argumentos enteros y flotantes a sus respectivos registros, respetando el orden establecido por la convención ABI System V y determinando cuáles deben enviarse a la pila cuando se agotan los registros disponibles
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Alineación de pila a 16 bytes |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de asignación
de argumentos a registros para un compilador
x86-64 utilizando lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones registro_argumento()
y en_pila(), respetando las firmas
del archivo api_sesion35.h.

Asigna los argumentos enteros y punteros
a los siguientes registros:

%rdi, %rsi, %rdx, %rcx, %r8 y %r9.

Asigna los argumentos flotantes a los
registros %xmm0 hasta %xmm7.

Utiliza índices independientes para los
argumentos enteros y flotantes.

Identifica los enteros mediante el tipo 'e'
y los flotantes mediante el tipo 'f'.

Devuelve "pila" cuando se agoten los
registros disponibles.

Devuelve "ninguno" cuando el índice
sea negativo o el tipo sea desconocido.

La función en_pila() debe calcular cuántos
argumentos exceden los registros disponibles.

Devuelve -1 cuando las cantidades sean
negativas o los flotantes superen el total.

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
#include "api_sesion35.h"

/* Asignar argumentos a registros. */
const char *registro_argumento(int indice, char tipo) {

    /* Registros para argumentos enteros. */
    static const char *enteros[] = {
        "%rdi",
        "%rsi",
        "%rdx",
        "%rcx",
        "%r8",
        "%r9"
    };

    /* Registros para argumentos flotantes. */
    static const char *flotantes[] = {
        "%xmm0",
        "%xmm1",
        "%xmm2",
        "%xmm3",
        "%xmm4",
        "%xmm5",
        "%xmm6",
        "%xmm7"
    };

    /* Validar indices negativos. */
    if (indice < 0)
        return "ninguno";

    /* Asignar registro para enteros. */
    if (tipo == 'e')
        return indice < 6 ? enteros[indice] : "pila";

    /* Asignar registro para flotantes. */
    if (tipo == 'f')
        return indice < 8 ? flotantes[indice] : "pila";

    return "ninguno";
}

/* Calcular argumentos enviados a la pila. */
int en_pila(int total, int flotantes) {

    /* Validar cantidades incorrectas. */
    if (total < 0 || flotantes < 0 || flotantes > total)
        return -1;

    int enteros = total - flotantes;

    /* Calcular exceso de argumentos enteros. */
    int exceso_enteros = enteros > 6 ?
                         enteros - 6 : 0;

    /* Calcular exceso de argumentos flotantes. */
    int exceso_flotantes = flotantes > 8 ?
                           flotantes - 8 : 0;

    return exceso_enteros + exceso_flotantes;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Funciones con múltiples parámetros

### Salida del harness
```text
=== AUDITORIA SESION 35 - Mapeo a registros RDI, RSI, RDX, RCX, R8, R9 ===
Caso                               esperado:              obtenido:              resultado
[ 1] registro_argumento(0, 'e')         esperado: %rdi         obtenido: %rdi         OK
[ 2] registro_argumento(5, 'e')         esperado: %r9          obtenido: %r9          OK
[ 3] registro_argumento(3, 'f')         esperado: %xmm3        obtenido: %xmm3        OK
[ 4] registro_argumento(6, 'e')         esperado: pila         obtenido: pila         OK
[ 5] en_pila(8, 0)                      esperado: 2            obtenido: 2            OK
[ 6] en_pila(7, 3)                      esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion35.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código incorpora validaciones para índices negativos, tipos desconocidos y cantidades incorrectas de argumentos como mejora, se propone agregar una prueba con más de ocho argumentos flotantes para comprobar su asignación a la pila ambas implementaciones superaron correctamente las seis pruebas del harness.
> 

---
**Firma digital:** [Usuario de GitHub]
