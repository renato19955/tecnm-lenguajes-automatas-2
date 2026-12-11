# Avances del proyecto

**Equipo:** Cesar Renato Rivero Balam
**Repositorio:** https://github.com/renato19955/tecnm-lenguajes-automatas-2
**Tag de entrega previsto:** v1.0-hito4

Completa una sección antes de cada clase de avance. Tres bullets y el commit.

---

## Avance 0 · Sesión 05 · Hito 0

1. **Qué compila hoy** (comando exacto):
2. **Qué falla y por qué**:
3. **Qué sigue**:
4. **Commit**:

---

## Avance 1 · Sesión 08

1. **Qué compila hoy** (comando exacto):
2. **Qué falla y por qué**:
3. **Qué sigue**:
4. **Commit**:

---

## Avance 2 · Sesión 15

1. **Qué compila hoy** (comando exacto):
2. **Qué falla y por qué**:
3. **Qué sigue**:
4. **Commit**:

---

## Avance 3 · Sesión 25

1. **Qué compila hoy** (comando exacto):
2. **Qué falla y por qué**:
3. **Qué sigue**:
4. **Commit**:

---

## Avance 4 · Sesión 35

1. **Qué compila hoy** (comando exacto):
2. **Qué falla y por qué**:
3. **Qué sigue**:
4. **Commit**:

## Resultados del Hito 1 - Sesion 10

Estudiante: Cesar Renato Rivero Balam
Matricula: 24531401
Track: C

### Funcionalidades implementadas

- Analizador lexico (--tokens).
- Analizador sintactico (--ast).
- Diagnosticos de errores (--check).
- Evaluacion de expresiones.
- Reconocimiento de declaraciones y asignaciones.

### Comprobacion

Comando de compilacion: make -B
Comando de pruebas: make test-hito1
Resultado: 4/4 pruebas superadas.

### Control de versiones

Commit: 7f4664d
Etiqueta: v0.1-hito1

### Conclusion

Se completo el Hito 1 correctamente, superando
las cuatro pruebas oficiales del compilador.


## Hito 2 - 04/12/2026

Se integro el analisis semantico y la ejecucion
en src/compilador.c.

Resultados:
- Hito 1: 4/4.
- Hito 2: 14/14.
- Cuatro pruebas propias agregadas.
- Documento de entrega elaborado.

Pendiente: mejorar el analisis de inicializacion
en todas las rutas posibles.

## Avance 3 · Sesión 25 (registro retrospectivo)

1. Qué compila: `make clean && make`.
2. Qué fallaba: modo --tac pendiente (14/15 antes del cambio).
3. Qué sigue: verificar TAC, pruebas y etiqueta.
4. Commit: 5e5089c

## Cierre del Hito 3 - 2026-12-04

- Qué compila: compilador C11 sin advertencias.
- Qué se corrigió: optimización TAC y etiquetas de ensamblador.
- Qué sigue: demostración y evaluación del docente.
- Commit de referencia del Avance 3: 5e5089c.
- Pruebas generales: 20/20.
- Pruebas Hito 3: 15/15.
- Pruebas propias: 5/5.
- Binarios ELF: 9/9.

Registro retrospectivo de los avances y correcciones.


## Avance 4 · Sesión 35 (registro retrospectivo)

Fecha de registro: 2026-12-11.

1. Qué compila: `make clean && make`.
2. Qué fallaba: --run todavía utilizaba un intérprete.
3. Qué sigue: publicación y demostración final.
4. Commit de implementación: a6d9d39.

## Cierre del Hito 4 · Sesión 40

- Backend x86-64 con sintaxis AT&T.
- Ejecución nativa mediante as y GCC.
- Binario ELF64 comprobado.
- Hito 1: 4/4.
- Hito 2: 14/14.
- Hito 3: 15/15.
- Hito 4: 16/16.
- Pruebas generales: 20/20.
- Pruebas propias Hito 4: 5/5.
- Demostración ante el docente pendiente.
