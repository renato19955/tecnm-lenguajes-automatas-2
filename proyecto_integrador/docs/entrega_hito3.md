# Entrega · Hito 3

**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531401
**Track:** C
**Repositorio:** https://github.com/renato19955/tecnm-lenguajes-automatas-2
**Tag:** v0.3-hito3
**Fecha:** 2026-12-04

## 1. Qué funciona

- Generación de código de tres direcciones (TAC).
- Expresiones y asignaciones.
- Condicionales if/else y ciclos while.
- Temporales únicos.
- Plegado de constantes.
- Eliminación de temporales sin uso.
- Manejo de variables en ámbitos anidados.
- Generación adicional de ensamblador x86-64.

Comandos de comprobación:

    make clean && make
    make test
    make test-hito3
    ./lenguajito tests/tac/01_folding.lj --tac
    ./lenguajito tests/validos/04_while.lj --tac

## 2. Qué no funciona y por qué

El modo --run todavía utiliza el intérprete.
La ejecución automática del binario corresponde
al Hito 4.

El análisis de inicialización en todas las rutas
posibles todavía requiere mejoras.

La eliminación de código muerto conserva divisiones
por sus posibles errores de ejecución.

## 3. Pruebas

Resultados comprobados en Ubuntu:

    Hito 1: 4/4 pruebas superadas
    Hito 2: 14/14 pruebas superadas
    Hito 3: 15/15 pruebas superadas
    todos: 20/20 pruebas superadas
    5/5 pruebas propias superadas
    9/9 binarios correctos

Pruebas propias:

- tests/propias/hito3_plegado.lj: constantes.
- tests/propias/hito3_control.lj: condicionales y ciclos.
- tests/propias/hito3_unario.lj: negación.
- tests/propias/hito3_dce.lj: temporales innecesarios.
- tests/propias/hito3_temporal.lj: conflicto de nombres.

Las pruebas oficiales no fueron modificadas.

## 4. Reparto de trabajo

| Integrante | Archivos y etapas | Commits |
| --- | --- | --- |
| Cesar Renato Rivero Balam | src/compilador.c y TAC | 5e5089c |
| Cesar Renato Rivero Balam | Documentación y avances | e0fbeeb |
| Cesar Renato Rivero Balam | Ámbitos y sombreado | af61f8e |
| Cesar Renato Rivero Balam | Optimización y pruebas | 1bda7b4 |

## 5. Bitácora C-R-E-O (IA)

| Contexto | Rol | Especificación | Output | Auditoría |
| --- | --- | --- | --- | --- |
| Compilador C11 | Asistente de programación | Generar TAC | Código C | 15/15 pruebas |
| Optimización | Asistente técnico | Plegar constantes | TAC optimizado | Pruebas propias correctas |
| Temporales | Asistente de revisión | Eliminar temporales sin uso | Pasada DCE | Se conservaron divisiones |
| Ámbitos | Asistente de depuración | Evitar conflictos de nombres | Alias internos | Pruebas de sombreado |
| Ensamblador | Asistente de programación | Generar x86-64 desde TAC | Código AT&T | Se corrigieron etiquetas faltantes y se verificaron 9 binarios |

Se utilizó ChatGPT para proponer código y correcciones.
Las pruebas fueron ejecutadas por el estudiante en Ubuntu.
La revisión y explicación personal del código forman
parte de la preparación de la demostración.

## 6. Demo

Guion de tres minutos:

- Mostrar el código fuente.
- Compilar el proyecto.
- Ejecutar las pruebas generales.
- Explicar el plegado de constantes.
- Mostrar el TAC de un ciclo while.
- Explicar la eliminación de temporales.

Demostración ante el docente: pendiente.


## Evidencias TAC

### tests/tac/01_folding.lj

Programa original:

```c
print(2 * 3 + 4);

```

TAC optimizado:

```text
print 10
```

### tests/validos/04_while.lj

Programa original:

```c
int i = 0;
while (i < 3) {
    print(i);
    i = i + 1;
}

```

TAC optimizado:

```text
i = 0
L1:
_t0 = i < 3
ifFalso _t0 goto L2
print i
_t1 = i + 1
i = _t1
goto L1
L2:
```

## Comparación de optimización

### Plegado de constantes

Antes de optimizar (representación teórica):

    _t0 = 2 * 3
    _t1 = _t0 + 4
    print _t1

Después de optimizar (resultado comprobado):

    print 10

### Eliminación de temporales

Antes de optimizar (representación teórica):

    x = 5
    y = 3
    _t0 = x + y
    _t1 = _t0 * 0
    print _t1

Después de optimizar:

x = 5
y = 3
print 0

## Corrección del 7 de diciembre de 2026

Se reorganizó el código fuente para separar las etapas del compilador:

- src/tac.c: generación de TAC, temporales, plegado de constantes y eliminación de código muerto.
- src/codegen.c: generación de ensamblador x86-64.
- src/interno.h: declaraciones compartidas.
- src/compilador.c: coordinación de las etapas.
- Se corrigió el operador unario positivo en TAC.

### Resultados de verificación

- Pruebas generales: 20/20.
- Hito 1: 4/4.
- Hito 2: 14/14.
- Hito 3: 15/15.
- Pruebas propias anteriores: 5/5.

### Auditoría C-R-E-O de la corrección

- Contexto: compilador Lenguajito en C11.
- Rol: asistencia técnica para modularización.
- Especificación: separar TAC y backend sin romper las pruebas.
- Output: módulos independientes y corrección del operador positivo.
- Auditoría: se comprobó la compilación y las pruebas antes de publicar.
