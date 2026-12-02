#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include <Cola.h>
#include "Cancion.h"
void limpiarPantalla(void);
int main(void)
{
	Canciones playlist=cargarCanciones();
        Cola* cola=crearCola();
		ListaD *lista= inicializarListaD();
        Nodo* actual=NULL;
         Nodo* inicio=NULL;
    int option,corre_programa;
	char c;
    corre_programa=1;
    

    while(corre_programa)
    {   printf("\n=========================================");
        if (actual != NULL && actual->dato != NULL) {
            printf("\n  REPRODUCIENDO: ");
            imprimirCancion(actual->dato);
        } else {
            printf("\n  REPRODUCIENDO: (Nada en reproduccion)");
        }
        printf("\n=========================================");
        printf("\n\r");
        printf("\n\r");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

        printf("\n\r Escoge opcion: ");
        scanf("%d",&option);
		while( (c=getchar())!='\n' && c!=EOF);
		switch(option)
        {
        case 0:
		        transformarLista(listaD);
				printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
                break;
        case 1:
		        actual = anteriorCancion(cola,actual);
                printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
                break;
               
        case 2:
		        actual = siguienteCancion(cola,actual);
                printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
                break;
               
        case 3:
                agregarCancion(&playlist, cola);
				if (cola->inicio != NULL && inicio == NULL) {
                    inicio = cola->inicio;//guardo el puntero al inicio
                }
				if (actual == NULL && cola->inicio != NULL) {
                    actual=cola->inicio;
            }
				printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
                break;
                
        case 4:
		        limpiarPantalla();
                listaReproduccion(*cola);
	      		printf("\nPresione Enter para continuar...");
                getchar();	
                break;
                
        case 5:
              	eliminarCancion(cola);
                if (cola->cant == 0) {
                actual = NULL;
				inicio = NULL;
            } else {
                actual = cola->inicio;
				if(inicio==NULL){
					inicio=cola->inicio;
				}
            }
			    printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
		        break;
                
        case 6:
                actual= reiniciarPlaylist(cola,inicio);
				printf("\nPresione Enter para continuar...");
                getchar();
                limpiarPantalla();
                break;
                
        case 7:
                corre_programa=0;
                break;
        default:
                break;
        }
    }
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}


