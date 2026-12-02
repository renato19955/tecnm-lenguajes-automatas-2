# Bitácora de Requerimientos y Auditoría IA — Sesión 33
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Derramamiento a Memoria (Spilling)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam 
**Matrícula:** 24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Manejo de pila ante agotamiento de registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue determinar cuántos valores deben enviarse a la pila cuando los registros disponibles son insuficientes, además de identificar el valor con el próximo uso más lejano y resolver correctamente los empates
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Instrucciones push/pop hacia stack frame |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo de derramamiento
a memoria para un compilador en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones ranuras_derrame()
y victima_desalojo(), respetando las firmas
del archivo api_sesion33.h.

Calcula las ranuras necesarias mediante
la diferencia entre los valores vivos
y los registros disponibles.

Si los valores vivos caben en los registros,
devuelve 0.

Valida cantidades negativas y devuelve 0.

Selecciona como víctima el valor que tenga
el próximo uso más lejano.

En caso de empate, conserva el índice menor.

Si el arreglo es NULL o su tamaño es menor
o igual a cero, devuelve -1.

Evita accesos fuera de los límites del arreglo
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
#include "api_sesion33.h"
#include <stddef.h>

/* Calcular las ranuras necesarias de derrame. */
int ranuras_derrame(int vivas, int registros) {

    /* Validar cantidades negativas. */
    if (vivas < 0 || registros < 0)
        return 0;

    return vivas > registros ?
           vivas - registros : 0;
}

/* Seleccionar el valor que debe ir a la pila. */
int victima_desalojo(const int *proximos, int n) {

    /* Validar el arreglo y su tamaño. */
    if (proximos == NULL || n <= 0)
        return -1;

    int victima = 0;

    /* Buscar el proximo uso mas lejano. */
    for (int i = 1; i < n; i++) {

        if (proximos[i] > proximos[victima]) {

            victima = i;
        }
    }

    return victima;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estrés con más de 10 variables activas

### Salida del harness
```text
=== AUDITORIA SESION 33 - Manejo de pila ante agotamiento de registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] ranuras_derrame(12, 8)             esperado: 4            obtenido: 4            OK
[ 2] ranuras_derrame(10, 8)             esperado: 2            obtenido: 2            OK
[ 3] ranuras_derrame(3, 8)              esperado: 0            obtenido: 0            OK
[ 4] victima_desalojo({1,9,4}, 3)       esperado: 1            obtenido: 1            OK
[ 5] victima_desalojo({2,2,2}, 3)       esperado: 0            obtenido: 0            OK
[ 6] victima_desalojo(NULL, 0)          esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion33.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados la comparación estricta mediante el operador > permite conservar el índice menor cuando existe un empate también se incorporaron validaciones para cantidades negativas y arreglos vacíos como mejora, se propone agregar pruebas con cero registros disponibles ambas implementaciones superaron correctamente las seis pruebas del arnés
> 

---
**Firma digital:** [Usuario de GitHub]
