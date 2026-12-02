# Bitácora de Requerimientos y Auditoría IA — Sesión 29
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Dead Code Elimination  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Cesar Renato Rivero Balam 
**Matrícula:**  24531401
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Detección de código inalcanzable  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue identificar las instrucciones inalcanzables después de un GOTO o RETURN, conservando las etiquetas y compactando el arreglo sin alterar el orden de las instrucciones válidas ni utilizar memoria adicional
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Análisis de flujo tras retornos y gotos |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy desarrollando un optimizador de código
de tres direcciones (TAC) en lenguaje C.

Rol:
Actúa como ingeniero de software especializado
en sistemas y compiladores.

Especificación:
Implementa la función eliminar_muerto(),
respetando la firma de api_sesion29.h.

Recibe un arreglo de instrucciones de
64 caracteres por fila y su tamaño.

Identifica las instrucciones GOTO y RETURN.

Elimina las instrucciones posteriores
a estos terminadores hasta encontrar
una nueva etiqueta.

Conserva las etiquetas terminadas en dos puntos,
los saltos y las instrucciones alcanzables.

Compacta las instrucciones en el mismo arreglo,
manteniendo su orden original.

Devuelve la cantidad de instrucciones restantes.

Si el arreglo es NULL o su tamaño es menor
o igual a cero, devuelve 0.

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
#include "api_sesion29.h"
#include <string.h>
#include <ctype.h>

/* Identificar si una instruccion es una etiqueta. */
static int es_etiqueta(const char *linea) {

    size_t longitud = strlen(linea);

    return longitud > 0 &&
           linea[longitud - 1] == ':';
}

/* Identificar saltos y retornos. */
static int es_terminador(const char *linea) {

    if (strncmp(linea, "GOTO", 4) == 0 &&
        (linea[4] == '\0' ||
         isspace((unsigned char)linea[4]))) {

        return 1;
    }

    if (strncmp(linea, "RETURN", 6) == 0 &&
        (linea[6] == '\0' ||
         isspace((unsigned char)linea[6]))) {

        return 1;
    }

    return 0;
}

/* Eliminar instrucciones inalcanzables. */
int eliminar_muerto(char lineas[][64], int n) {

    if (lineas == NULL || n <= 0)
        return 0;

    int destino = 0;
    int muerto = 0;

    for (int i = 0; i < n; i++) {

        /* Una etiqueta termina la zona muerta. */
        if (es_etiqueta(lineas[i]))
            muerto = 0;

        /* Ignorar instrucciones inalcanzables. */
        if (muerto)
            continue;

        int termina = es_terminador(lineas[i]);

        /* Compactar el arreglo original. */
        if (destino != i)
            memmove(lineas[destino], lineas[i], 64);

        destino++;

        /* Activar la eliminacion de codigo muerto. */
        if (termina)
            muerto = 1;
    }

    return destino;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Eliminación de bloques inalcanzables

### Salida del harness
```text
=== AUDITORIA SESION 29 - Eliminacion de codigo inalcanzable ===
Caso                               esperado:              obtenido:              resultado
[ 1] tras GOTO: nuevo tamano            esperado: 4            obtenido: 4            OK
[ 2] tras GOTO: etiqueta viva           esperado: L1:          obtenido: L1:          OK
[ 3] tras RETURN: nuevo tamano          esperado: 4            obtenido: 4            OK
[ 4] tras RETURN: etiqueta viva         esperado: L5:          obtenido: L5:          OK
[ 5] sin codigo muerto                  esperado: 3            obtenido: 3            OK
[ 6] lista vacia                        esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion29.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no omitió ningún caso borde de los evaluados sin embargo, detecté que las instrucciones con espacios al inicio podrían impedir el reconocimiento de GOTO y RETURN como mejora, se propone ignorar estos espacios antes de realizar la comparación ambas implementaciones superaron correctamente las seis pruebas del arnés
> 

---
**Firma digital:** [Usuario de GitHub]
