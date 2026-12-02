#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <Nodo.h>
#include <heap.h>
#include <string.h>
#include <time.h>



////////////////////////////////////////////


int main(void)
{
	Heap heap = {NULL, 0, HEAPMIN, compararArchivo};
	srand((unsigned int)time(NULL));
	int opc;
	do { 
		
		
		
		mostrarTop5(&heap);
		printf("[0] CAMBIAR PRIORIDAD\n");
        printf("[1] MOSTRAR COLA DE IMPRESION\n");
        printf("[2] AGREGAR ARCHIVO\n");
        printf("[3] PROCESAR/IMPRIMIR ARCHIVO\n");
        printf("[4] ELIMINAR ARCHIVO\n");
        printf("[5] ELIMINAR TODOS LOS ARCHIVOS\n");
        printf("[6] TERMINAR PROGRAMA\n");
        printf("Seleccione una opcion: ");
		scanf("%d", &opc);
		switch(opc){
			
			case 0:
			cambiarPrioridad(&heap);
			
			break;
			
			case 1:
			mostrarCola(&heap);
			break;
			
			case 2:
			agregarArchivo(&heap);
			break;
			
			case 3:
			procesarArchivo(&heap);
			break;
			
			case 4:
			opcionEliminar(&heap);
			break;
			
			case 5:
			if (heap.cant == 0) {
			printf("\nLa cola ya esta vacia.\n");
			} else {
			vaciarCola(&heap);
			printf("\nTodos los archivos fueron eliminados.\n");
			}
			break;
			
			case 6:
			vaciarCola(&heap);
			printf("\nSaliendo...\n");
			break;
		
			default:
            printf("\nOpcion invalida.\n");
            break;
		}
	}while(opc!=6);
	
	printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}



/////////////////////////////////////////////

