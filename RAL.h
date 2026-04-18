//RAL.h
#ifndef RAL_H_INCLUDED
#define RAL_H_INCLUDED
#include "Hash.h"

void initRAL(Alumno lista[]){
    int i;

    for(i=0; i<MRAL ;i++){
        strcpy(lista[i].codigo, VIRGEN);
    }
}

int localizarRAL(Alumno lista[], char codigo[], int *pos, int *celdas){
    int i = hashing(codigo, MRAL); printf("%d\n",i);
    int primerLibre = -1;
    int vistos = 0;

    while(vistos<MRAL && strcasecmp(lista[i].codigo, VIRGEN)!=0 && strcasecmp(lista[i].codigo, codigo)!=0){

        if(strcasecmp(lista[i].codigo, LIBRE) == 0 && primerLibre == -1) primerLibre = i;

        vistos++;
        (*celdas)++;
        //i = i+1;
        i = (i+1)%MRAL;
    }

    if(strcasecmp(lista[i].codigo, VIRGEN) == 0) (*celdas)++;

    if(strcasecmp(lista[i].codigo, codigo)==0){
        (*celdas)++;
        *pos = i;
        return 1;
    }
    else if(strcasecmp(lista[i].codigo, VIRGEN)==0 && primerLibre == -1) *pos = i;
    else if((vistos==MRAL && primerLibre != -1) || (strcasecmp(lista[i].codigo, VIRGEN)==0 && primerLibre != -1)) *pos = primerLibre;

    return 0;
}

int altaRAL(Alumno lista[], Alumno dato, int *cant){
    int celdas;

    if(*cant == MRAL) return -1;
    else{
        int pos;

        if(localizarRAL(lista, dato.codigo, &pos, &celdas)) return 0;
        else{
            lista[pos] = dato;
            (*cant)++;
            return 1;
        }
    }
}

int bajaRAL(Alumno lista[], Alumno dato, int *cant){
    int pos, celdas;

    if(localizarRAL(lista, dato.codigo, &pos, &celdas)&&(strcasecmp(lista[pos].apellido_y_nombre,dato.apellido_y_nombre) == 0)&&(strcasecmp(lista[pos].mail,dato.mail) == 0)&&(strcasecmp(lista[pos].condicion,dato.condicion) == 0)&& lista[pos].nota == dato.nota){
        strcpy(lista[pos].codigo, LIBRE);
        (*cant)--;
        return 1;
    }else{
        return 0;
    }
}

int evocarRAL(Alumno lista[], Alumno *dato, char codigo[],int *celdas){
    int pos;

    if(localizarRAL(lista, codigo, &pos, celdas)){
        *dato = lista[pos];
        return 1;
    }

    return 0;
}

void mostrarRAL(Alumno lista[]){
    int i;

    for(i=0 ; i<MRAL; i++){
        if(strcmp(lista[i].codigo,VIRGEN)==0){
            printf("Celda %d (virgen)\n", i+1);
        }else if(strcmp(lista[i].codigo,LIBRE)==0){
            printf("Celda %d (libre)\n", i+1);
        }else{
            printf("Celda %d", i+1);
//            printf("\tCodigo: %s\n", lista[i].codigo);
//            //Imprimir el resto de datos del alumno
            printf("|Codigo: %s \n\t|Nombre: %s \n\t|Mail: %s \n\t|Nota: %d \n\t|Condicion: %s\n",
               lista[i].codigo, lista[i].apellido_y_nombre, lista[i].mail, lista[i].nota, lista[i].condicion);
        }

        if((i+1)%4 ==0){
            printf("\n");
            printf(AMARILLO);
            system("pause");
            printf(RESET);
            printf("\n");
        }
    }
}

#endif // RAL_H_INCLUDED
