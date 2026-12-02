
#include "alumno.h"
#include <Lista.h>
#include <stdio.h>


Alumno* crearAlumno(int matricula, char* nombre, int semestres, float promedio){
	Alumno* nuevo= (Alumno*) calloc(1, sizeof(Alumno));
	if (nuevo==NULL){
	return NULL;
	}
	nuevo->matricula= matricula;
	strcpy(nuevo->nombre,nombre);
	nuevo->semestres=semestres;
	nuevo->promedio=promedio;
	
	return nuevo;
}

void registrarAlumno(Lista *lista){
	
	int matricula;
    printf("Ingrese la matricula a registrar:\n");scanf("%d", &matricula);
	getchar();
	if (buscarDato(*lista, &matricula, compararMatricula)==1){
		printf("El alumno ya existe.\nIngrese otra nuevamente.\n");
	return;}
	
	char nombre[64];
	int semestres;
    float promedio;
	
	printf("Ingrese el nombre del alumno:\n");scanf("%[^\n]", nombre);
	printf("Ingrese los semestres cursados del alumno:\n");scanf("%d", &semestres);
	printf("Ingrese el promedio del alumno:\n");scanf("%f", &promedio);
	
	Alumno* nuevo=crearAlumno(matricula,nombre,semestres,promedio);
	printf("\nSe registro exitosamente!!\n");
    insertarOrdenado(lista, nuevo);
}
void buscarAlumno(Lista lista,void* dato,fn_comparar comparar){
	if(!lista.inicio){
		return;
	}
	Nodo * actual;
	for (actual=lista.inicio;actual;actual=actual->sig){
		if(comparar(dato,actual->dato)==0){
			imprimirAlumno(actual->dato);
			return;
		}
	}
	printf("Alumno no encontrado.\n");
}


void imprimirAlumno(void* dato){	
Alumno *alumno= (Alumno*)dato;
		printf("Matricula: %d | Nombre: %s | Promedio: %f | Semestres: %d\n",alumno->matricula,alumno->nombre,alumno->promedio,alumno->semestres);
}
int compararMatricula(void* pa, void* pb){
	Alumno *alumnoA= (Alumno*)pa;
	Alumno *alumnoB= (Alumno*)pb;
	if (alumnoA->matricula>alumnoB->matricula) return 1;
	else if (alumnoA->matricula<alumnoB->matricula) return -1;
	else return 0;
}
int compararNombre(void* pa,void* pb){
	Alumno *alumnoA= (Alumno*)pa;
	Alumno *alumnoB= (Alumno*)pb;
	return strcmp(alumnoA->nombre,alumnoB->nombre);
}

int compararPromedio(void* pa,void* pb){
	Alumno *alumnoA = (Alumno*)pa;
	Alumno *alumnoB= (Alumno*)pb;
	if (alumnoA->promedio>alumnoB->promedio) return 1;
	else if (alumnoA->promedio<alumnoB->promedio) return -1;
	else return 0;	
}

int compararSemestre(void* pa, void* pb){
	Alumno *alumnoA = (Alumno*)pa;
	Alumno *alumnoB= (Alumno*)pb;
	if (alumnoA->semestres>alumnoB->semestres) return 1;
	else if (alumnoA->semestres<alumnoB->semestres) return -1;
	else return 0;	
}


	
	