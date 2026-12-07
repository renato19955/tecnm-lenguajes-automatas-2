# Entrega · Hito 2

**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531401
**Repositorio:** https://github.com/renato19955/tecnm-lenguajes-automatas-2
**Tag:** v0.2-hito2
**Fecha:** 2026-12-04

## 1. Qué funciona

Se implementó el análisis semántico y la ejecución
de programas del lenguaje Lenguajito.

- Tabla de símbolos.
- Declaración y asignación de variables.
- Bloques anidados y sombreado.
- Condicionales if y else.
- Ciclos while.
- Operaciones aritméticas y comparaciones.
- Diagnósticos E01, E02, E04 y S01.

Comandos de comprobación:

    make
    make test-hito2 PYTHON=python3
    ./lenguajito tests/validos/08_anidado.lj --run

## 2. Qué no funciona

El análisis de inicialización en todas las rutas
posibles todavía tiene limitaciones.

La generación de TAC y ensamblador corresponde
a los siguientes hitos.

## 3. Pruebas

Resultados oficiales:

    Hito 1: 4/4 pruebas superadas
    Hito 2: 14/14 pruebas superadas

Pruebas propias:

- tests/propias/hito2_ambitos.lj: sombreado.
- tests/propias/hito2_ciclo.lj: ciclos while.
- tests/propias/hito2_rama.lj: error E01 en ramas.
- tests/propias/hito2_sin_valor.lj: inicialización.

## 4. Reparto de trabajo

| Integrante | Archivos / etapas | Commits |
| --- | --- | --- |
| Cesar Renato Rivero Balam | src/compilador.c, pruebas y documentación | Integración del Hito 2 |

## 5. Bitácora C-R-E-O (IA)

| Contexto | Rol | Especificación | Output | Verificación |
| --- | --- | --- | --- | --- |
| Compilador en C | Asistente de programación | Implementar análisis semántico | Código integrado en src | Compilación correcta |
| Pruebas oficiales | Asistente de revisión | Conservar las pruebas originales | Hito 2 aprobado | 14/14 pruebas |
| Diagnósticos | Asistente de depuración | Detectar variables no declaradas y sin inicializar | Correcciones semánticas | Pruebas adicionales ejecutadas |

## 6. Demo

- [ ] Preparar demostración de 3 minutos.
- [ ] Explicar tabla de símbolos y ámbitos.
- [ ] Mostrar ejecución y diagnósticos.
- [ ] Mostrar las 14 pruebas oficiales superadas.

## 7. Correcciones del 7 de diciembre de 2026

- Separacion del analisis semantico en src/semantica.c.
- Interfaces compartidas en src/interno.h.
- Deteccion de variables sin inicializar en ramas y ciclos.
- Soporte del operador unario positivo.
- Validacion de llaves obligatorias.
- Recuperacion basica de multiples errores sintacticos.
- Limite de 20 diagnosticos.
- Ocho pruebas adicionales con resultados esperados.

Resultados verificados:

- Hito 1: 4/4.
- Hito 2: 14/14.
- Pruebas nuevas: 8/8.

El analisis de inicializacion utiliza un criterio conservador
para las ramas y los ciclos.
