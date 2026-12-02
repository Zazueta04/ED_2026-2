#include "Lista.h"
#include "Nodo.h"
#include <stdlib.h>


void imprimirLista(Lista lista,fn_imprimir imprimir){
	
    Nodo *aux;
	if(!lista.inicio)
	{
		printf("\n Lista vacia.\n");
		return;
	}	
	printf("\n [CANT %lld]Lista: \n->",lista.cant);
	aux = lista.inicio;
	while( aux )
	{
		imprimir(aux->dato);
		printf(" -> ");
		aux = aux->sig;
	}
}

void eliminarLista(Lista *lista)
{
	if( !lista->inicio) return;
	Nodo *aux;
	while( lista->inicio)
	{
		aux = lista->inicio;
		lista->inicio = lista->inicio->sig;
		free(aux);
	}
	lista->fin = lista->inicio;
	lista->cant = 0;
}

void insertarFinal(Lista *lista,void *dato)
{
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = crearNodo(dato);
		lista->cant++;
		return;
	}
	lista->fin->sig = crearNodo(dato);
	lista->fin = lista->fin->sig;
	lista->cant++;
}

void eliminarDato(Lista *lista,void *dato,fn_comparar comparar)
{	
	if(!lista->inicio)
		return;
	
	for(Nodo *ant=NULL,*elim=lista->inicio ; elim ; ant = elim , elim = elim->sig)
	{
		if( comparar( dato , elim->dato ) == 0)
		{
			if( lista->inicio == elim)//si es el primer
				lista->inicio = elim->sig;
			else
				ant->sig = elim->sig;//si se encuentra en medio
			if( lista->fin == elim)//si es el ultimo
				lista->fin = ant;
			free(elim);
			lista->cant--;
			printf("Alumno borrado\n");
			return;
		}
	}	
}

int buscarDato(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return 0;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return 1;
		lista.inicio = lista.inicio->sig;
	}
	
	return 0;
}

void ordenarLista(Lista *lista,fn_comparar comparar,Orden orden)
{
	lista->comparar = comparar;
	lista->orden = orden;
	if(orden == NINGUNO)
		return;
	for( Nodo *i = lista->inicio ; i ; i = i->sig)
	{
		Nodo *cmp = i;
		for( Nodo *j = i->sig ; j ; j = j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato)>0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato)<0)
				cmp = j;			
		}
		if(cmp!=i)
			swapNodo(i,cmp);
	}
}
void insertarOrdenado(Lista *lista, void *dato) {
    Nodo *aux = crearNodo(dato);
    if (aux == NULL) return;


    if (lista->inicio == NULL) {
        lista->inicio = aux;
        lista->cant++;
        return;
    }

    // Insertar al inicio 
    if ((lista->orden == ASCENDENTE && lista->comparar(dato, lista->inicio->dato) <= 0) ||
        (lista->orden == DESCENDENTE && lista->comparar(dato, lista->inicio->dato) >= 0)) {
        aux->sig = lista->inicio;
        lista->inicio = aux;
        lista->cant++;
        return;
    }

    Nodo *actual;
    for (actual = lista->inicio; actual != NULL; actual = actual->sig) {
        
        // Insertar en medio 
        if (actual->sig != NULL) {
            if ((lista->orden == ASCENDENTE && 
                 lista->comparar(dato, actual->dato) >= 0 && 
                 lista->comparar(dato, actual->sig->dato) <= 0) ||
                (lista->orden == DESCENDENTE && 
                 lista->comparar(dato, actual->dato) <= 0 && 
                 lista->comparar(dato, actual->sig->dato) >= 0)) {
                
                aux->sig = actual->sig;
                actual->sig = aux;
                lista->cant++;
                return;
            }
        } 
        // Insertar al final
        else {
            actual->sig = aux;
            aux->sig = NULL;
            lista->cant++;
            return;
        }
    }
}

Lista inicializarLista(void) 
{
    return (Lista){.inicio = NULL, .fin = NULL, .cant = 0, .orden = NINGUNO};
}