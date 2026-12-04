# Entrega · Hito 1

**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531401
**Repositorio:** https://github.com/renato19955/tecnm-lenguajes-automatas-2
**Tag:** v0.1-hito1
**Fecha:** 2026-12-04

## 1. Qué funciona

Se implementó el analizador léxico y sintáctico
del lenguaje Lenguajito utilizando C.

- Reconocimiento de tokens.
- Declaración de variables.
- Asignación de expresiones.
- Precedencia de operadores.
- Generación del árbol sintáctico AST.
- Detección de errores sintácticos S01.

Comandos de comprobación:

    make -B
    make test-hito1
    ./lenguajito.exe tests/hito1/01_expresion.lj --tokens
    ./lenguajito.exe tests/hito1/01_expresion.lj --ast
    ./lenguajito.exe tests/hito1/04_invalida.lj --check

## 2. Qué no funciona (y por qué)

En el alcance original del Hito 1 quedaban pendientes
el análisis semántico completo, los ámbitos, la ejecución
de programas y la generación de código intermedio.

Estas funciones corresponden a los siguientes hitos.

## 3. Pruebas

Resultado de make test-hito1:

    Hito 1: 4/4 pruebas superadas

Pruebas oficiales:

- tests/hito1/01_expresion.lj: precedencia de operadores.
- tests/hito1/02_asignacion.lj: asignación de expresiones.
- tests/hito1/03_sin_init.lj: declaración sin inicialización.
- tests/hito1/04_invalida.lj: diagnóstico S01.

Pruebas propias adicionales: pendientes de verificar.

## 4. Reparto de trabajo

| Integrante | Archivos / etapas | Commits principales |
| --- | --- | --- |
| Cesar Renato Rivero Balam | src/compilador.c, compilación y pruebas | 7f4664d |
| Cesar Renato Rivero Balam | Documentación de avances | 1e484fe |
| Cesar Renato Rivero Balam | Actualización del README | ce5643b |
| Cesar Renato Rivero Balam | Documento de entrega PDF | 3fd4a9c |

## 5. Bitácora C-R-E-O (IA)

| Contexto | Rol | Especificación | Output | Verificación |
| --- | --- | --- | --- | --- |
| Compilador en C | Asistente de programación | Implementar análisis léxico y sintáctico | Código fuente | Compilación correcta |
| Expresiones | Asistente de revisión | Respetar precedencia de operadores | Árbol AST | Pruebas superadas |
| Diagnósticos | Asistente de depuración | Corregir la salida del error S01 | Diagnóstico compatible con el harness | 4/4 pruebas superadas |

## 6. Demo

Guion de demostración de 3 minutos:

- Mostrar los archivos del compilador.
- Compilar mediante make.
- Mostrar los tokens y el AST.
- Mostrar el diagnóstico S01.
- Ejecutar las cuatro pruebas oficiales.

- [ ] Demostración ensayada.
- [ ] Explicación del código preparada.

## Evidencia adicional

[Documento de entrega PDF](entrega_hito1.pdf)
