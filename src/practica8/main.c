
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

#define ISBN 0
#define TITULO 1
#define AUTOR 2
#define FECHA 3
#define INICIALTITULO 4
#define INICIALAUTOR 5
#define NUMTABLAS 6


int folding(void *);
int foldingISBN(void *);
int foldingAutor(void *);
int foldingFecha(void *);
int foldingInicialTitulo(void *);
int foldingInicialAutor(void *);

int compararISBN(void *,void *);
int compararTituloIC(void *,void *);
int compararAutor(void *,void *);
int compararFecha(void *,void *);
int compararInicialTitulo(void *,void *);
int compararInicialAutor(void *,void *);
int compararFechaTitulo(void *,void *);
int compararAutorFecha(void *,void *);

void crearTabla(HashQTable *tabla,fn_folding folding);
int esPrimo(int num);
void remapear(HashQTable *tabla,int forzar);
int hayLugar(HashQTable *tabla,void *dato);
void agregarLibro(HashQTable *tablas,Libro *libro);
int eliminarLibro(HashQTable *tablas,char *isbn);
void buscarLibros(HashQTable *tabla,void *dato,fn_comparar comparar,Arbol *arbol);
void imprimirFila(void *dato);
void mostrarResultados(Arbol arbol);
void liberarNodos(Nodoa *raiz);

void menuISBN(HashQTable *tablas);
void menuTitulo(HashQTable *tablas);
void menuAutor(HashQTable *tablas);
void menuFecha(HashQTable *tablas);
void menuEliminar(HashQTable *tablas);


int main(void)
{
	HashQTable tablas[NUMTABLAS];
	int opcion;
	SetConsoleOutputCP(CP_UTF8);//para que se vean las ñ en la consola

	crearTabla(&tablas[ISBN],foldingISBN);
	crearTabla(&tablas[TITULO],folding);
	crearTabla(&tablas[AUTOR],foldingAutor);
	crearTabla(&tablas[FECHA],foldingFecha);
	crearTabla(&tablas[INICIALTITULO],foldingInicialTitulo);
	crearTabla(&tablas[INICIALAUTOR],foldingInicialAutor);

	Acervo acervo = obtener_libros();
	for(int i = 0; i < acervo.cantidad ; i++)
		agregarLibro(tablas,acervo.libros+i);

	do{
		printf("\n\n BUSCADOR DE LIBROS");
		printf("\n [1] BUSCAR POR ISBN");
		printf("\n [2] BUSCAR POR TITULO");
		printf("\n [3] BUSCAR POR AUTOR");
		printf("\n [4] BUSCAR POR FECHA");
		printf("\n [5] ELIMINAR LIBRO");
		printf("\n [6] TERMINAR PROGRAMA");
		if(!inputEntero("\n Opcion: ",&opcion))
			opcion = -1;

		switch(opcion){
			case 1:
				menuISBN(tablas);
				break;
			case 2:
				menuTitulo(tablas);
				break;
			case 3:
				menuAutor(tablas);
				break;
			case 4:
				menuFecha(tablas);
				break;
			case 5:
				menuEliminar(tablas);
				break;
			case 6:
				break;
			default:
				printf("\n Opcion invalida.");
				break;
		}
	}while(opcion != 6);

	for(int i = 0; i < NUMTABLAS; i++)
		free(tablas[i].table);//los libros no se liberan porque son del acervo

	printf("\n\n FIN DE PROGRAMA\n\n");
	return 0;
}


int folding(void *dato)
{
	char *cadena = ((Libro*)dato)->titulo;
	int key = 0,sector = 1,sumatoria=0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		//abc de
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key+= sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}
	key+= sector*sumatoria;
	return key;
}


///////////////////////////////////////////////
//FOLDING

//978-3-16-148410-0 -> 978 + 316 + 148 + 410 + 0
int foldingISBN(void *dato)
{
	char *cadena = ((Libro*)dato)->isbn;
	int clave = 0,grupo = 0,digitos = 0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		if(cadena[i] == '-')//los guiones no cuentan
			continue;
		grupo = grupo*10 + (cadena[i]-'0');
		digitos++;
		if(digitos == 3)
		{
			clave += grupo;
			grupo = 0;
			digitos = 0;
		}
	}
	clave += grupo;
	return clave;
}

