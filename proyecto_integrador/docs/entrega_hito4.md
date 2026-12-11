# Entrega · Hito 4

**Materia:** Lenguajes y Autómatas II (SCD-1016)
**Estudiante:** Cesar Renato Rivero Balam
**Matrícula:** 24531401
**Docente:** MCC. Iván Márquez Larios
**Track:** C
**Proyecto:** Lenguajito
**Repositorio:** https://github.com/renato19955/tecnm-lenguajes-automatas-2
**Tag:** v1.0-hito4
**Etiqueta final:** v1.0-final
**Fecha:** 2026-12-11

## 1. Qué funciona

- Generación de ensamblador x86-64 con sintaxis AT&T.
- Secciones .text, .rodata y .bss.
- Declaración global de main.
- Prólogo, cuerpo y epílogo.
- Operaciones aritméticas y comparaciones.
- Condicionales, ciclos y ámbitos anidados.
- Plegado de constantes y eliminación de temporales.
- Ejecución nativa del binario mediante --run.
- Ensamblado con GNU as y enlace con GCC.
- Generación de ejecutables ELF64.

### Comandos de comprobación

    make clean && make
    make test
    make test-hito4
    ./lenguajito tests/validos/01_suma.lj --run

Resultado esperado: 7.

### Arquitectura

- compilador.c: coordinación, análisis léxico y sintáctico.
- semantica.c: validación semántica.
- tac.c: representación intermedia y optimización.
- codegen.c: generación de ensamblador.
- ejecutor.c: ensamblado, enlace y ejecución nativa.
- interno.h: declaraciones compartidas.
- main.c: interfaz de comandos.

### Flujo de ejecución

Código fuente -> análisis -> TAC optimizado ->
ensamblador AT&T -> as -> GCC -> ELF -> ejecución.

El modo --run utiliza fork, execvp y waitpid
para ejecutar las herramientas y el binario generado.
No utiliza el intérprete anterior.

## 2. Qué no funciona y por qué

La implementación fue verificada en Ubuntu WSL x86-64.

La ejecución nativa requiere GNU as y GCC instalados.
No se garantiza compatibilidad con Windows nativo
ni con arquitecturas diferentes de x86-64.

No se han comprobado exhaustivamente todos los
casos extremos de aritmética y división.

La herramienta opcional strace no estaba instalada.
Se comprobó la dependencia del ensamblador mediante
una ejecución con PATH sin herramientas disponibles.

## 3. Pruebas

Resultados comprobados:

    Hito 1: 4/4 pruebas superadas
    Hito 2: 14/14 pruebas superadas
    Hito 3: 15/15 pruebas superadas
    Hito 4: 16/16 pruebas superadas
    todos: 20/20 pruebas superadas
    Hito 4 propias: 5/5

Pruebas propias:

- pruebas_hito4/aritmetica.lj: operaciones básicas.
- pruebas_hito4/identificadores.lj: nombres de variables.
- pruebas_hito4/ambitos.lj: sombreado de variables.
- pruebas_hito4/anidamiento.lj: estructuras de control.
- pruebas_hito4/optimizacion.lj: optimización TAC.

Verificador independiente:

    python3 pruebas_hito4/verificar.py

Las pruebas oficiales no fueron modificadas.

### Evidencia ELF

    file entrega_hito4/programa
    readelf -h entrega_hito4/programa
    ./entrega_hito4/programa

Formato comprobado: ELF64, x86-64, GNU/Linux.

Salida:

    1
    2
    4
    3
    6
    9

### Evidencia de ejecución nativa

    env PATH=/no-existe ./lenguajito tests/validos/01_suma.lj --run

Resultado: as no encontrado, código de salida 127.

Con el entorno normal, el resultado es 7
y el código de salida es 0.

## 4. Reparto de trabajo

| Integrante | Archivos y etapas | Commit |
| --- | --- | --- |
| Cesar Renato Rivero Balam | Backend, ejecución nativa y pruebas | a6d9d39 |

## 5. Bitácora C-R-E-O (IA)

| Contexto | Rol | Especificación | Output | Auditoría |
| --- | --- | --- | --- | --- |
| Compilador C11 | Asistente técnico | Generar ensamblador AT&T | codegen.c | Compilación y pruebas |
| Backend Linux | Asistente de programación | Ejecutar un ELF real | ejecutor.c | Se verificó dependencia de as y GCC |
| Generación TAC | Asistente de revisión | Evitar conflictos de identificadores | Correcciones en codegen.c | Prueba de identificadores superada |
| Control de calidad | Asistente de pruebas | Comparar resultados nativos | Verificador Python | 5/5 pruebas propias |
| Documentación | Asistente de redacción | Seguir plantilla oficial | Documento de entrega | Resultados obtenidos en Ubuntu |

Se utilizó ChatGPT para proponer código, correcciones,
pruebas y documentación.

El estudiante ejecutó los comandos y verificó los
resultados en su entorno Ubuntu.

## 6. Demo final

Duración prevista: cinco minutos.

- [x] Programa anidado comprobado.
- [x] Programa con errores comprobado.
- [x] Optimización visible comprobada.
- [x] Binario ELF verificado.
- [x] Pruebas oficiales ejecutadas.
- [ ] Demostración ante el docente.
- [ ] Evaluación final del docente.

## Conclusión

El compilador Lenguajito genera código ensamblador
x86-64 y ejecuta programas mediante binarios ELF reales.
Las pruebas oficiales del Hito 4 alcanzaron 16/16
y las pruebas generales alcanzaron 20/20.
