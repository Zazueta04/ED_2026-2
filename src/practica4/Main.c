#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"
#include <windows.h>


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino);

int main(void)
{
    Laberinto lab = crear_laberinto();
	Coordenada origen = {1,1}; 
	Coordenada destino = {25,24};
	unsigned int nuevasCoor = 0;	
	inputEnteroSinSigno("\n Nuevas coordenadas? (1:SI 0:NO) : ",&nuevasCoor);
	if(nuevasCoor)
	{
		inputEntero("\n Captura Origen X: ",&origen.x);
		inputEntero(" Captura Origen Y: ",&origen.y);
		inputEntero("\n Captura Destino X: ",&destino.x);
		inputEntero(" Captura Destino Y: ",&destino.y);
	}
	setOrigen(lab,origen);
	setDestino(lab,destino);	
	imprimirLab(lab);
	Pila *pila = resolverLab(lab,origen,destino);

	
	liberarLaberinto(lab);
	eliminarPila(pila,free);
	free(pila);
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino)
{
		
	Pila *pila = crearPila();
	*pila = inicializarPila(-1);//-1 para no limitar la pila
	Coordenada *punto;
	//PUSH INICIAL DEL ORIGEN
	punto = crearCoordenada(origen.x,origen.y);
	push(pila,punto);//guardamos la ultima coordenada ingresada	

	//CICLO
	
	while( !pilaVacia(*pila))
	{ 
		punto = (Coordenada*)peek(*pila);//revisamos que hay en la cima
		Movimientos movimientos= movimientosPosibles(lab, *punto);//revisamos donde estamos y que movimientos hay disponibles
		if (punto->x == destino.x && punto->y == destino.y){	
		    printf("\nLlegaste al final con exito...\n");
			break;
		}
		
		if(movimientos.down==1){
			lab[punto->x+1][punto->y] = '.';
			push(pila,crearCoordenada(punto->x+1, punto->y));
		}else if(movimientos.up==1){
			lab[punto->x-1][punto->y] = '.';
			push(pila,crearCoordenada(punto->x-1, punto->y));
		}else if(movimientos.right==1){
			lab[punto->x][punto->y+1] = '.';
			push(pila,crearCoordenada(punto->x, punto->y+1));
		}else if(movimientos.left==1){
			lab[punto->x][punto->y-1] = '.';
			push(pila,crearCoordenada(punto->x, punto->y-1));
		}else{
			lab[punto->x][punto->y] = '-';
			Coordenada *retroceder=(Coordenada*)pop(pila);
			free(retroceder);
		}			
	
		printf("\n Presione enter para continuar....");
		clear_buffer();
		imprimirLab(lab);		
	}
	return pila;
}