//grupos de 4 letras, los grupos pares van con pesos 1 2 3 4 y los impares al reves 4 3 2 1
int foldingAutor(void *dato)
{
	char *cadena = ((Libro*)dato)->autor;
	int clave = 0,peso;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		if( (i/4)%2 == 0 )
			peso = i%4 + 1;
		else
			peso = 4 - i%4;
		clave += peso*toupper(cadena[i]);//en mayuscula para que no importe como lo escriban
	}
	return clave;
}

int foldingFecha(void *dato)
{
	return ((Libro*)dato)->fecha;
}

int foldingInicialTitulo(void *dato)
{
	return toupper( ((Libro*)dato)->titulo[0] );
}

int foldingInicialAutor(void *dato)
{
	return toupper( ((Libro*)dato)->autor[0] );
}


///////////////////////////////////////////////
//COMPARAR

int compararISBN(void *a,void *b)
{
	return strcmp( ((Libro*)a)->isbn , ((Libro*)b)->isbn );
}

//para ordenar los titulos sin que importen las mayusculas
int compararTituloIC(void *a,void *b)
{
	return strcmpIC( ((Libro*)a)->titulo , ((Libro*)b)->titulo );
}

int compararAutor(void *a,void *b)
{
	return strcmpIC( ((Libro*)a)->autor , ((Libro*)b)->autor );
}

int compararFecha(void *a,void *b)
{
	return ((Libro*)a)->fecha - ((Libro*)b)->fecha;
}

int compararInicialTitulo(void *a,void *b)
{
	return toupper( ((Libro*)a)->titulo[0] ) - toupper( ((Libro*)b)->titulo[0] );
}

int compararInicialAutor(void *a,void *b)
{
	return toupper( ((Libro*)a)->autor[0] ) - toupper( ((Libro*)b)->autor[0] );
}

//por fecha y si es el mismo año por titulo
int compararFechaTitulo(void *a,void *b)
{
	int resultado = compararFecha(a,b);
	if(resultado != 0)
		return resultado;
	return compararTituloIC(a,b);
}

//por autor y si es el mismo autor por fecha
int compararAutorFecha(void *a,void *b)
{
	int resultado = compararAutor(a,b);
	if(resultado != 0)
		return resultado;
	return compararFechaTitulo(a,b);
}


///////////////////////////////////////////////
//TABLAS HASH

void crearTabla(HashQTable *tabla,fn_folding folding)
{
	tabla->table = calloc(11,sizeof(void*));
	tabla->len = 11;
	tabla->cant = 0;
	tabla->min = 30;
	tabla->max = 60;
	tabla->fixed = 60;//la practica pide que despues del remapeo las claves representen un 60%
	tabla->folding = folding;
	tabla->imprimir = imprimirLibro;
	tabla->comparar = compararISBN;//todas comparan por ISBN para que al eliminar se borre ese libro y no otro
	tabla->verbose = 0;
}

int esPrimo(int num)
{
	if(num < 2)
		return 0;
	for(int i = 2; i*i <= num; i++)
	{
		if(num%i == 0)
			return 0;
	}
	return 1;
}

//igual que remap pero el nuevo tamaño siempre es primo, si no el sondeo cuadratico se puede ciclar
//forzar = 1 hace la tabla mas grande aunque el factor de carga este bien
void remapear(HashQTable *tabla,int forzar)
{
	float factor = (float)tabla->cant*100 / tabla->len;
	if( !forzar && factor <= tabla->max && factor >= tabla->min)
		return;

	int tamViejo = tabla->len;
	int tam = (tabla->cant * 100 + tabla->fixed - 1) / tabla->fixed;//redondeado hacia arriba para no pasar del 60%
	if(forzar)
		tam = tamViejo+1;
	if(tam < 7)
		tam = 7;
	while(!esPrimo(tam))
		tam++;
	if(tam == tamViejo)
		return;

	void *actual;
	void **tablaVieja = tabla->table;
	int completo = 0;
	tabla->table = NULL;
	while(!completo)
	{
		free(tabla->table);
		tabla->len = tam;
		tabla->cant = 0;
		tabla->table = calloc( tabla->len ,sizeof(void*));
		completo = 1;
		for(int i = 0; i < tamViejo ; i++)
		{
			actual = tablaVieja[i];
			if( actual==tabla || actual==NULL)
				continue;
			if(!hayLugar(tabla,actual))//si el sondeo no encuentra lugar se intenta con el siguiente primo
			{
				completo = 0;
				tam++;
				while(!esPrimo(tam))
					tam++;
				break;
			}
			fn_insertKey(tabla,actual);
		}
	}
	free(tablaVieja);
}

