#include "heap.h"

void insertarHeap(Heap *heap,void *dato)
{
	if( heap->cant!= 0)
	{
		//Agregar
		void **aux = NULL;
		while(!aux)
		{
			aux = realloc(heap->datos, (heap->cant+1)*sizeof(void*));
		}
		heap->datos = aux;
	}
	else
	{
		//Crear
		heap->datos = calloc(1,sizeof(void*));
	}
	heap->datos[ heap->cant++] = dato;
	//HEAPIFY
	heapify_up(heap);
}

void* removerHeap(Heap *heap)
{
	void *dato = NULL;
	if(heap->cant)
	{
		dato = heap->datos[0];
		heap->datos[0] = heap->datos[--heap->cant];		
		heap->datos = realloc(heap->datos, (heap->cant)*sizeof(void*));		
		//HEAPIFY
		heapify_down(heap);
	}	
	return dato;
}

void imprimirHeap(Heap *heap,fn_imprimir imprimir)
{
	printf("\n HEAP:");
	for(int i=0;i< heap->cant ; i++)
	{
		printf(" ");
		imprimir(heap->datos[i]);
	}
}


void intercambios(Heap *heap,Pila pila, int *arrNum)
{
	while(!pilaVacia(pila))
	{
		int padre = *(int*)pop(&pila);
		int cambio = padre;
		int izq = 2*padre+1;
		int dch = 2*padre+2;
		if( dch < heap->cant && heap->comparar(heap->datos[dch],heap->datos[cambio]) == heap->type )
			cambio = dch;
		if( heap->comparar(heap->datos[izq],heap->datos[cambio])  == heap->type)
			cambio = izq;
		if( cambio != padre)
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] =  heap->datos[cambio];
			heap->datos[cambio] =  aux;
			if( cambio < heap->cant/2 )
				push(&pila,&arrNum[cambio]);
		}
	}
}


void heapify_up(Heap *heap)
{
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
	{
		arrNum[i]=i;
		push(&pila,&arrNum[i]);
	}
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}


void heapify_down(Heap *heap)
{
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
		arrNum[i]=i;
	push(&pila,&arrNum[0]);
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}
///////////////////
//PRACTICA 6 /////
//////////////////


void cambiarPrioridad(Heap *heap)
{
    if (heap->type == HEAPMIN) {
        heap->type = HEAPMAX;
    } else {
        heap->type = HEAPMIN;
    }

    if (heap->cant > 1) {
        heapify_up(heap);
    }
	printf("\nPRIORIDAD CAMBIADA\n");
}

void imprimirArbolHeap(Heap *heap, size_t indice, int nivel, fn_imprimir imprimir)
{
    if (indice >= heap->cant) return;

    int i;
    size_t der = 2 * indice + 2;
    size_t izq = 2 * indice + 1;

    printf(" ");
    imprimir(heap->datos[indice]);

    if (der < heap->cant) {
        printf("\n");
        for (i = 0; i < nivel + 1; i++) {
            if (i == nivel)
                printf(" |____R ");
            else
                printf(" |      ");
        }
        imprimirArbolHeap(heap, der, nivel + 1, imprimir);
    }

    if (izq < heap->cant) {
        printf("\n");
        for (i = 0; i < nivel + 1; i++) {
            printf(" |      ");
        }
        printf("\n");
        for (i = 0; i < nivel + 1; i++) {
            if (i == nivel)
                printf(" |____L ");
            else
                printf(" |      ");
        }
        imprimirArbolHeap(heap, izq, nivel + 1, imprimir);
    }
}
void mostrarCola(Heap *heap)
{
    if (heap->cant == 0) {
        printf("\nLa cola esta vacia\n");
    } else {
        imprimirHeap(heap, imprimirArchivo);
        printf("\n----Arbol----\n");
        imprimirArbolHeap(heap, 0, 0, imprimirArchivo);
        printf("\n");
    }
}
void agregarArchivo(Heap *heap)
{
    int paginas = 1 + rand() % 50;
    char nombre[50];
    sprintf(nombre, "Doc_%d.pdf", 100 + rand() % 900);
    insertarHeap(heap, crearArchivo(nombre, paginas));
    printf("\nArchivo agregado: %s (%d pags)\n", nombre, paginas);
}
void eliminarArchivo(Heap *heap, size_t pos)
{
    free(heap->datos[pos]);

    if (pos != heap->cant - 1) {
        heap->datos[pos] = heap->datos[heap->cant - 1];
    }
    heap->cant--;

    if (heap->cant == 0) {
        free(heap->datos);
        heap->datos = NULL;
    } else {
        heap->datos = realloc(heap->datos, heap->cant * sizeof(void*));
    }

    if (heap->cant > 1) {
        heapify_up(heap);
    }
}
void procesarArchivo(Heap *heap)
{
    if (heap->cant == 0) {
        printf("\nNo hay archivos disponibles\n");
    } else if (heap->cant == 1) {
        Archivo *ultimo = (Archivo*)heap->datos[0];
        printf("\nImprimiendo: %s (%d pags)\n", ultimo->nombre, ultimo->paginas);
        free(ultimo);
        free(heap->datos);
        heap->datos = NULL;
        heap->cant = 0;
    } else {
        Archivo *atendido = (Archivo*)removerHeap(heap);
        printf("\nImprimiendo: %s (%d pags)\n", atendido->nombre, atendido->paginas);
        free(atendido);
    }
}


