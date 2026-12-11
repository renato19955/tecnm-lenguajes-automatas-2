# Demostración final · Hito 4

Estudiante: Cesar Renato Rivero Balam
Duración: 5 minutos.

## Minuto 1: compilación y pruebas

    make clean && make
    make test
    make test-hito4

Explicar: el compilador supera las 16 pruebas del
Hito 4 y las 20 pruebas generales.

## Minuto 2: programa anidado

    cat tests/validos/08_anidado.lj
    ./lenguajito tests/validos/08_anidado.lj --run

Explicar: se generan saltos y etiquetas para ejecutar
los ciclos anidados mediante código máquina.

## Minuto 3: diagnóstico de errores

    cat tests/invalidos/01_no_declarada.lj
    ./lenguajito tests/invalidos/01_no_declarada.lj --run

Explicar: el análisis semántico detecta E01
y evita ejecutar un programa incorrecto.

## Minuto 4: optimización

    cat pruebas_hito4/optimizacion.lj
    ./lenguajito pruebas_hito4/optimizacion.lj --tac
    ./lenguajito pruebas_hito4/optimizacion.lj --run

Explicar: el plegado de constantes obtiene 10.
La eliminación de temporales innecesarios permite
generar directamente el resultado 0.

## Minuto 5: backend y ELF

    ./lenguajito tests/validos/01_suma.lj --asm
    file entrega_hito4/programa
    readelf -h entrega_hito4/programa
    ./entrega_hito4/programa

Explicar: el backend transforma TAC en ensamblador.
GNU as genera el objeto y GCC enlaza el ELF.
El ejecutable funciona sin utilizar un intérprete.
