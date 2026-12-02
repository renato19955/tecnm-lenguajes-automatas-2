# Hito 2 — Sesión 20 (proyecto desde cero)

Implementación didáctica en C de un intérprete de expresiones enteras y sentencias.

## Compilar y probar

En Linux, Git Bash con GCC y Python 3, o MSYS2:

```sh
make
make test-hito2
./mini --run ejemplo.mini
```

En Windows con MinGW, si el ejecutable es `mini.exe`, el script de pruebas lo detecta automáticamente. En PowerShell se puede ejecutar `./mini.exe --run ejemplo.mini`.

## Sintaxis

- `let x = 3;` o `var x = 3;`: declarar variable
- `x = x + 1;`: asignar
- `print(x);`: imprimir entero
- `{ ... }`: ámbito anidado
- `if (cond) { ... } else { ... }`: condición
- `while (cond) { ... }`: bucle
- Operadores `+ - * / < > <= >= == != && || !` y paréntesis
- `//`: comentario de línea

## Diagnósticos

- `E01`: uso de variable no declarada o sin valor
- `E02`: redeclaración en el mismo ámbito
- `S01`: error de sintaxis (también división entre cero o límite de bucle)

## Importante

Las 14 pruebas incluidas son pruebas locales originales. No se ha comprobado compatibilidad con el harness oficial del docente, que puede exigir nombres de archivos, CLI, gramática, formato de errores o casos adicionales distintos. Para lograr 14/14 oficiales hay que ejecutar el test oficial y ajustar lo necesario.

Para crear la etiqueta solo después de verificar el proyecto y confirmar la entrega:

```sh
git init
git add .
git commit -m "Hito 2: sentencias, ambitos y diagnosticos"
git tag v0.2-hito2
```