//revisa que el sondeo si llegue a una casilla libre antes de usar fn_insertKey
int hayLugar(HashQTable *tabla,void *dato)
{
	int indice,nuevoIndice;
	indice = fn_hashQ(*tabla,tabla->folding(dato));
	for(int k = 0; k < tabla->len; k++)
	{
		nuevoIndice = fn_rehashQ(*tabla,indice,k);
		if(tabla->table[nuevoIndice] == NULL || tabla->table[nuevoIndice] == tabla)
			return 1;
	}
	return 0;
}

void agregarLibro(HashQTable *tablas,Libro *libro)
{
	for(int i = 0; i < NUMTABLAS; i++)
	{
		while(!hayLugar(&tablas[i],libro))
			remapear(&tablas[i],1);
		fn_insertKey(&tablas[i],libro);
		remapear(&tablas[i],0);
	}
}

int eliminarLibro(HashQTable *tablas,char *isbn)
{
	Libro libro = {"","","",0,0};
	isbn[MAX_ISBN-1] = '\0';//se corta si es mas largo que el campo del libro
	strcpy(libro.isbn,isbn);
	Libro *encontrado = fn_searchKey(&tablas[ISBN],&libro);
	if(!encontrado)
		return 0;

	for(int i = 0; i < NUMTABLAS; i++)
	{
		fn_deleteKey(&tablas[i],encontrado);
		remapear(&tablas[i],0);
	}
	return 1;
}

//recorre todo el sondeo porque puede haber varios libros con la misma clave (mismo autor, mismo año...)
void buscarLibros(HashQTable *tabla,void *dato,fn_comparar comparar,Arbol *arbol)
{
	int indice,nuevoIndice,k=0;
	indice = fn_hashQ(*tabla,tabla->folding(dato));
	nuevoIndice = indice;
	void *actual = tabla->table[nuevoIndice];

	while(actual != NULL && k < tabla->len)
	{
		if( actual!=tabla && comparar(actual,dato) == 0 )
			insertarArbolO(arbol,actual);
		k += 1;
		nuevoIndice = fn_rehashQ(*tabla,indice,k);
		actual = tabla->table[nuevoIndice];
	}
}


///////////////////////////////////////////////
//RESULTADOS

void imprimirFila(void *dato)
{
	imprimirLibro(dato);
	printf("\n");
}

void mostrarResultados(Arbol arbol)
{
	if(!arbol.raiz)
	{
		printf("\n No se encontraron libros.");
		return;
	}
	printf("\n %-18s | %-41s | %-25s | AÑO  | ESTADO\n","ISBN","TITULO","AUTOR");
	imprimirOrden(arbol,imprimirFila,ORDEN);
	liberarNodos(arbol.raiz);
}

//como liberarArbol pero sin free al dato, los libros no se pueden liberar
void liberarNodos(Nodoa *raiz)
{
	if(!raiz)
		return;
	liberarNodos(raiz->izq);
	liberarNodos(raiz->dch);
	free(raiz);
}


///////////////////////////////////////////////
//MENUS

void menuISBN(HashQTable *tablas)
{
	char isbn[100];
	Libro libro = {"","","",0,0};
	Arbol arbol = {NULL,0,compararISBN};
	inputCadena("\n ISBN: ",isbn,100);
	isbn[MAX_ISBN-1] = '\0';//se corta si es mas largo que el campo del libro
	strcpy(libro.isbn,isbn);

	Libro *encontrado = fn_searchKey(&tablas[ISBN],&libro);
	if(encontrado)
		insertarArbolO(&arbol,encontrado);
	mostrarResultados(arbol);
}

void menuTitulo(HashQTable *tablas)
{
	int opcion;
	char titulo[100];
	char inf,sup,aux;
	Libro libro = {"","","",0,0};
	Arbol arbol = {NULL,0,compararTituloIC};

	printf("\n\n BUSCAR POR TITULO");
	printf("\n [1] TITULO");
	printf("\n [2] RANGO DE INICIALES");
	printf("\n [0] REGRESAR");
	if(!inputEntero("\n Opcion: ",&opcion))
		opcion = -1;

	switch(opcion){
		case 1:
			inputCadena("\n Titulo: ",titulo,100);
			titulo[MAX_TITULO-1] = '\0';
			strcpy(libro.titulo,titulo);
			buscarLibros(&tablas[TITULO],&libro,compararTitulo,&arbol);
			mostrarResultados(arbol);
			break;
		case 2:
			inputChar("\n Inicial inferior: ",&inf);
			inputChar(" Inicial superior: ",&sup);
			inf = toupper(inf);
			sup = toupper(sup);
			if(inf > sup)
			{
				aux = inf;
				inf = sup;
				sup = aux;
			}
			for(int letra = inf; letra <= sup; letra++)
			{
				libro.titulo[0] = letra;
				buscarLibros(&tablas[INICIALTITULO],&libro,compararInicialTitulo,&arbol);
			}
			mostrarResultados(arbol);
			break;
		case 0:
			break;
		default:
			printf("\n Opcion invalida.");
			break;
	}
}

