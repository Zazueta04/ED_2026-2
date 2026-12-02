#include <arbol.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>

int arbolComparar(void* aa, void* bb);
void imprimir(void *dato);
void imprimirCaracter(void *dato);


int main (){
	int dato;
	int opcion;
	char exp[100], ultima[100] = "";
	double valores[128];
	int capturada[128];

	//Practica 6
	Arbol arbolExp;
	arbolExp.comparar = NULL;
	arbolExp.raiz = NULL;

	do{
		printf("\n\n EXPRESION: %s", ultima);
		printf("\n\n [0] CAPTURAR EXPRESION");
		printf("\n [1] IMPRIMIR ARBOL DE EXPRESION");
		printf("\n [2] EVALUAR EXPRESION");
		printf("\n [3] TERMINAR PROGRAMA");
		printf("\n Opcion: ");
		scanf("%d",&opcion);

		switch(opcion){
			case 0:
				printf("\n Expresion: ");
				scanf("%99s",exp);
				if(!validarExpresion(exp)){
					printf(" Expresion no valida.");
					break;
				}
				liberarArbol(arbolExp.raiz);//se libera la expresion anterior
				crearArbolExpresion(&arbolExp,exp);
				strcpy(ultima,exp);
				break;
			case 1:
				if(arbolExp.raiz)
					imprimirArbol(arbolExp,imprimirCaracter);
				break;
			case 2:
				if(!arbolExp.raiz)
					break;
				for(int i=0;i<128;i++)
					capturada[i]=0;
				capturarValores(arbolExp.raiz,valores,capturada);
				printf("\n Resultado = %.2f",evaluarArbol(arbolExp.raiz,valores));
				break;
			case 3:
				liberarArbol(arbolExp.raiz);
				break;
		}
	}while(opcion != 3);

	Nodoa *raiz = crearNodoa( crearEntero(4) );
	raiz->izq = crearNodoa(crearEntero(2) );
	raiz->izq->izq = crearNodoa(crearEntero(1) );
	raiz->izq->dch = crearNodoa(crearEntero(3) );
	raiz->dch =  crearNodoa(crearEntero(6) );	
	raiz->dch->izq =  crearNodoa(crearEntero(5) );
	raiz->dch->dch = crearNodoa(crearEntero(7) );
	Arbol arbol;
	arbol.comparar=arbolComparar;
	arbol.raiz = raiz;

	
	printf("\n Altura %lld", altura(arbol));
	printf("\n Altura %lld", alturaI(arbol));
	printf("\n PREORDEN");
	imprimirOrden(arbol,imprimir,PREORDEN);
	printf("\n ORDEN");
	imprimirOrden(arbol,imprimir,ORDEN);
	printf("\n POSTORDEN");
	imprimirOrden(arbol,imprimir,POSTORDEN);
	printf("\n Ingresa 0 para dejar de insertar\n");
	do {
		printf("\n Insertar: ");
		scanf("%d", &dato);
		
		if (dato != 0) {
			insertarArbolO(&arbol, crearEntero(dato));
			printf("\n Arbol actual:\n");
			imprimirArbol(arbol, imprimir);
		}
		
	} while (dato != 0);
	
	printf("\n Buscar dato: ");
	scanf("%d",&dato);	
	if (buscarArbol(arbol, crearEntero(dato)) != NULL)
		printf(" El dato se encontro en el arbol.\n");
	else
		printf(" No se encontro el dato.\n");
	
	printf("\n Eliminar dato: ");
	scanf("%d",&dato);
	eliminarArbol(&arbol, crearEntero(dato));
	imprimirArbol(arbol,imprimir);
	
	printf("\n Equilibrar arbol: \n");
	equilibrarArbol(&arbol);
	imprimirArbol(arbol,imprimir);
	
	printf("\n Invertir arbol. \n");
	flipArbol(&arbol);
	imprimirArbol(arbol,imprimir);
	
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


int arbolComparar(void* aa, void* bb){
	int a = *(int*)aa;
	int b = *(int*)bb;
	
	if (a>b)return 1;
	else if (a<b) return -1;
	else return 0;
}


void imprimir(void *dato)
{
	int a = *(int*)dato;
	printf("%d ",a);
}

void imprimirCaracter(void *dato)
{
	int a = *(int*)dato;
	printf("%c ",a);
}