#ifndef CANCION_H
#define CANCION_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Nodo.h>
#include "ListaD.h"
#include <Cola.h>

#define MAXCADENA 20

typedef struct 
{
    char nombre[MAXCADENA];
    char autor[MAXCADENA];
    short int release_date;
}Cancion;

typedef struct
{
	Cancion *cancion;
	size_t cant;
}Canciones;//arreglo ir sumando cada que cree una cancion deben ser 15


Canciones cargarCanciones(void); 
void imprimirCanciones(Canciones);
void imprimirCancion(void*);
void imprimirNombre(void*);
void listaReproduccion(Cola cola);
void agregarCancion(Canciones*, Cola*);
Nodo* anteriorCancion(Cola* cola,Nodo* actual);
Nodo* siguienteCancion(Cola* cola,Nodo* actual);
Nodo* reiniciarPlaylist(Cola* cola,Nodo* inicio);
void eliminarCancion(Cola *cola);
void limpiarPantalla(void);
Nodo* anteriorCancionD(ListaD* lista, Nodod *actual);
Nodo* siguienteCancionD(ListaD *lista, Nodod* actual);
#endif