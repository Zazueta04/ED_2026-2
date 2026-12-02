
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Pila.h"
#include <iostring.h>
void limpiarPantalla(void);
void ordenarPila(Pila *original);
void esPalindromo(char *texto);
void encontrarPares(char* texto);
void imprimirInt(void *dato);
int main(){
	char texto[100];
	int opc;
	int c;
	do{
		printf("1. Palindromo\n");
		printf("2. Revisar aperturas y cierres\n");
		printf("3. Ordenar pila\n");
		printf("4. Salir\n");
	    scanf("%d",&opc);
		
		switch(opc){
			
			
			case 1:
		    printf("Ingrese una cadena:\n");
	        scanf("%s",texto);
			esPalindromo(texto);

				while ((c = getchar()) != '\n' && c != EOF);
			    printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
			break;
			case 2:
			printf("Ingrese una cadena:\n");
	        scanf("%s",texto);
			encontrarPares(texto);
				while ((c = getchar()) != '\n' && c != EOF);
			    printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
			break;
			case 3:{
			Pila *pilaDesordenada=crearPila();
			*pilaDesordenada=inicializarPila(-1);
			int *n1 = malloc(sizeof(int)); *n1 = 5; push(pilaDesordenada, n1);
			int *n2 = malloc(sizeof(int)); *n2 = 8; push(pilaDesordenada, n2);
			int *n3 = malloc(sizeof(int)); *n3 = 3; push(pilaDesordenada, n3);
			int *n4 = malloc(sizeof(int)); *n4 = 4; push(pilaDesordenada, n4);
			int *n5 = malloc(sizeof(int)); *n5 = 7; push(pilaDesordenada, n5);
			
			printf("\n=====PILA DESORDENADA=====\n");
			imprimirPila(*pilaDesordenada, imprimirInt);
			printf("\n=====PILA ORDENADA=====\n");
		    ordenarPila(pilaDesordenada);
			imprimirPila(*pilaDesordenada, imprimirInt);
			printf("\nPresione Enter para continuar...\n");
            getchar();
			}
			break;
			case 4:
			printf("\nFin del programa...\n");
			printf("\nPresione Enter para continuar...\n");
                getchar();
                limpiarPantalla();
			break;
			
			
			
			default:
			printf("Opcion Invalida\n");
			printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
			break;
		}
		}while(opc!=4);
	
	return 0;
}
	
void limpiarPantalla(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void esPalindromo(char *texto){
	
	Pila pila=inicializarPila(-1);
	void *aux;
	char ArregloAux[100];
	char TextoLimpio[100];
	int j=0;

	for(int i=0;i<texto[i];i++){
		 if (texto[i]!=' '){
			TextoLimpio[j]=texto[i];
			push(&pila,(void*)(size_t)TextoLimpio[j]);
            j++;			
		 }
	}
 TextoLimpio[j]='\0';
 
int i=0;
while(!pilaVacia(pila)){
	 aux=pop(&pila);
	 ArregloAux[i]=(char)(size_t)aux;
	 i++;
 }
 ArregloAux[i]='\0';
 
 if(strcmp(TextoLimpio,ArregloAux)==0)printf("Es palindromo\n");
	 else printf("No es palindromo\n");
	 
}

//verificar que el parentesis corchetes o llaves abran y cierren correctamente ej. {x}),{[x]},({x}.
void encontrarPares(char* texto){
	Pila pila=inicializarPila(-1);
	int i=0;
    int match=0;	
	while(texto[i]!='\0'){
	if(texto[i]=='('|| texto[i]=='{'||texto[i]=='['){
		push(&pila,(void*)(size_t)texto[i]);//guardo la apertura
	}else if(texto[i]==')'|| texto[i]=='}'||texto[i]==']'){
			if(pilaVacia(pila)){
				printf("No abren y cierran correctamente\n");
				return;
			}
	char apertura=(char)(size_t)pop(&pila);
    if ((texto[i]==')' && apertura =='(') || (texto[i]=='}' && apertura =='{') || (texto[i]==']' && apertura =='[')){
		 match++;
	   }else{
		   printf("No abren y cierran correctamente\n");
		   return;
	   }			
	}			
	i++;
}	
if(pilaVacia(pila) && match > 0){
		printf("Abren y cierran correctamente\n");
	}else{
		printf("No abren y cierran correctamente\n");
	}

}

void imprimirInt(void *dato){
	printf("%d", *(int*)dato);
}