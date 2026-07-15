#ifndef SCORE_H
#define SCORE_H

#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int num;
    char nombre[32];     /* nombre asociado al score */
} infoABB;

typedef struct nodoABB
{
    infoABB dato;
    struct nodoABB *izq;
    struct nodoABB *der;
} nodoABB;

/* variables globales de score */
int g_vasosLlenos = 0;
int g_movimientos = 0;
clock_t g_startTime = 0;
nodoABB *g_raizScore = NULL;

void startScore()
{
    g_vasosLlenos = 0;
    g_movimientos = 0;
    g_startTime = clock();
}

double obtenerTiempo()
{
    if (g_startTime == 0)
        return 0.0;
    return (double)(clock() - g_startTime) / CLOCKS_PER_SEC;
}

nodoABB *crea_nodoABB(infoABB dato)
{
    nodoABB *nuevo = (nodoABB*)malloc(sizeof(nodoABB));
    if (nuevo != NULL)
    {
        nuevo->dato = dato;
        nuevo->izq = NULL;
        nuevo->der = NULL;
    }
    return nuevo;
}

void insertaABB(nodoABB  **raiz, infoABB dato)
{
    nodoABB *nuevo = NULL;
    if(*raiz == NULL)
    {
        nuevo = crea_nodoABB(dato);
        *raiz = nuevo;
    }
    else 
    {
        if(dato.num < (*raiz)->dato.num)
            insertaABB(&(*raiz)->izq, dato);
        else
            insertaABB(&(*raiz)->der, dato);
    }
}

void enorden(nodoABB *raiz)
{
    if(raiz != NULL)
    {
        enorden(raiz->izq);
        printf("%d %s\n", raiz->dato.num, raiz->dato.nombre);
        enorden(raiz->der);
    }
}

void mostrarTablaScores()
{
    if (g_raizScore == NULL)
    {
        printf("no hay scores guardados\n");
    }
    else
    {
        printf("scores guardados en orden\n");
        enorden(g_raizScore);
    }
}

/* recorrido en orden descendente para mostrar top N desde ABB */
void enordenDescTopN(nodoABB *raiz, int *cont, int N)
{
    if (raiz == NULL || *cont >= N)
        return;

    /* primero derecha para ir de mayor a menor */
    enordenDescTopN(raiz->der, cont, N);

    if (*cont < N)
    {
        /* formato: numero nombre */
        printf("%5d  %s\n", raiz->dato.num, raiz->dato.nombre);
        (*cont)++;
    }

    enordenDescTopN(raiz->izq, cont, N);
}

/* muestra los 3 scores mas altos usando el ABB */
void mostrarTop3ABB(void)
{
    int cont = 0;

    if (g_raizScore == NULL)
    {
        printf("no hay scores guardados\n");
        return;
    }

    printf("Top 3 scores:\n");
    enordenDescTopN(g_raizScore, &cont, 3);
}

/* inserta un score en el arbol usando la logica ya hecha */
void guardarScore(int valor, const char nombre[])
{
    infoABB dato;
    dato.num = valor;

    if (nombre != NULL)
    {
        strncpy(dato.nombre, nombre, sizeof(dato.nombre) - 1);
        dato.nombre[sizeof(dato.nombre) - 1] = '\0';
    }
    else
    {
        dato.nombre[0] = '\0';
    }

    insertaABB(&g_raizScore, dato);
}

/* helper recursivo: recorre en orden descendente y guarda top N en archivo txt */
void guardarTopN_enArchivo_rec(nodoABB *raiz, int *cont, int N, FILE *f)
{
    if (raiz == NULL || *cont >= N)
        return;

    /* primero derecha para ir de mayor a menor */
    guardarTopN_enArchivo_rec(raiz->der, cont, N, f);

    if (*cont < N)
    {
        /* guarda con formato: numero nombre */
        fprintf(f, "%d %s\n", raiz->dato.num, raiz->dato.nombre);
        (*cont)++;
    }

    guardarTopN_enArchivo_rec(raiz->izq, cont, N, f);
}

/* guarda los 3 scores mas altos en scores.txt */
void guardarTop3EnArchivo(void)
{
    FILE *f;
    int cont = 0;

    f = fopen("scores.txt", "w");
    if (f == NULL)
        return;

    guardarTopN_enArchivo_rec(g_raizScore, &cont, 3, f);

    fclose(f);
}

/* carga scores desde scores.txt al ABB al iniciar el programa */
void cargarScoresDesdeArchivo(void)
{
    FILE *f;
    infoABB dato;

    f = fopen("scores.txt", "r");
    if (f == NULL)
        return;

    /* lee formato: numero nombre */
    while (fscanf(f, "%d %31s", &dato.num, dato.nombre) == 2)
    {
        insertaABB(&g_raizScore, dato);
    }

    fclose(f);
}

#endif

