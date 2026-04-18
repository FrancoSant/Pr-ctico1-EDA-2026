//RS.h
#ifndef RS_H_INCLUDED
#define RS_H_INCLUDED
#include "HASH.h"
#include "ABB.h"
#define M  23
typedef struct {
    ABB tabla[M];
} RS;

/* ----------------- Inicializar ----------------- */
void RS_init(RS *rs) {
    for (int i = 0; i < M; i++) {
        ABB_init(&rs->tabla[i]);
    }
}

/* ----------------- Liberar ----------------- */
void RS_liberar(RS *rs) {
    for (int i = 0; i < M; i++) {
        ABB_Liberar_Estructura(&rs->tabla[i]);
    }
}

int RS_localizar(RS *rs, int dni, int *posTabla, NodoABB **padre, NodoABB **pos, int *costo) {
    int costoTotal = 0;

    /* calcular posición en la tabla */
    int h1 = hashing1(dni, M);
    int h2 = hashing2(dni, M);
    *posTabla = h1;
    *posTabla = h2;//debo hacer 2 *postabla

    /* buscar dentro del ABB del balde */
    int encontrado = ABB_Localizar(&rs->tabla[h1], dni, padre, pos, &costoTotal);

    *costo = costoTotal;

    return encontrado; // 1 si está, 0 si no
}

/* ----------------- Alta ----------------- */
float RS_alta(RS *rs, const Prestador *a, int *exito, int h){
    int pos1, pos2;
    if(h == 1){pos1 = hashing1(a->DNI, M);}else{
        pos2 = hashing2(a->DNI, M);}
    float costo;
    if(h == 1){costo = ABB_alta(&rs->tabla[pos1], a, exito);}else{
             costo = ABB_alta(&rs->tabla[pos2], a, exito);}

    return costo;
}

/* ----------------- Baja ----------------- */
float RS_baja(RS *rs, const Prestador *a, int *exito, int h) {
    int pos;
    if(h == 1){
        pos = hashing1(a->DNI, M);
    } else {
        pos = hashing2(a->DNI, M);
    }
    float costo = ABB_baja(&rs->tabla[pos], a, exito);
    return costo;
}

/* ----------------- Evocar ----------------- */
int RS_evocar(RS *rs, int dni, Prestador *out, int *costo, int h) {
    int pos1, pos2;
    if(h == 1){pos1 = hashing1(dni, M);}else{
        pos2 = hashing2(dni, M);}

    if(h == 1){return ABB_evocar(&rs->tabla[pos1], dni, out, costo);}else{
        return ABB_evocar(&rs->tabla[pos2], dni, out, costo);}
}

/* ----------------- Mostrar ----------------- */
void RS_mostrar(RS *rs) {
    for (int i = 0; i < M; i++) {
        if (rs->tabla[i].raiz != NULL) {
            printf("\n--- Balde %d ---\n", i);
            ABB_mostrar(&rs->tabla[i]);
        }
    }
}
#endif // RS_H_INCLUDED