void menuAutor(HashQTable *tablas)
{
	int opcion;
	char autor[100];
	char inf,sup,aux;
	Libro libro = {"","","",0,0};
	Arbol arbol = {NULL,0,compararFechaTitulo};

	printf("\n\n BUSCAR POR AUTOR");
	printf("\n [1] AUTOR");
	printf("\n [2] RANGO DE INICIALES");
	printf("\n [0] REGRESAR");
	if(!inputEntero("\n Opcion: ",&opcion))
		opcion = -1;

	switch(opcion){
		case 1:
			inputCadena("\n Autor: ",autor,100);
			autor[MAX_AUTOR-1] = '\0';
			strcpy(libro.autor,autor);
			buscarLibros(&tablas[AUTOR],&libro,compararAutor,&arbol);
			mostrarResultados(arbol);
			break;
		case 2:
			inputChar("\n Inicial inferior: ",&inf);
			inputChar(" Inicial superior: ",&sup);
			inf = toupper(inf);
			sup = toupper(sup);
			if(inf > sup)
			{
				aux = inf;
				inf = sup;
				sup = aux;
			}
			arbol.comparar = compararAutorFecha;
			for(int letra = inf; letra <= sup; letra++)
			{
				libro.autor[0] = letra;
				buscarLibros(&tablas[INICIALAUTOR],&libro,compararInicialAutor,&arbol);
			}
			mostrarResultados(arbol);
			break;
		case 0:
			break;
		default:
			printf("\n Opcion invalida.");
			break;
	}
}

void menuFecha(HashQTable *tablas)
{
	int opcion;
	int inf,sup,aux;
	Libro libro = {"","","",0,0};
	Arbol arbol = {NULL,0,compararFechaTitulo};

	printf("\n\n BUSCAR POR FECHA");
	printf("\n [1] AÑO");
	printf("\n [2] RANGO DE AÑOS");
	printf("\n [0] REGRESAR");
	if(!inputEntero("\n Opcion: ",&opcion))
		opcion = -1;

	switch(opcion){
		case 1:
			if(!inputEntero("\n Año: ",&libro.fecha))
			{
				printf("\n Año invalido.");
				break;
			}
			buscarLibros(&tablas[FECHA],&libro,compararFecha,&arbol);
			mostrarResultados(arbol);
			break;
		case 2:
			if(!inputEntero("\n Año inferior: ",&inf) || !inputEntero(" Año superior: ",&sup))
			{
				printf("\n Año invalido.");
				break;
			}
			if(inf > sup)
			{
				aux = inf;
				inf = sup;
				sup = aux;
			}
			if(inf < 0)
				inf = 0;
			if(sup > 9999)//para que no se quede buscando años que no existen
				sup = 9999;
			for(int anio = inf; anio <= sup; anio++)
			{
				libro.fecha = anio;
				buscarLibros(&tablas[FECHA],&libro,compararFecha,&arbol);
			}
			mostrarResultados(arbol);
			break;
		case 0:
			break;
		default:
			printf("\n Opcion invalida.");
			break;
	}
}

void menuEliminar(HashQTable *tablas)
{
	int opcion;
	char isbn[100];

	printf("\n\n ELIMINAR LIBRO");
	printf("\n [1] ELIMINAR POR ISBN");
	printf("\n [0] REGRESAR");
	if(!inputEntero("\n Opcion: ",&opcion))
		opcion = -1;

	switch(opcion){
		case 1:
			inputCadena("\n ISBN: ",isbn,100);
			if(eliminarLibro(tablas,isbn))
				printf("\n Libro eliminado de todas las tablas.");
			else
				printf("\n No existe un libro con ese ISBN.");
			break;
		case 0:
			break;
		default:
			printf("\n Opcion invalida.");
			break;
	}
}
