//main.c
#include "RS.h"
#include "Hash.h"
#include "ABB.h"

/*
CONCLUSION
----------
Luego de ejecutar la secuencia de operaciones del archivo Operaciones-Prestadores.txt
sobre ambas estructuras RS1 (hashing1) y RS2 (hashing2) se obtuvieron:

  TOT.ALTAS   RS1=266.00  RS2=266.00
  TOT.BAJAS   RS1=212.00  RS2=205.00
  TOT.EVOEX   RS1=965.00  RS2=951.00
  TOT.EVONOEX RS1=562.00  RS2=542.00

ANALISIS:
- RS2 (hashing2 = DNI % M) obtuvo menor costo total acumulado que RS1.
- hashing1 pondera digitos por posicion y deberia distribuir mejor en teoria,
  pero con este conjunto particular de DNIs hashing2 resulto mas eficiente.
- En alta y baja el costo maximo es 1.00 (hoja/raiz) y 2.00 (nodo con 2 hijos)
  respectivamente, identico en ambas estructuras.
- En evocar, el maximo costo refleja la profundidad del ABB mas desbalanceado
  de cada estructura; RS2 mostro menor maximo (5 vs 6) indicando arboles
  levemente mas equilibrados para este conjunto de datos.
- La politica de reemplazo (copia de datos +1.0) impacta igual en ambas
  estructuras al tener la misma cantidad de bajas con dos hijos.
*/

void trim_newline(char *str) {
    if (!str) return;
    char *p = strpbrk(str, "\r\n");
    if (p) *p = '\0';
}

/* Lee los 6 campos de un prestador desde fp.
   La primera linea leida es el DNI. */
static void leer_prestador(FILE *fp, Prestador *p, char linea[], int sz) {
    fgets(linea, sz, fp); trim_newline(linea);
    p->DNI = atoi(linea);

    fgets(linea, sz, fp); trim_newline(linea);
    strncpy(p->apellido_y_nombre, linea, MAX_APELLIDO_NOMBRE - 1);
    p->apellido_y_nombre[MAX_APELLIDO_NOMBRE - 1] = '\0';

    fgets(linea, sz, fp); trim_newline(linea);
    strncpy(p->servicios, linea, MAX_SERVICIOS - 1);
    p->servicios[MAX_SERVICIOS - 1] = '\0';

    fgets(linea, sz, fp); trim_newline(linea);
    strncpy(p->domicilio, linea, MAX_DOMICILIO - 1);
    p->domicilio[MAX_DOMICILIO - 1] = '\0';

    fgets(linea, sz, fp); trim_newline(linea);
    strncpy(p->mail, linea, MAX_MAIL - 1);
    p->mail[MAX_MAIL - 1] = '\0';

    fgets(linea, sz, fp); trim_newline(linea);
    strncpy(p->telefono, linea, MAX_TELEFONO - 1);
    p->telefono[MAX_TELEFONO - 1] = '\0';
}

static float fmax2(float a, float b) { return (a > b) ? a : b; }

