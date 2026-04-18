//ABB.h
#ifndef ABB_H
#define ABB_H
/* ----------------- ABB: Árbol Binario de Búsqueda ----------------- */
typedef struct NodoABB {
    Prestador dato;
    struct NodoABB *izq;
    struct NodoABB *der;
} NodoABB;

typedef struct {
    NodoABB *raiz;
} ABB;

/* -----------------Crea Nodo----------------- */
static NodoABB *crear_nodo(const Prestador *a){
    NodoABB *n = malloc(sizeof(NodoABB));
    if (!n) { perror("malloc"); exit(1); }
    n->dato = *a;
    n->izq = n->der = NULL;
    return n;
}

void ABB_init(ABB *t) {
    t->raiz = NULL;
}

// comparación insencible de códigos
static int cmp_codigos(const char *c1, const char *c2) {
    return strcasecmp(c1, c2);
}

//------------------------ABB_Localizar------------------------
int ABB_Localizar(ABB *t, int codigo, NodoABB **padre, NodoABB **pos, int *costo) {
    NodoABB *p = t->raiz;
    *padre = NULL;

    while (p != NULL) {
        (*costo) += 1;

        if (codigo == p->dato.DNI) {
            *pos = p;
            return 1; // encontrado
        } else {
            *padre = p;
            if (codigo < p->dato.DNI) {
                p = p->izq;   // menor → izquierda
            } else {
                p = p->der;   // mayor → derecha
            }
        }
    }
    return 0;
}

/* ----------- Alta (insertar) ----------- */
static NodoABB* insertar_nodo(NodoABB *raiz, const Prestador *a, int *insertado, float *costo, NodoABB **padre){

    // Árbol vacío → crear raíz
    if(!raiz){
        *insertado = 1;
        *costo += 0.5;
        return crear_nodo(a);
    }

    // Insertar usando el padre encontrado
    NodoABB *nuevo = crear_nodo(a);
    if (!nuevo) return raiz;

    *insertado = 1;

    if (a->DNI < (*padre)->dato.DNI) {
        (*padre)->izq = nuevo;   // menor → izquierda
    } else {
        (*padre)->der = nuevo;   // mayor → derecha
    }

    *costo += 0.5;

    return raiz;
}

float ABB_alta(ABB *t, const Prestador *a, int *exito){
    float costo = 0;
    int costoLocalizar=0;
    int insertado = 0;
    NodoABB *padre;
    NodoABB *pos;
    if(ABB_Localizar(t,a->DNI,&padre, &pos, &costoLocalizar)){ *exito=0; return costo;}//elemento ya insertado en la estructura
    t->raiz = insertar_nodo(t->raiz, a, &insertado, &costo, &padre);
    *exito=1;
    return costo;
}

/* ----------- Baja (eliminar) ----------- */
static NodoABB *eliminar_nodo(NodoABB *raiz, const Prestador *a, int *eliminado, float *costo, NodoABB **padre, NodoABB **pos) {
    (void)a; // no usamos 'a' porque ya tenemos *pos
    *eliminado = 1;
    *costo += 0.5f; // costo por manejo de punteros (según tu convención)

    NodoABB *nodo = *pos;      // nodo a eliminar
    NodoABB *pad = *padre;     // padre del nodo (puede ser NULL si nodo es la raíz)

    /* Caso 1: sin hijos */
    if (nodo->izq == NULL && nodo->der == NULL) {
        if (pad == NULL) {
            /* era la raíz y no tiene hijos */
            free(nodo);
            return NULL;
        } else {
            if (pad->izq == nodo) pad->izq = NULL;
            else pad->der = NULL;
            free(nodo);
            return raiz;
        }
    }

    /* Caso 2: un solo hijo */
    if (nodo->izq == NULL || nodo->der == NULL) {
        NodoABB *hijo = (nodo->izq != NULL) ? nodo->izq : nodo->der;

        if (pad == NULL) {
            /* el nodo a eliminar era la raíz -> el hijo pasa a ser la nueva raíz */
            free(nodo);
            return hijo;
        } else {
            if (pad->izq == nodo) pad->izq = hijo;
            else pad->der = hijo;
            free(nodo);
            return raiz;
        }
    }

    /* Caso 3: dos hijos -> buscar predecesor (máximo del subárbol izquierdo) */
    NodoABB *pred_padre = nodo;
    NodoABB *pred = nodo->izq;
    while (pred->der != NULL) {
        pred_padre = pred;
        pred = pred->der;
    }

    /* Copiar datos del predecesor al nodo actual */
    nodo->dato = pred->dato;

    /* Eliminar el nodo predecesor (pred) que tiene a lo sumo hijo izquierdo */
    if (pred_padre == nodo) {
        /* el predecesor es el hijo izquierdo directo del nodo */
        pred_padre->izq = pred->izq;
    } else {
        pred_padre->der = pred->izq;
    }

    free(pred);
    (*costo) += 1.0;// por la copia de datos   //0.5f;
    return raiz;
}

