#include "Cancion.h"

Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"Despacito","Luis Fonsi",2017},
		(Cancion){"Gangnam Style","PSY",2012},
		(Cancion){"Shape of You","Ed Sheeran",2017},
		(Cancion){"See You Again","Wiz Khalifa",2015},
		(Cancion){"Uptown Funk","Mark Ronson",2014},
		(Cancion){"Sorry","Justin Bieber",2015},
		(Cancion){"Sugar","Maroon 5",2015},		
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%lld",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}

Nodo* anteriorCancion(Cola *cola, Nodo *actual) {
    if (cola->cant<=1) {
        printf("\nNo hay cancion anterior disponible.\n");
        return cola->inicio;
    }
   if(cola->cant==1 && actual==cola->inicio){
	   printf("Estas en la primera cancion\n");
	   return cola->inicio;
   }
    int tam = cola->cant;
    for (int i = 0; i < tam - 1; i++) {
        enqueue(cola, dequeue(cola));
    }
  return cola->inicio;
}
Nodo* siguienteCancion(Cola *cola, Nodo* actual) {
    if (!cola || !cola->inicio) {
        printf("\nNo hay canciones en la lista.\n");
        return NULL;
    }
  
    enqueue(cola, dequeue(cola));
    return cola->inicio;
}
void agregarCancion(Canciones *canciones, Cola *cola){
	if (canciones->cant == 0){
		printf("\nNo hay canciones disponibles\n");
		return;
	}
	printf("\n---Canciones Disponibles---\n");
	for(int i=1;i<=canciones->cant;i++){
		printf("[%d]. |",i);
		imprimirCancion(&canciones->cancion[i-1]);
		printf("\n");
	}
   
	
	int opc;
	printf("\nSeleccione el numero de la cancion a agregar:\n");
	scanf("%d",&opc);

	if(opc < 1 || opc > (int)canciones->cant){
		printf("\nOpcion invalida\n");
		return;
	}
	
	listaReproduccion(*cola);
	
	int pos;
	printf("\nSeleccione la posicion donde desea agregar la cancion:\n");
	scanf("%d",&pos);
	int posaux=pos-1;
	if (cola->cant == 0 || cola->inicio == NULL || posaux>= cola->cant) {
        enqueue(cola, &canciones->cancion[opc - 1]);
    } else {
        insertarPosCola(cola, &canciones->cancion[opc - 1], posaux);
    }
	printf("\nCancion agregada con exito!\n");
	listaReproduccion(*cola);
}



void listaReproduccion(Cola cola){
	if (!cola.inicio || cola.cant==0){
		printf("La lista de reproduccion esta vacia.\n");
		return;
	}

printf("\n---Lista de Reproduccion---\n");
Nodo* aux=cola.inicio;
int i=1;
while (aux){
	printf("\n");
	printf("[%d].|",i);
	imprimirCancion(aux->dato);
	aux=aux->sig;
	i++;
	if(aux==cola.inicio) break;
}
}

void eliminarCancion(Cola *cola){
	if(!cola->inicio){
	return;
	}
	
	listaReproduccion(*cola);//Mostramos Menu de canciones en la cola
	
	int opc;
	int tam=cola->cant;
	
	printf("\nSeleccione el numero de la cancion a eliminar:\n");
	scanf("%d",&opc);
	
	if (opc<1 || opc>tam){
		printf("\nOpcion invalida\n");
		return;
	}
    int pos = opc-1;
	
    for(int i=0;i<pos;i++){
		enqueue(cola,dequeue(cola));
	}
	dequeue(cola);//cuando estamos en la posicion que queremos eliminar, desencolamos el dato
    
	for(int i=0;i<tam-pos-1;i++){//decrementamos la cantidad de elementos en la cola
		enqueue(cola,dequeue(cola));	
	}//no podemos hacer un contador  de la cola tenemos que ir desencolando hasta que 
	//coincida con el opc y no lo encolamos y seguimos encolando
	printf("\nCancion eliminada con exito!\n");
	listaReproduccion(*cola);
}

Nodo* reiniciarPlaylist(Cola* cola,Nodo* inicio){
if(cola->inicio==NULL){					
	printf("La lista de reproduccion esta vacia.\n");
	return NULL;
}
Nodo* temp = cola->inicio;
while(cola->inicio!=inicio){
	enqueue(cola, dequeue(cola));	
	
	if(cola->inicio==temp){
	   printf("\nLa cancion inicial ya no existe\n");
	   break;
}
}

printf("\n--- Reproduccion reiniciada a la primera cancion ---\n");
return cola->inicio;
}
void limpiarPantalla(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

Nodo* anteriorCancionD(ListaD* lista, Nodod *actual){
    if (lista->cant<=1) {
        printf("\nNo hay cancion anterior disponible.\n");
        return lista->inicio;
    }
   if(lista->cant==1 && actual==lista->inicio){
	   printf("Estas en la primera cancion\n");
	   return lista->inicio;
   }
   lista->inicio=lista->inicio->ant;
   
  return lista->inicio;
}



Nodo* siguienteCancionD(ListaD *lista, Nodod* actual) {
    if (!lista || !lista->inicio) {
        printf("\nNo hay canciones en la lista.\n");
        return NULL;
    }
lista->inicio=lista->inicio->sig;

    return lista->inicio;
}