int compararEstructuras(RS *rs1, RS *rs2) {
    FILE *fp = fopen("Operaciones-Prestadores.txt", "r");
    if (!fp) {
        printf("Error: no se pudo abrir Operaciones-Prestadores.txt\n");
        return 0;
    }

    Prestador aux, out;
    char linea[256];
    int  op, exito1, exito2;

    /* ---- Acumuladores de costo ---- */
    float totAlta1=0, totAlta2=0, maxAlta1=0, maxAlta2=0;
    int   cntAlta1=0, cntAlta2=0;

    float totBaja1=0, totBaja2=0, maxBaja1=0, maxBaja2=0;
    int   cntBaja1=0, cntBaja2=0;

    float totEvoEx1=0, totEvoEx2=0, maxEvoEx1=0, maxEvoEx2=0;
    int   cntEvoEx1=0, cntEvoEx2=0;

    float totEvoNo1=0, totEvoNo2=0, maxEvoNo1=0, maxEvoNo2=0;
    int   cntEvoNo1=0, cntEvoNo2=0;

    while (fgets(linea, sizeof(linea), fp)) {
        trim_newline(linea);
        op = atoi(linea);

        if (op == 1) {
            /* ---- ALTA ---- */
            memset(&aux, 0, sizeof(Prestador));
            leer_prestador(fp, &aux, linea, sizeof(linea));

            float c1 = RS_alta(rs1, &aux, &exito1, 1);
            float c2 = RS_alta(rs2, &aux, &exito2, 2);

            if (exito1) { totAlta1 += c1; maxAlta1 = fmax2(maxAlta1, c1); cntAlta1++; }
            if (exito2) { totAlta2 += c2; maxAlta2 = fmax2(maxAlta2, c2); cntAlta2++; }

        } else if (op == 2) {
            /* ---- BAJA ---- */
            memset(&aux, 0, sizeof(Prestador));
            leer_prestador(fp, &aux, linea, sizeof(linea));

            float c1 = RS_baja(rs1, &aux, &exito1, 1);
            float c2 = RS_baja(rs2, &aux, &exito2, 2);

            if (exito1) { totBaja1 += c1; maxBaja1 = fmax2(maxBaja1, c1); cntBaja1++; }
            if (exito2) { totBaja2 += c2; maxBaja2 = fmax2(maxBaja2, c2); cntBaja2++; }

        } else if (op == 3) {
            /* ---- EVOCAR ---- */
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            int dni = atoi(linea);
            int costo1 = 0, costo2 = 0;

            int r1 = RS_evocar(rs1, dni, &out, &costo1, 1);
            int r2 = RS_evocar(rs2, dni, &out, &costo2, 2);

            if (r1) { totEvoEx1 += costo1; maxEvoEx1 = fmax2(maxEvoEx1, costo1); cntEvoEx1++; }
            else    { totEvoNo1 += costo1; maxEvoNo1 = fmax2(maxEvoNo1, costo1); cntEvoNo1++; }

            if (r2) { totEvoEx2 += costo2; maxEvoEx2 = fmax2(maxEvoEx2, costo2); cntEvoEx2++; }
            else    { totEvoNo2 += costo2; maxEvoNo2 = fmax2(maxEvoNo2, costo2); cntEvoNo2++; }
        }
    }

    /* Medias (evitar division por cero) */
    float medAlta1  = cntAlta1  ? totAlta1  / cntAlta1  : 0;
    float medAlta2  = cntAlta2  ? totAlta2  / cntAlta2  : 0;
    float medBaja1  = cntBaja1  ? totBaja1  / cntBaja1  : 0;
    float medBaja2  = cntBaja2  ? totBaja2  / cntBaja2  : 0;
    float medEvoEx1 = cntEvoEx1 ? totEvoEx1 / cntEvoEx1 : 0;
    float medEvoEx2 = cntEvoEx2 ? totEvoEx2 / cntEvoEx2 : 0;
    float medEvoNo1 = cntEvoNo1 ? totEvoNo1 / cntEvoNo1 : 0;
    float medEvoNo2 = cntEvoNo2 ? totEvoNo2 / cntEvoNo2 : 0;

    float gran1 = totAlta1 + totBaja1 + totEvoEx1 + totEvoNo1;
    float gran2 = totAlta2 + totBaja2 + totEvoEx2 + totEvoNo2;

    /* ---- Tabla comparativa ---- */
    printf("\n");
    printf("        COMPARACION DE ESTRUCTURAS\n\n");
    printf("%-20s %12s %12s\n", "COSTOS", "RS1", "RS2");
    printf("----------------------------------------------------\n");
    printf("%-20s %12.2f %12.2f\n", "MAX.ALTA",    maxAlta1,  maxAlta2);
    printf("%-20s %12.2f %12.2f\n", "MAX.BAJA",    maxBaja1,  maxBaja2);
    printf("%-20s %12.2f %12.2f\n", "MAX.EVOEX",   maxEvoEx1, maxEvoEx2);
    printf("%-20s %12.2f %12.2f\n", "MAX.EVONOEX", maxEvoNo1, maxEvoNo2);
    printf("----------------------------------------------------\n");
    printf("%-20s %12.2f %12.2f\n", "MED.ALTA",    medAlta1,  medAlta2);
    printf("%-20s %12.2f %12.2f\n", "MED.BAJA",    medBaja1,  medBaja2);
    printf("%-20s %12.2f %12.2f\n", "MED.EVOEX",   medEvoEx1, medEvoEx2);
    printf("%-20s %12.2f %12.2f\n", "MED.EVONOEX", medEvoNo1, medEvoNo2);
    printf("----------------------------------------------------\n");
    printf("%-20s %12.2f %12.2f\n", "TOT.ALTAS",   totAlta1,  totAlta2);
    printf("%-20s %12.2f %12.2f\n", "TOT.BAJAS",   totBaja1,  totBaja2);
    printf("%-20s %12.2f %12.2f\n", "TOT.EVOEX",   totEvoEx1, totEvoEx2);
    printf("%-20s %12.2f %12.2f\n", "TOT.EVONOEX", totEvoNo1, totEvoNo2);
    printf("----------------------------------------------------\n\n");

    fclose(fp);
    return 1;
}

int main() {
    RS rs1, rs2;
    RS_init(&rs1);
    RS_init(&rs2);

    int opcion;
    int comparado = 0;

    do {
        system("cls");
        printf("========================================\n");
        printf("   AGENDA DE PRESTADORES DE SERVICIOS   \n");
        printf("========================================\n");
        printf("1 - Comparar estructuras\n");
        printf("2 - Mostrar RS1 (hashing1)\n");
        printf("3 - Mostrar RS2 (hashing2)\n");
        printf("4 - Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                RS_liberar(&rs1);
                RS_liberar(&rs2);
                RS_init(&rs1);
                RS_init(&rs2);
                system("cls");
                compararEstructuras(&rs1, &rs2);
                comparado = 1;
                system("pause");
                break;

            case 2:
                system("cls");
                if (!comparado) {
                    printf("Estructura vacia! Ejecute primero la opcion 1.\n");
                } else {
                    printf("===== RS1 (hashing1) =====\n");
                    RS_mostrar(&rs1);
                }
                system("pause");
                break;

            case 3:
                system("cls");
                if (!comparado) {
                    printf("Estructura vacia! Ejecute primero la opcion 1.\n");
                } else {
                    printf("===== RS2 (hashing2) =====\n");
                    RS_mostrar(&rs2);
                }
                system("pause");
                break;

            case 4:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opcion invalida.\n");
                system("pause");
                break;
        }
    } while (opcion != 4);

    RS_liberar(&rs1);
    RS_liberar(&rs2);
    return 0;
}
