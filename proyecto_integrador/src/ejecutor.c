#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#include "interno.h"

/* Ejecuta una herramienta y recupera su codigo de salida. */
static int ejecutar_comando(char *const args[]) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(args[0], args);
        perror(args[0]);
        _exit(127);
    }

    int estado;
    pid_t resultado;

    do {
        resultado = waitpid(pid, &estado, 0);
    } while (resultado < 0 && errno == EINTR);

    if (resultado < 0) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(estado))
        return WEXITSTATUS(estado);

    if (WIFSIGNALED(estado))
        return 128 + WTERMSIG(estado);

    return 1;
}

/* Genera, ensambla, enlaza y ejecuta un binario ELF. */
int ejecutar_nativo(void) {
    char carpeta[] = "/tmp/lenguajito-XXXXXX";

    if (!mkdtemp(carpeta)) {
        perror("mkdtemp");
        return 1;
    }

    char asm_path[256];
    char obj_path[256];
    char bin_path[256];

    snprintf(asm_path, sizeof asm_path,
             "%s/programa.s", carpeta);

    snprintf(obj_path, sizeof obj_path,
             "%s/programa.o", carpeta);

    snprintf(bin_path, sizeof bin_path,
             "%s/programa", carpeta);

    int rc = 1;
    int fd = -1;
    int salida = -1;

    fflush(stdout);

    fd = open(asm_path,
              O_WRONLY | O_CREAT | O_TRUNC,
              0600);

    if (fd < 0) {
        perror("open");
        goto limpiar;
    }

    salida = dup(STDOUT_FILENO);

    if (salida < 0) {
        perror("dup");
        goto limpiar;
    }

    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        goto limpiar;
    }

    close(fd);
    fd = -1;

    /* Generacion TAC optimizado y ensamblador. */
    tac_program(1);

    int error_salida = fflush(stdout);

    if (dup2(salida, STDOUT_FILENO) < 0) {
        perror("dup2");
        goto limpiar;
    }

    close(salida);
    salida = -1;

    if (failed || error_salida == EOF)
        goto limpiar;

    /* Ensamblado x86-64. */
    char *args_as[] = {
        "as", "--64", "-o",
        obj_path, asm_path, NULL
    };

    rc = ejecutar_comando(args_as);

    if (rc != 0)
        goto limpiar;

    /* Enlace del ejecutable ELF. */
    char *args_gcc[] = {
        "gcc", "-o",
        bin_path, obj_path, NULL
    };

    rc = ejecutar_comando(args_gcc);

    if (rc != 0)
        goto limpiar;

    /* Ejecucion real del programa generado. */
    char *args_run[] = {
        bin_path, NULL
    };

    rc = ejecutar_comando(args_run);

limpiar:
    if (fd >= 0)
        close(fd);

    if (salida >= 0) {
        dup2(salida, STDOUT_FILENO);
        close(salida);
    }

    unlink(asm_path);
    unlink(obj_path);
    unlink(bin_path);
    rmdir(carpeta);

    return rc;
}
