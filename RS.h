//RS.h
#ifndef RS_H_INCLUDED
#define RS_H_INCLUDED
#include "Hash.h"
#include "ABB.h"

// N=210, factor de carga p=9.47 => M = N/p = 22.17 => M = 23
#define M 23

typedef struct {
    ABB tabla[M];
} RS;

/* ----------- Inicializar ----------- */
void RS_init(RS *rs) {
    for (int i = 0; i < M; i++)
        ABB_init(&rs->tabla[i]);
}

/* ----------- Liberar ----------- */
void RS_liberar(RS *rs) {
    for (int i = 0; i < M; i++)
        ABB_Liberar_Estructura(&rs->tabla[i]);
}

/* ----------- Alta -----------
   h: 1 = usa hashing1, 2 = usa hashing2
   Retorna el costo de la operacion (modificacion de punteros). */
float RS_alta(RS *rs, const Prestador *a, int *exito, int h) {
    int pos = (h == 1) ? hashing1(a->DNI, M) : hashing2(a->DNI, M);
    return ABB_alta(&rs->tabla[pos], a, exito);
}

/* ----------- Baja -----------
   h:       1 = hashing1, 2 = hashing2
   politica: pasada directo a ABB_baja
             1 = menor de los mayores (RS1)
             2 = mayor de los menores (RS2)
   Retorna el costo de la operacion. */
float RS_baja(RS *rs, const Prestador *a, int *exito, int h) {
    int pos      = (h == 1) ? hashing1(a->DNI, M) : hashing2(a->DNI, M);
    int politica = h;   /* RS1 -> politica 1,  RS2 -> politica 2 */
    return ABB_baja(&rs->tabla[pos], a, exito, politica);
}

/* ----------- Evocar -----------
   h: 1 = hashing1, 2 = hashing2
   Retorna 1 si encontro, 0 si no.
   *costo recibe la cantidad de celdas consultadas. */
int RS_evocar(RS *rs, int dni, Prestador *out, int *costo, int h) {
    int pos = (h == 1) ? hashing1(dni, M) : hashing2(dni, M);
    return ABB_evocar(&rs->tabla[pos], dni, out, costo);
}

/* ----------- Mostrar -----------
   Muestra todos los baldes con contenido, en orden in-orden por ABB. */
void RS_mostrar(RS *rs) {
    for (int i = 0; i < M; i++) {
        if (rs->tabla[i].raiz != NULL) {
            printf("\n=== Balde %d ===\n", i);
            ABB_mostrar(&rs->tabla[i]);
        } else {
            printf("\n=== Balde %d === [vacio]\n", i);
        }
    }
}

#endif // RS_H_INCLUDED
