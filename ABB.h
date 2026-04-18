//ABB.h
#ifndef ABB_H
#define ABB_H

/* ======================================================
   ABB: Arbol Binario de Busqueda
   - Alta:  costo = modificacion de punteros (0.5 por insercion)
   - Baja:  costo = modificacion de punteros (0.5) + 1.0 si hay copia de datos
   - Evocar: costo = celdas consultadas (1 por nodo visitado)

   Politica de reemplazo en baja con dos hijos:
     politica == 1  =>  menor de los mayores  (maximo subarbol izquierdo)
     politica == 2  =>  mayor de los menores  (minimo subarbol derecho)
   ====================================================== */

typedef struct NodoABB {
    Prestador dato;
    struct NodoABB *izq;
    struct NodoABB *der;
} NodoABB;

typedef struct {
    NodoABB *raiz;
} ABB;

/* ----------- Crear nodo ----------- */
static NodoABB *crear_nodo(const Prestador *a) {
    NodoABB *n = malloc(sizeof(NodoABB));
    if (!n) { perror("malloc"); exit(1); }
    n->dato = *a;
    n->izq = n->der = NULL;
    return n;
}

/* ----------- Inicializar ----------- */
void ABB_init(ABB *t) {
    t->raiz = NULL;
}

/* ----------- Localizar ----------- */
/* Retorna 1 si encontro el DNI, 0 si no.
   Deja en *padre el ultimo nodo visitado (padre del lugar donde iria)
   y en *pos el nodo encontrado (o NULL si no esta).
   costo: cuenta 1 por cada nodo visitado (celda consultada). */
int ABB_Localizar(ABB *t, int codigo, NodoABB **padre, NodoABB **pos, int *costo) {
    NodoABB *p = t->raiz;
    *padre = NULL;
    *pos   = NULL;

    while (p != NULL) {
        (*costo)++;

        if (codigo == p->dato.DNI) {
            *pos = p;
            return 1;
        }
        *padre = p;
        p = (codigo < p->dato.DNI) ? p->izq : p->der;
    }
    return 0;
}

/* ----------- Alta ----------- */
/* costo = 0.5 por la modificacion del puntero del padre (o 0.5 si es raiz) */
float ABB_alta(ABB *t, const Prestador *a, int *exito) {
    float costo = 0.0f;
    int   costoLoc = 0;
    NodoABB *padre = NULL;
    NodoABB *pos   = NULL;

    /* Si ya existe, fracaso */
    if (ABB_Localizar(t, a->DNI, &padre, &pos, &costoLoc)) {
        *exito = 0;
        return costo;
    }

    NodoABB *nuevo = crear_nodo(a);
    costo += 0.5f;   /* 1 puntero modificado */

    if (padre == NULL) {
        /* Arbol vacio: el nuevo nodo es la raiz */
        t->raiz = nuevo;
    } else if (a->DNI < padre->dato.DNI) {
        padre->izq = nuevo;
    } else {
        padre->der = nuevo;
    }

    *exito = 1;
    return costo;
}

/* ----------- Baja ----------- */
/* politica: 1 = menor de los mayores (max subarbol izq)
             2 = mayor de los menores (min subarbol der)  */