float ABB_baja(ABB *t, const Prestador *a, int *exito){//retornar float
    float costo = 0;
    int costoLocalizar=0;
    if(!t->raiz){*exito = 0; return costo; }//La estructura esta vacia
    NodoABB *padre;
    NodoABB *pos;
    if(ABB_Localizar(t, a->DNI, &padre, &pos, &costoLocalizar) == 0){*exito = 0; return costo;}//elemento no encontrado
    int eliminado = 0;
    if (strcasecmp(pos->dato.apellido_y_nombre, a->apellido_y_nombre) != 0 ||
        strcasecmp(pos->dato.mail, a->mail) != 0 ||
        strcasecmp(pos->dato.domicilio, a->domicilio) != 0 ||
        strcasecmp(pos->dato.servicios, a->servicios) != 0||
        strcasecmp(pos->dato.telefono, a->telefono) != 0)
    {
        *exito = 0;
        return costo;
    }else{t->raiz = eliminar_nodo(t->raiz, a, &eliminado, &costo, &padre, &pos);}
    *exito = 1;
    return costo;
}

/* ----------- Evocar (buscar) ----------- */
/* Devuelve 1 si encontró y copia en out (si out != NULL), 0 si no está */
int ABB_evocar(ABB *t, int codigo, Prestador *out, int *costoLocalizar){
    int costoLocalizarInterno=0;
    if (!t || !t->raiz) return 0; /* estructura vacía */

    NodoABB *padre = NULL;
    NodoABB *pos = NULL;

    int resultado = ABB_Localizar(t, codigo, &padre, &pos, &costoLocalizarInterno);

    *costoLocalizar=costoLocalizarInterno;
    if ( resultado == 0) {
        return 0; /* no encontrado */
    }

    /* pos apunta al nodo encontrado */
    if (out) *out = pos->dato;
    return 1;
}

/* barrido in-orden; por cada nodo mostrar también codigo de hijos (si existen) */
static void inorden(NodoABB *n, int *contador) {
    if (!n) return;

    inorden(n->izq, contador);

    printf("------------------------------------------\n");
    printf("DNI: %lld \n|Nombre: %s \n|Servicios: %s \n|Domicilio: %s\n|Mail: %s \n|telefono: %s \n",
        n->dato.DNI,
        n->dato.apellido_y_nombre,
        n->dato.servicios,
        n->dato.domicilio,
        n->dato.mail,
        n->dato.telefono
    );

    printf("   Hijo izq: %d ; Hijo der: %d\n",
        n->izq ? n->izq->dato.DNI : 0,
        n->der ? n->der->dato.DNI : 0
    );

    *contador += 1;

    inorden(n->der, contador);
}
/* ----------- Mostrar Todo EL Arbol----------- */
void ABB_mostrar(const ABB *t) {
    printf("---- ABB ----\n");
    int contador=0;
    inorden(t->raiz, &contador);
    printf("\n Cantidad ABB: %d\n",  contador);
}

/* ----------- Liberar Espacio----------- */
static void liberar_nodo(NodoABB *n) {
    if(!n) return;
    liberar_nodo(n->izq);
    liberar_nodo(n->der);
    free(n);
}

void ABB_Liberar_Estructura(ABB *t) {
    liberar_nodo(t->raiz);
    t->raiz = NULL;
}


#endif
