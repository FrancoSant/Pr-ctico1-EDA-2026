//main.c
#include "RS.h"
#include "Hash.h"
#include "ABB.h"

/*
CONCLUSIÓN


*/
void str_a_mayusculas(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void trim_newline(char *str) {
    if (!str) return;
    char *p = strpbrk(str, "\r\n");
    if (p) *p = '\0';
}

int compararEstructuras(RS *rs1, RS *rs2){

    FILE *fp = fopen("Operaciones-Prestadores.txt", "r");

    Prestador aux, out;
    char linea[256];
    int op;

    int ex1A, F2A, ex2A, F1A;
    int ex1B, F2B, ex2B, F1B;
    int ex1E, F2E, ex2E, F1E;

    while (fgets(linea, sizeof(linea), fp)) {
        trim_newline(linea);
        op = atoi(linea);

        if (op == 1) {
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            aux.DNI = atoi(linea);
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            strncpy(aux.apellido_y_nombre, linea, MAX_APELLIDO_NOMBRE - 1);
            aux.apellido_y_nombre[MAX_APELLIDO_NOMBRE - 1] = '\0';
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            strncpy(aux.servicios, linea, MAX_SERVICIOS - 1);
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            strncpy(aux.domicilio, linea, MAX_DOMICILIO - 1);
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            strncpy(aux.mail, linea, MAX_MAIL - 1);
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            strncpy(aux.telefono, linea, MAX_TELEFONO - 1);

            RS_alta(rs1, &aux, &ex1A, 1);
            RS_alta(rs2, &aux, &ex2A, 2);
        }

            else if (op == 2) {
        /* -------- BAJA -------- */
        memset(&aux, 0, sizeof(Prestador));

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        aux.DNI = atoi(linea);

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        strncpy(aux.apellido_y_nombre, linea, MAX_APELLIDO_NOMBRE - 1);

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        strncpy(aux.servicios, linea, MAX_SERVICIOS - 1);

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        strncpy(aux.domicilio, linea, MAX_DOMICILIO - 1);

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        strncpy(aux.mail, linea, MAX_MAIL - 1);

        fgets(linea, sizeof(linea), fp); trim_newline(linea);
        strncpy(aux.telefono, linea, MAX_TELEFONO - 1);


        RS_baja(rs1, &aux, &ex1B, 1);
        RS_baja(rs2, &aux, &ex2B, 2);
    }

        else if (op == 3) {
            fgets(linea, sizeof(linea), fp); trim_newline(linea);
            int dni = atoi(linea);

            RS_evocar(rs1, dni, &out, &ex1E, 1);
            RS_evocar(rs2, dni, &out, &ex2E, 2);

            //printf("RS1 costo: %d | RS2 costo: %d\n", costo1, costo2);
        }
    }

    printf("+============================================+\n");
    printf("|        COMPARACION DE ESTRUCTURAS          |\n");
    printf("+===================+============+===========+\n");
    printf("| OPERACION         | ESTRUCT 1  | ESTRUCT 2 |\n");
    printf("+===================+============+===========+\n");

    // ALTA
    printf("| Alta Exitosa      | %9d | %9d |\n");
    printf("| Alta Fracaso      | %9d | %9d |\n");

    // BAJA
    printf("| Baja Exitosa      | %9d | %9d |\n");
    printf("| Baja Fracaso      | %9d | %9d |\n");

    // EVOCAR
    printf("| Evocar Exitoso    | %9d | %9d |\n");
    printf("| Evocar Fracaso    | %9d | %9d |\n");

    printf("+===================+===========+============+\n");

    fclose(fp);
    return 1;
}


int main(){
    RS rs1, rs2;
    RS_init(&rs1);
    RS_init(&rs2);

    int opcion, aux1 = 0;


    do{
//        system("cls");
        printf("Ingresar opcion\n");
        printf("1 - Comparar estructuras\n");
        printf("2 - Mostrar RS1\n");
        printf("3 - Mostrar RS2\n");
        printf("4 - Salir\n");
        scanf("%d", &opcion);
//        fflush(stdin);

        switch(opcion){
            case 1:
                aux1 = 1;
                system("cls");
                RS_liberar(&rs1);
                RS_liberar(&rs2);
                RS_init(&rs1);
                RS_init(&rs2);
                compararEstructuras(&rs1, &rs2);
                system("pause");
            break;
            case 2:
                system("cls");
                if(aux1 == 0){printf("Estructura vacia!\n");}else{RS_mostrar(&rs1);}
                system("pause");
            break;
            case 3:
                system("cls");
                if(aux1 == 0){printf("Estructura vacia!\n");}else{RS_mostrar(&rs2);}
                system("pause");
            break;
        }
    }while(opcion!=4);
}