float ABB_baja(ABB *t, const Prestador *a, int *exito, int politica) {
    float costo = 0.0f;
    int   costoLoc = 0;
    NodoABB *padre = NULL;
    NodoABB *pos   = NULL;

    if (!t->raiz) { *exito = 0; return costo; }

    if (!ABB_Localizar(t, a->DNI, &padre, &pos, &costoLoc)) {
        *exito = 0;
        return costo;
    }

    /* Verificar toda la nupla (insensible a mayusculas) */
    if (strcasecmp(pos->dato.apellido_y_nombre, a->apellido_y_nombre) != 0 ||
        strcasecmp(pos->dato.mail,              a->mail)              != 0 ||
        strcasecmp(pos->dato.domicilio,         a->domicilio)         != 0 ||
        strcasecmp(pos->dato.servicios,         a->servicios)         != 0 ||
        strcasecmp(pos->dato.telefono,          a->telefono)          != 0)
    {
        *exito = 0;
        return costo;
    }

    costo += 0.5f;   /* 1 puntero modificado por la baja */

    /* ----- Caso 1: hoja (sin hijos) ----- */
    if (pos->izq == NULL && pos->der == NULL) {
        if (padre == NULL) {
            t->raiz = NULL;
        } else if (padre->izq == pos) {
            padre->izq = NULL;
        } else {
            padre->der = NULL;
        }
        free(pos);
        *exito = 1;
        return costo;
    }

    /* ----- Caso 2: un solo hijo ----- */
    if (pos->izq == NULL || pos->der == NULL) {
        NodoABB *hijo = (pos->izq != NULL) ? pos->izq : pos->der;
        if (padre == NULL) {
            t->raiz = hijo;
        } else if (padre->izq == pos) {
            padre->izq = hijo;
        } else {
            padre->der = hijo;
        }
        free(pos);
        *exito = 1;
        return costo;
    }

    /* ----- Caso 3: dos hijos ----- */
    costo += 1.0f;   /* copia de datos */

    if (politica == 1) {
        /* Menor de los mayores = maximo del subarbol izquierdo (predecesor) */
        NodoABB *pred_padre = pos;
        NodoABB *pred       = pos->izq;
        while (pred->der != NULL) {
            pred_padre = pred;
            pred       = pred->der;
        }
        pos->dato = pred->dato;
        if (pred_padre == pos)
            pred_padre->izq = pred->izq;
        else
            pred_padre->der = pred->izq;
        free(pred);
    } else {
        /* Mayor de los menores = minimo del subarbol derecho (sucesor) */
        NodoABB *suc_padre = pos;
        NodoABB *suc       = pos->der;
        while (suc->izq != NULL) {
            suc_padre = suc;
            suc       = suc->izq;
        }
        pos->dato = suc->dato;
        if (suc_padre == pos)
            suc_padre->der = suc->der;
        else
            suc_padre->izq = suc->der;
        free(suc);
    }

    *exito = 1;
    return costo;
}

/* ----------- Evocar (buscar) ----------- */
/* Retorna 1 si encontro, 0 si no. costo = celdas consultadas. */
int ABB_evocar(ABB *t, int codigo, Prestador *out, int *costo) {
    int costoLoc = 0;
    if (!t || !t->raiz) { *costo = 0; return 0; }

    NodoABB *padre = NULL;
    NodoABB *pos   = NULL;

    int resultado = ABB_Localizar(t, codigo, &padre, &pos, &costoLoc);
    *costo = costoLoc;

    if (!resultado) return 0;

    if (out) *out = pos->dato;
    return 1;
}

/* ----------- Mostrar (barrido in-orden) ----------- */
static void inorden(NodoABB *n, int *contador) {
    if (!n) return;
    inorden(n->izq, contador);

    printf("------------------------------------------\n");
    printf("DNI: %d\n"
           "|Nombre:    %s\n"
           "|Servicios: %s\n"
           "|Domicilio: %s\n"
           "|Mail:      %s\n"
           "|Telefono:  %s\n",
           n->dato.DNI,
           n->dato.apellido_y_nombre,
           n->dato.servicios,
           n->dato.domicilio,
           n->dato.mail,
           n->dato.telefono);
    printf("   Hijo izq: %d | Hijo der: %d\n",
           n->izq ? n->izq->dato.DNI : 0,
           n->der ? n->der->dato.DNI : 0);
    (*contador)++;

    inorden(n->der, contador);
}

void ABB_mostrar(const ABB *t) {
    printf("---- ABB ----\n");
    int contador = 0;
    inorden(t->raiz, &contador);
    printf("\nCantidad de nodos: %d\n", contador);
}

/* ----------- Liberar ----------- */
static void liberar_nodo(NodoABB *n) {
    if (!n) return;
    liberar_nodo(n->izq);
    liberar_nodo(n->der);
    free(n);
}

void ABB_Liberar_Estructura(ABB *t) {
    liberar_nodo(t->raiz);
    t->raiz = NULL;
}

#endif // ABB_H
