# Bitácora de Requerimientos y Auditoría IA — Sesión 34
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Marco de Pila y Prólogo/Epílogo  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** [Nombre Completo]  
**Matrícula:** [No. de Control]  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Configuración de punteros RBP y RSP  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue calcular el tamaño del marco de pila considerando las variables locales y los registros preservados, garantizando una alineación de 16 bytes y evitando desbordamientos aritméticos
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Convención de llamada ABI System V |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un módulo para administrar
el marco de pila de funciones en arquitectura
x86-64 utilizando lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa las funciones marco_alineado()
y epilogo(), respetando las firmas
del archivo api_sesion34.h.

Calcula el tamaño mínimo del marco de pila
considerando los bytes de variables locales
y los registros callee-saved.

Cada registro preservado ocupa 8 bytes.

Garantiza una alineación de 16 bytes
siguiendo la convención ABI System V.

Devuelve -1 cuando las cantidades sean
negativas o exista un desbordamiento.

La función epilogo() debe devolver
exactamente la cadena "leave; ret".

Utiliza variables de tipo long long
para evitar desbordamientos intermedios.

No utilices memoria dinámica.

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
#include "api_sesion34.h"
#include <limits.h>

/* Calcular el tamaño alineado del marco de pila. */
int marco_alineado(int locales, int callee_saved) {

    /* Validar cantidades negativas. */
    if (locales < 0 || callee_saved < 0)
        return -1;

    /* Calcular los bytes de registros preservados. */
    long long guardados = 8LL * callee_saved;

    /* Calcular el espacio total necesario. */
    long long total = locales + guardados;

    /* Alinear el espacio a 16 bytes. */
    long long alineado = ((total + 15) / 16) * 16;

    /* Obtener el tamaño del marco. */
    long long marco = alineado - guardados;

    /* Evitar desbordamientos. */
    if (marco > INT_MAX)
        return -1;

    return (int)marco;
}

/* Devolver la secuencia compacta del epilogo. */
const char *epilogo(void) {

    return "leave; ret";
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Preservación de registros Callee-Saved

### Salida del harness
```text
=== AUDITORIA SESION 34 - Configuracion de punteros RBP y RSP ===
Caso                               esperado:              obtenido:              resultado
[ 1] marco_alineado(0, 0)               esperado: 0            obtenido: 0            OK
[ 2] marco_alineado(8, 0)               esperado: 16           obtenido: 16           OK
[ 3] marco_alineado(24, 0)              esperado: 32           obtenido: 32           OK
[ 4] marco_alineado(8, 1)               esperado: 8            obtenido: 8            OK
[ 5] marco_alineado(-1, 0)              esperado: -1           obtenido: -1           OK
[ 6] epilogo()                          esperado: leave; ret   obtenido: leave; ret   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion34.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados el código utiliza variables long long y valida el límite INT_MAX para prevenir desbordamientos como mejora, se propone realizar pruebas adicionales con cantidades extremadamente grandes y registros negativos ambas implementaciones superaron correctamente las seis pruebas del harness
> 

---
**Firma digital:** [Usuario de GitHub]
