#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>


#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef struct
{
	Nodoa *raiz;
	size_t cant;
    fn_comparar comparar;	
}Arbol;

void imprimirArbol(Arbol arbol,fn_imprimir imprimir);
size_t altura(Arbol);
size_t alturaI(Arbol);
void imprimirOrden(Arbol arbol,fn_imprimir,int opcion);
void insertarArbolO (Arbol *arbol, void *dato);
void flipArbol( Arbol *arbol);
void* buscarArbol( Arbol arbol, void *dato);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);
void eliminarArbol(Arbol* arbol, void* dato);
void equilibrarArbol(Arbol* arbol);
int *crearEntero(int num);
int prioridad(int c);
int validarExpresion(char *exp);
void crearArbolExpresion(Arbol *arbol, char *exp);
void capturarValores(Nodoa *raiz, double *valores, int *capturada);
double evaluarArbol(Nodoa *raiz, double *valores);
void liberarArbol(Nodoa *raiz);

#endif