void vaciarCola(Heap *heap) {
    if (heap->datos != NULL) {
      
        for (size_t i = 0; i < heap->cant; i++) {
            free(heap->datos[i]);
        }
       
        free(heap->datos);
        heap->datos = NULL;
    }
   
    heap->cant = 0;
}
void opcionEliminar(Heap *heap)
{
    if (heap->cant == 0) {
        printf("\nLa cola esta vacia\n");
        return;
    }

    for (size_t i = 0; i < heap->cant; i++) {
        printf(" %d->", (int)i);
        imprimirArchivo(heap->datos[i]);
        printf("\n");
    }

    int pos;
    printf("Ingrese la posicion que quiere eliminar: ");
    scanf("%d", &pos);

    if (pos >= 0 && (size_t)pos < heap->cant) {
        eliminarArchivo(heap, (size_t)pos);
        printf("\nArchivo eliminado.\n");
    } else {
        printf("\nPosicion invalida.\n");
    }
}

Archivo* crearArchivo(const char* nombre, int paginas) {
    Archivo* dato = (Archivo*)calloc(1, sizeof(Archivo));
    strcpy(dato->nombre, nombre);
    dato->paginas = paginas;
    return dato;
}

void imprimirArchivo(void* dato) {
    Archivo* a = (Archivo*)dato;
    printf("[%s | %d pags]", a->nombre, a->paginas);
}

int compararArchivo(void* pa, void* pb) {
    Archivo* a = (Archivo*)pa;
    Archivo* b = (Archivo*)pb;
    if (a->paginas < b->paginas) return -1;
    if (a->paginas > b->paginas) return 1;
    return 0;
}

void mostrarTop5(Heap *heap){
	printf("\n--- PRIMEROS 5 ARCHIVOS (%s) ---\n", 
    heap->type == HEAPMIN ? "MIN-HEAP" : "MAX-HEAP");
		   
	if (heap->cant == 0 || heap->datos == NULL){
		printf("Cola vacia.\n");
		return;
	}
	
	size_t i, limite;
	if (heap->cant>5){
	limite= 5;
	}else{
	limite= heap->cant;
	}
	
	for(i=0;i<limite;i++){
		printf(" [%d] ",(int)i);
		imprimirArchivo(heap->datos[i]);
		printf("\n");
	}
}

int *crearEntero(int num)
{
	int *dato = calloc(1,sizeof(int));
	*dato = num;
	return dato;
	
}

void imprimir(void *dato)
{
	printf("%d",*(int*)dato);
}

int compararEntero(void *pa,void *pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if(a<b)return -1;
	if(a>b)return 1;
	else return 0;
}