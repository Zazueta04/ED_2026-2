#ifndef HEAP_H
#define HEAP_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>
#include <arbol.h>
#include <string.h>
#include <time.h>

typedef enum
{
	HEAPMIN = -1,
	HEAPMAX = 1	
}HeapType;

typedef struct
{
	void **datos;
	size_t cant;
	HeapType type;
	fn_comparar comparar;
}Heap;
typedef struct{
	char nombre[50];
	int paginas;
} Archivo;

void insertarHeap(Heap*,void*);
void* removerHeap(Heap*);
void imprimirHeap(Heap*,fn_imprimir);
void eliminarArchivo(Heap*, size_t);
void intercambio(Heap*,Pila,int*);
void heapify_up(Heap *);
void vaciarCola(Heap*);
void cambiarPrioridad(Heap *);
void mostrarCola(Heap *);
void agregarArchivo(Heap *);
void procesarArchivo(Heap *);
void opcionEliminar(Heap *);
Archivo *crearArchivo(const char* , int);
int compararArchivo(void*,void*);
void imprimirArchivo(void*);
void mostrarTop5(Heap *);
void imprimirArbolHeap(Heap*, size_t, int, fn_imprimir);
int *crearEntero(int);
int compararEntero(void*,void*);
void imprimir(void*);

//void heapify(Heap*) __attribute__((alias("heapify_up")));
#define heapify heapify_up
/*
typedef void (*Heapify)(Heap*);
const Heapify heapify = heapify_up;
*/
void heapify_down(Heap *);
#endif