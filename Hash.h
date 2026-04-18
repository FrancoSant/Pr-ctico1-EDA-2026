//Hash.h
#ifndef HASH_H_INCLUDED
#define HASH_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// COLORES (opcional, comentar si no se usa Windows)
// #include <windows.h>
#define RESET   "\x1b[0m"
#define AMARILLO "\x1b[33m"

#define MAX_PRESTADORES     210
#define MAX_TELEFONO         30
#define MAX_APELLIDO_NOMBRE  80
#define MAX_MAIL             50
#define MAX_SERVICIOS       120
#define MAX_DOMICILIO        80

// N = 210, Factor de carga p = 9.47  =>  M = N / p = 22.17  => M = 23
#define MRS 23

typedef struct {
    int  DNI;
    char apellido_y_nombre[MAX_APELLIDO_NOMBRE];
    char servicios[MAX_SERVICIOS];
    char domicilio[MAX_DOMICILIO];
    char mail[MAX_MAIL];
    char telefono[MAX_TELEFONO];
} Prestador;

/* ---- Funciones de hashing provistas por la catedra ---- */
int hashing1(int dni, int M) {
    char x[10];
    int longitud, i;
    int contador = 0;
    sprintf(x, "%d", dni);
    longitud = strlen(x);
    for (i = 0; i < longitud; i++)
        contador += ((int)x[i]) * (i + 1);
    return (contador % M);
}

int hashing2(int dni, int M) {
    return (dni % M);
}

#endif // HASH_H_INCLUDED
