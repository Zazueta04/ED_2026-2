#include "Cola.h"

Cola *crearCola(void)
{
	return (Cola*)calloc(1,sizeof(Cola));
}

Cola inicializarCola(void)
{
	return (Cola){.inicio=NULL,.fin=NULL,.cant=0};
}

void transformarCola(Cola* cola){
	if (cola->inicio==NULL)
		return;
	
	if(cola->fin->sig==cola->inicio){
		cola->fin->sig=NULL;
		printf("Cola sin bucle..\n");
	}
	    else{
		cola->fin->sig=cola->inicio;
		printf("Cola en bucle..\n");
	}
}

void enqueue(Cola *cola,void *dato)//insertar al final
{
	if (!cola->inicio){
		cola->inicio=cola->fin=crearNodo(dato);
		cola->cant++;
		return;
	}
	cola->fin->sig=crearNodo(dato);
	cola->fin=cola->fin->sig;
	cola->cant++;
}

void enqueueN(Cola *cola,Nodo* nodo)
{
	if(cola->inicio==NULL)
		nodo->sig=NULL;
	
	if(!cola->inicio){
	cola->inicio=cola->fin=nodo;
	}else{
		cola->fin->sig=nodo;
	    cola->fin=nodo;
	}
	cola->cant++;
}

Nodo *dequeue(Cola *cola)//eliminar de la cola
{
	if(!cola->inicio){
		return 0;
	}
	Nodo* aux= cola->inicio;
	void* dato=aux->dato;

	if(cola->inicio == cola->fin){//un solo elemento en la cola
		cola->inicio = cola->fin= NULL;
	} else{
		cola->inicio=cola->inicio->sig;//cualquier pos
		
		if(cola->fin->sig != NULL){//si es circular y apunta al inicio
			cola->fin->sig=cola->inicio;
		}
	}
	free(aux);
	cola->cant--;
	return dato;
}


Nodo* dequeueN(Cola *cola)
{
	if(!cola->inicio) return 0;
	Nodo *aux=cola->inicio;
	
	if(cola->inicio==cola->fin){
		cola->inicio=cola->fin=NULL;
	}
	else{
		cola->inicio=cola->inicio->sig;
		
		if(cola->fin->sig!=NULL){
			cola->fin->sig=cola->inicio;
		}
	}
	aux->sig=NULL;
	cola->cant--;
	return aux;
}

void imprimirCola(Cola cola,fn_imprimir imprimir)
{
	Nodo *aux;
	if (!cola.inicio){
		printf("\nCola Vacia\n");
		return;
	}

	aux=cola.inicio;
	printf("\n [CANT %lld]Cola: \n->",cola.cant);
while (aux!=NULL && aux!=cola.inicio){
		imprimir(aux);
		printf("->");
	    aux=aux->sig;
}

}

void eliminarCola(Cola *cola,fn_free liberar)
{
	if(!cola->inicio)
			return;
	if(cola->fin!=NULL){
		cola->fin=NULL;
	}
	
	Nodo* aux=cola->inicio;
	
	while(cola->inicio!=NULL && aux!=cola->inicio){
	cola->inicio=cola->inicio->sig;
	aux=aux->sig;
    liberar(aux->dato);
	cola->cant--;
	}
}

int buscarDatoCola(Cola cola,void *dato,fn_comparar comparar)
{
	if(!cola.inicio)
		return 0;
	Nodo* actual=cola.inicio;//guardamos el valor incial
	do{
		if(comparar(dato,cola.inicio->dato)==0)
			return 1;
		actual=actual->sig;
	}while(actual!=NULL && actual != cola.inicio);
	return 0;
}

void insertarPosCola(Cola *cola, void *dato,int pos){//FIFO 
if (pos<0 || pos>cola->cant){
	printf("\nPosicion invalida\n");
	return;
}
int tam=cola->cant;

 if(pos==tam){
enqueue(cola,dato);
return;
 }

for(int i=0;i<tam;i++){
	if (pos==i){
		enqueue(cola,dato);//cuando estamos en la posicion que queremos insertar, encolamos el dato
	}
	enqueue(cola,dequeue(cola)); //encolamos los elementos que vayamos quitando
 }



}