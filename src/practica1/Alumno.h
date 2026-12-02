#ifndef ALUMNO_H
#define ALUMNO_H
#include <stdio.h> 
#include <stdlib.h> 
#include <string.h>
#include <iostring.h>
#include <Lista.h>

typedef struct {
int matricula;
char nombre[64];
int semestres;
float promedio;
}Alumno;

Alumno* crearAlumno(int matricula, char* nombre, int semestres, float promedio);
void registrarAlumno(Lista* lista);
void imprimirAlumno(void*);
int compararMatricula(void* , void*);
int compararNombre(void* ,void*);
int compararPromedio(void* ,void*);
int compararSemestre(void* , void*);
void buscarAlumno (Lista lista,void* dato,fn_comparar comparar);
#endif