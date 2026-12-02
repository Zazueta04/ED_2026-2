#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Pila.h"
#include <iostring.h>



void ordenarPila(Pila *original){
Nodo *actual; 
Pila *temp=crearPila(); 
*temp=inicializarPila(-1);
if(pilaVacia(*original)){
printf("La pila esta vacia\n");
return;
}

while(original->cima!=NULL){
  actual=pop(original);//agarramos el valor de hasta arriba para comparar con el de la otra pila temp

     while(temp->cima!=NULL && *(int*)(temp->cima->dato) > *(int*)actual){//si cima temp es mayor al actual
        push(original,pop(temp));//metemos en la original 
        }
   push(temp, actual);//si no es mayor guardamos en temp, tambien sirve para inicializar la pila y que no este en null
}//temp guardara los menores de cabeza poniendolos hasta abajo

while(temp->cima != NULL){//pasamos cada valor ya ordenado a la pila original
push(original, pop(temp));
}


}