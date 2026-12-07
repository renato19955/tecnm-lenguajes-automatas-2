# Proyecto Integrador · Lenguajito

Empieza por la **[guía del proyecto](docs/guia-proyecto.md)**: explica cómo se
trabaja, qué se entrega en cada hito y cómo se evalúa.

- Reglas y rúbrica: [`../PROYECTO.md`](../PROYECTO.md)
- Lenguaje, AST, diagnósticos y TAC: [`docs/gramatica.md`](docs/gramatica.md)
- Avances: [`docs/avances.md`](docs/avances.md)
- Pruebas: [`tests/`](tests/)

```bash
make            # construye ./lenguajito
make test       # ejecuta las pruebas del curso
make test-hito1 # solo las del Hito 1
```

## Hito 1 - Sesion 10

**Estudiante:** Cesar Renato Rivero Balam
**Matricula:** 24531401
**Track:** C

### Funcionalidades implementadas

- Analisis lexico mediante --tokens.
- Analisis sintactico mediante --ast.
- Reconocimiento de declaraciones y asignaciones.
- Precedencia de operaciones aritmeticas.
- Diagnosticos mediante --check.

### Resultados

- Compilacion: make -B
- Verificacion: make test-hito1
- Resultado: 4/4 pruebas superadas.
- Etiqueta: v0.1-hito1

### Funcionalidades pendientes

- Tabla de simbolos y ambitos.
- Ejecucion de programas mediante --run.
- Funcionalidades correspondientes al Hito 2.


## Hito 2 - Sentencias, ambitos y diagnosticos

- [Codigo y proyecto Hito 2](hito2/)
- [Documentacion de avances](hito2/docs/avances.md)
- [Pruebas realizadas](hito2/docs/pruebas.md)
- [Registro de uso de IA](hito2/docs/uso_ia.md)
- [Pruebas validas](hito2/pruebas/validos/)
- [Pruebas invalidas](hito2/pruebas/invalidos/)
- [Evidencia de resultados](hito2/docs/resultado_local.txt)

Resultado local comprobado: 14/14.

### Compilacion y ejecucion

    cd hito2
    make
    make test-hito2
    ./mini --run ejemplo.mini

## Hito 2 - Analisis semantico y ejecucion

Implementacion ubicada en src/compilador.c.

Funcionalidades:
- Tabla de simbolos y ambitos.
- Declaracion y asignacion de variables.
- Condicionales if/else y ciclos while.
- Diagnosticos E01, E02, E04 y S01.

Verificacion:

    make
    make test-hito1 PYTHON=python3
    make test-hito2 PYTHON=python3

Resultados:
- Hito 1: 4/4 pruebas superadas.
- Hito 2: 14/14 pruebas superadas.

Documento de entrega: docs/entrega_hito2.md
Pruebas adicionales: tests/propias/


## Hito 3 · Sesión 30

### Funcionalidades

- Generación de TAC.
- Temporales únicos.
- Plegado de constantes.
- Eliminación de temporales sin uso.
- Condicionales, ciclos y ámbitos.
- Generación adicional de ensamblador x86-64.

### Verificación

    make clean && make
    make test
    make test-hito3
    python3 tests/propias/verificar_hito3.py

### Resultados

- Pruebas generales: 20/20.
- Hito 3: 15/15.
- Pruebas propias: 5/5.
- Binarios ELF verificados: 9/9.

### Pendientes

- Ejecución automática del binario mediante --run.
- Demostración ante el docente.

### Entrega

- [Documento oficial](docs/entrega_hito3.md)
- [Avances](docs/avances.md)
- Etiqueta: v0.3-hito3

### Actualización del Hito 3 - 07/12/2026

El generador TAC se encuentra en src/tac.c y el backend
de ensamblador en src/codegen.c.

Se corrigió el operador unario positivo y se conservaron
las correcciones semánticas del Hito 2.

Resultados: 20/20 generales, Hito 1 4/4,
Hito 2 14/14 y Hito 3 15/15.
