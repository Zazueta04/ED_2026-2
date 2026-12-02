#include "ListaD.h"

ListaD inicializarListaD(void)
{
	return (ListaD){.inicio=NULL,.fin=NULL,.cant=0,.orden=NINGUNO,.comparar=NULL};
}
void insertarOrdenadoD(ListaD *lista,void *dato)
{
	if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
		insertarInicioD(lista,dato);
	else if( lista->comparar(dato,lista->fin->dato) > 0)
		insertarFinalD(lista,dato);
	else
	{
		Nodod *nuevo = crearNodod(dato);
		Nodod *q = lista->inicio;
		Nodod *p = q->sig;
		while( lista->comparar(dato,p->dato) > 0) 
		{
			q = p;
			p = p->sig;
		}
		q->sig = nuevo;
		nuevo->ant = q;
		nuevo->sig = p;
		p->ant = nuevo;
		lista->cant++;
	}	
}

void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.inicio;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->sig;
	}while( aux && aux!= lista.inicio);
}
void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.fin;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->ant;
	}while( aux && aux!= lista.fin);
}

void eliminarListaD(ListaD *lista,fn_free liberar)
{
	if (!lista->inicio)return;
	Nodod *aux;

	while(lista->inicio){
		aux=lista->inicio;
		lista->inicio=lista->inicio->sig;
		liberar(aux->dato);
		free(aux);
	}
	lista->fin=NULL;
	lista->cant=0;
}

void insertarInicioD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->sig = lista->inicio;
		lista->inicio->ant = nuevo;
		lista->inicio = nuevo;
	}
	lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->ant = lista->fin;
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
	}
	lista->cant++;
	
}
void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{
	{	
	if(!lista->inicio)return;
		
	
	for(Nodod *elim=lista->inicio ; elim!=NULL ; elim = elim->sig)
	{
		if( comparar( dato , elim->dato ) == 0)
		{
			if(lista->inicio==lista->fin)//si es el unico elemento
				lista->inicio=lista->fin=NULL;
			
			else if( lista->inicio == elim){//si es el primer elemento
				lista->inicio = elim->sig;
				lista->inicio->ant=NULL;		
			}
			else if (lista->fin ==elim){//si es el ultimo elemento
				lista->fin = elim->ant;
				lista->fin->sig=NULL;
			}
			else{//si esta en medio
				elim->ant->sig= elim->sig;
				elim->sig->ant= elim->ant;
			}
			free(elim);
			lista->cant--;
			printf("Elemento borrado\n");
			return;
		}
	}	
}
}
int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)return 0;
	Nodod* aux=lista.inicio;
	while (aux){
		if(comparar(dato,aux->dato)==0) {
			return 1;
		}
		aux=aux->sig;
	}
		
	return 0;
}
void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
	
}

void transformarListaD(ListaD* lista){
	if (lista->inicio==NULL)
		return;
	if(lista->fin->sig==lista->inicio){
		lista->fin->sig=NULL;
		printf("Lista en bucle..\n");
	}
	else{
		lista->fin->sig=lista->inicio;
		printf("Lista sin bucle..\n");
	}
}

void insertarPosicionD(ListaD* lista,void *dato,int pos){
	if(pos<0 || pos>lista->cant){
		printf("Posicion invalida\n");
		return;
	}
	if(pos==0){
		insertarInicioD(lista,dato);
		return;
	}
	if(pos==lista->cant){
		insertarFinalD(lista,dato);
		return;
	}
	Nodod *nuevo=crearNodod(dato);
	Nodod *aux=lista->inicio;
	for(int i=0;i<pos-1;i++){
		aux=aux->sig;//mover el apuntador hasta la posicion anterior a donde se va insertar
	}
	nuevo->sig=aux->sig;//unimos el nuevo con el siguiente del actual
	nuevo->ant=aux;//unimos al nuevo anterior con el actual
	aux->sig->ant=nuevo;//enlazamos el anterior del siguiente con el nuevo
	aux->sig=nuevo;//enlazamos el siguiente del actual con el nuevo
	lista->cant++;
}