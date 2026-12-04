# Hito 3 · TAC y optimización

Estudiante: Cesar Renato Rivero Balam · Track C

## Implementación
Se agregó generación TAC para expresiones, asignaciones, declaraciones, bloques, if/else, while y print. El plegado se realiza antes de emitir instrucciones; cada temporal generado tiene un consumidor. Se conservan los modos anteriores.

## Verificación
Ejecutar `make clean && make`, `make test-hito1`, `make test-hito2`, `make test-hito3` y `python3 tests/propias/verificar_hito3.py`. Registrar aquí la salida real antes de entregar.

## Auditoría CREO
| Elemento | Contrato |
|---|---|
| C | C11, GCC, libc, compilador existente |
| R | TAC, temporales únicos, plegado y ausencia de temporales sin uso |
| E | Formato de gramatica.md y pruebas oficiales sin modificar |
| O | Salida TAC y código de retorno |

IA: ChatGPT propuso la implementación y pruebas propias. El estudiante debe ejecutar, revisar y explicar el código. Se verificaron las 15/15 pruebas oficiales en Ubuntu. Limitación: el TAC conserva nombres de variables y no distingue explícitamente variables sombreadas; no se implementó una pasada independiente de eliminación de código muerto.

## Resultados obtenidos

- Compilacion C11 sin advertencias.
- Hito 1: 4/4 pruebas superadas.
- Hito 2: 14/14 pruebas superadas.
- Hito 3: 15/15 pruebas superadas.
- Pruebas propias: 5/5 superadas.
- Pruebas oficiales sin modificaciones.

## Demostracion

./lenguajito tests/tac/01_folding.lj --tac

Resultado: print 10

./lenguajito tests/validos/04_while.lj --tac

Resultado: TAC con temporales, etiquetas y saltos.

## Resultados de verificacion local

- Hito 1: 4/4 pruebas superadas.
- Hito 2: 14/14 pruebas superadas.
- Hito 3: 15/15 pruebas superadas.
- Pruebas propias: 5/5 superadas.
- Compilacion sin advertencias.

## Correcciones finales

- Se corrigio el sombreado de variables en TAC.
- Se verificaron las instrucciones if/else y while.
- Se comprobo el plegado de constantes.
- Los temporales de los ejemplos tienen un uso.
- Hito 3: 15/15 pruebas superadas.
- Pruebas propias: 5/5 superadas.


## Optimizacion adicional del TAC

- Almacenamiento de instrucciones TAC antes de emitirlas.
- Eliminacion de temporales innecesarios.
- Simplificacion algebraica de multiplicaciones por cero.
- Conservacion de divisiones por posibles errores.
- Correccion de conflictos entre variables y temporales.
- Verificacion de 5/5 pruebas propias.
- Verificacion de 15/15 pruebas oficiales del Hito 3.

## Auditoria adicional de IA

Se utilizo IA para proponer la optimizacion y corregir
conflictos de nombres. Se verificaron los resultados
mediante compilacion y pruebas locales.

La eliminacion de codigo muerto se limita a temporales
sin uso cuya eliminacion es segura.
