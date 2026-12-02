#include "arbol.h"
#include <math.h>

size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	size_t hd,hi;
	if(!arbol.raiz) 
		return 0;
	if(!arbol.raiz->izq && !arbol.raiz->dch)
		return 1;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}




size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			//SE RECORREN LOS HIJOS IZQUIERDOS
			// Apilar nodo padre antes del bajar
			push(&pila, actual);
			
			// Actualizar la altura máxima según la profundidad de la pila
			if (pila.cant > max_altura)
				max_altura = pila.cant;
			
			actual = actual->izq;
		}
		else
		{
			//Se consulta el padre
			Nodoa *padre = peek(pila);
			
			// Si existe hijo derecho y aún no lo hemos visitado, recorrer
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				// Remover si ya se recorrieron los hijos
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;
}


void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);			
			printf(" ");
			imprimir(padre->dato);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = padre;
		}
	}
}



void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}


void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);	
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}


void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			//preorden(arbol.raiz,imprimir);
			preordenI(arbol,imprimir);
			break;
		case ORDEN: 
			//orden(arbol.raiz,imprimir);
			ordenI(arbol,imprimir);
			break;
		case INVERSO: 
			inverso(arbol.raiz,imprimir);
			break;
		case POSTORDEN: 
			//postorden(arbol.raiz,imprimir);			
			postordenI(arbol,imprimir);
			break;
	}
}


void insertarArbolO (Arbol *arbol, void *dato){
		
	if (!arbol->raiz){
	arbol->raiz=crearNodoa(dato);	
	return;
    }
	
	Nodoa* padre;
	Nodoa* actual=arbol->raiz;
	
	while (actual!=NULL){//este while es para moverme al valor que sea menor a mi dato y acomodarlo hasta el final
		padre=actual;
		 if (arbol->comparar(dato,actual->dato) < 0){//si regresa 1 dato es mayor a actual, si regresa 0 son iguales, si regresa -1 es menor
			 actual= actual->izq;//movemos e
			}else{
				actual=actual->dch;
		 }
}
if (arbol->comparar(dato,padre->dato)<0){
	padre->izq=crearNodoa(dato);
   }else{
	padre->dch=crearNodoa(dato);
    }
	arbol->cant++;
}



void flipArbol( Arbol *arbol){
	Pila pila= inicializarPila(-1);

	if(!arbol->raiz)return;
	
	push(&pila,arbol->raiz);
    Nodoa* actual;
	
	while(!pilaVacia(pila)){
			actual=pop(&pila);
		    Nodoa* aux=actual->izq;
            actual->izq=actual->dch;
			actual->dch=aux;
            if (actual->izq!=NULL)push(&pila,actual->izq);
			if (actual->dch!=NULL)push(&pila,actual->dch);
	}
		
}

void* buscarArbol( Arbol arbol, void *dato){
	
	if (!arbol.raiz)return NULL;
	
	Pila pila=inicializarPila(-1);
	
	Nodoa* actual=arbol.raiz;
	Nodoa *ultimo_visitado = NULL;
	
	while (actual != NULL || !pilaVacia(pila)){
		
		if (actual != NULL){
	       push(&pila,actual);
		   actual=actual->izq;
		}else{
			Nodoa* padre =peek(pila);
			
			if(padre->dch != NULL && ultimo_visitado != padre->dch){
				
				actual=padre->dch;//cuando actual ya es nulo regresamos a su padre y lo movemos a la derecha
				
			}else{
				ultimo_visitado = pop(&pila);
				if(arbol.comparar(ultimo_visitado->dato,dato)==0)
				return ultimo_visitado->dato;
			}
		}
		
	}
	
      return NULL;	
}

void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}

void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
	imprimir_arbol(arbol.raiz,0,imprimir);
}

void eliminarArbol(Arbol* arbol, void* dato){//postorden 
	
	if (arbol->raiz == NULL) return;
	
	Nodoa* actual= arbol->raiz;//inicializamos el recorrido
	Nodoa* padre= NULL;//siempre estara arriba de actual
	
	while(actual !=NULL && arbol->comparar(actual->dato,dato)!=0){//entramos al while mientras el actual no sea el dato que buscamos
		padre=actual;
		
		if(arbol->comparar(dato,actual->dato)<0){//aqui vamos a decidir a donde encontrar el dato si esta a la izq o a la dch
			actual=actual->izq;//si el dato es menor nos movemos por la izq a buscarlo
		}else{
			actual=actual->dch;//caso contrario
		}
		if(actual==NULL){// se acabo el arbol no encontro al dato
		printf("No existe el dato\n");
		return;
	    }
	}
	
	//en este momento revisaremos los hijos de actual por casos el primero es que sea 1 o 0
	//en este momento actual paso la prueba de busqueda y es el dato que queremos eliminar
	
	Nodoa* aux;//guardara al unico hijo que tendra actual
	
	if (actual->izq == NULL || actual->dch == NULL){//revisamo que actual tenga un hijo o ninguno
		if (actual->izq != NULL)//pregunta si hay hijo izquierdo si no esta en el derecho
			aux=actual->izq;//aqui guarda ese nodo que queda flotando
		else
			aux=actual->dch;
	
	if (padre==NULL){//el padre esta arriba de actual si es null significa que actual nunca entro al while por ser la raiz del arbol
		arbol->raiz=aux;//como aux es el hijo que se desconecto de su padre entonces pasa a ser el padre el y reemplaza la raiz
	}else{//si no era la raiz del arbol
		if (padre->izq == actual)//aqui se decide en que parte del arbol esta ese actual si a la izq o dch del padre
			padre->izq= aux;//conectamos al hijo de actual al padre(actual ya no existe por eso pasamos esa conexion de padre al nieto)
		else
			padre->dch= aux;
	}
	free(actual);//se elimina del arbol ya no queda conectado a nada
	return;
	}
	
	//ultima caso: actual tiene dos hijos hasta ahora
	//queremos ver que hijo pasara a tomar el lugar en el que estaba actual, en este caso el hijo mayor lo tomara
	
	Nodoa* ultimo_visitado= actual->dch;//el hijo mayor por orden debe estar a la derecha 
	aux= actual;//aux sera el "padre" de ultimo visitado
	
	while ( ultimo_visitado->izq!=NULL) {//buscaremos el numero mas chico que sea mayor al actual que eliminamos para que tome su lugar
		aux = ultimo_visitado;// actualizamos al padre de actual
		ultimo_visitado = ultimo_visitado->izq; // bajamos por la izquierda
	}
	actual->dato = ultimo_visitado->dato;
	
	
	if (aux->izq == ultimo_visitado) {
		aux->izq = ultimo_visitado->dch; // Conectamos a su único posible hijo derecho
	} else {
		aux->dch = ultimo_visitado->dch; 
	}
	free(ultimo_visitado);
    }

void equilibrarArbol(Arbol* arbol){
	
	if (!arbol->raiz)
		return;
		
	// CORRECCION 1: Contamos los nodos de forma segura con tu misma lógica
	// Esto reemplaza el uso de arbol->cant que causaba el Stack Overflow
	Pila pilaAux = inicializarPila(-1);
	Nodoa *actualAux = arbol->raiz;
	int cantidadNodos = 0;

	while (actualAux != NULL || !pilaVacia(pilaAux))
	{
		if (actualAux != NULL)
		{
			push(&pilaAux, actualAux);
			actualAux = actualAux->izq;
		}
		else
		{
			Nodoa *padreAux = pop(&pilaAux);
			cantidadNodos++;
			actualAux = padreAux->dch;
		}
	}

	// Tu código original empieza aquí, usando el tamaño seguro (cantidadNodos)
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol->raiz;
	int i = 0;
	Nodoa* arreglo[cantidadNodos]; 
	
	// CORRECCION 2: Recorrido In-Orden limpio (sin ultimo_visitado que causaba el ciclo infinito)
	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);
			arreglo[i]=padre;
			i++;
			
			actual = padre->dch; 
		}
	}
	
	for (int j=0;j<i;j++){
		arreglo[j]->izq=NULL;
		arreglo[j]->dch=NULL;	
	}//desconectamos cada nodo
	
	// Toda tu lógica de 2 pilas intacta, con tus funciones y apuntadores void*
	Pila pilaInicio= inicializarPila(-1);
	Pila pilaFines= inicializarPila(-1);
    arbol->raiz=NULL;
    push(&pilaInicio,crearEntero(0));
    push(&pilaFines,crearEntero(i-1));
    
    while(!pilaVacia(pilaInicio)){
		void* inicios= pop(&pilaInicio);
		void* fines= pop(&pilaFines);
		
	    int inicio = *(int*)inicios; 
		int fin = *(int*)fines;
		
		free(inicios);
		free(fines);
		
		int mitad= (inicio + fin)/2;
		
		Nodoa* nuevoNodo= arreglo[mitad];
		
		if(arbol->raiz==NULL){
			arbol->raiz=nuevoNodo;
		}else{
			
		Nodoa* actual2=arbol->raiz;
		Nodoa* padre2=NULL;
		

		//recorrido del arbol hasta que el hijo del padre sea nulo
		while(actual2 != NULL){
				padre2=actual2;//mantenemos un paso atras
		if(arbol->comparar(nuevoNodo->dato, actual2->dato)<0){
				actual2=actual2->izq;//caminamos por la izq
		}else{
				actual2=actual2->dch;//nos movemos por la dch
			}
		}
		
		//conectamos el dato nuevo en su lugar
		if(arbol->comparar(nuevoNodo->dato, padre2->dato)<0){
			padre2->izq=nuevoNodo;
		}else{
			padre2->dch=nuevoNodo;
		}
    }
	if (inicio <= mitad - 1) {
          
            push(&pilaInicio, crearEntero(inicio));
            push(&pilaFines, crearEntero(mitad - 1));
        }
        
       
        if (mitad + 1 <= fin) {
         
            push(&pilaInicio, crearEntero(mitad + 1));
            push(&pilaFines, crearEntero(fin));
        }

	}
}
int *crearEntero(int num)
{
	int *dato = calloc(1,sizeof(int));
	*dato = num;
	return dato;
}

//Practica 6

//--------------------------------------------

int prioridad(int c)
{
	if(c=='^') return 3;
	if(c=='*'||c=='/') return 2;
	if(c=='+'||c=='-') return 1;
	return 0;
}

int validarExpresion(char *exp)
{
	Pila pila = inicializarPila(-1);//pila para los parentesis como en la practica 3
	int esperaOperando = 1;//1 = toca variable o '('   0 = toca operador o ')'
	int valida = 1;
	int i = 0;

	while(exp[i] != '\0' && valida == 1){
		char c = exp[i];
		int esLetra = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');

		if(esperaOperando == 1){
			if(esLetra)
				esperaOperando = 0;//ya llego la variable, ahora toca un operador
			else if(c == '(')
				push(&pila, crearEntero(c));
			else
				valida = 0;//llego un operador o ')' sin variable antes
		}else{
			if(prioridad(c) > 0){
				esperaOperando = 1;//el operador necesita su variable del lado derecho
			}else if(c == ')' && !pilaVacia(pila)){
				void* aux = pop(&pila);//se cierra un parentesis
				free(aux);
			}else{
				valida = 0;//dos variables juntas o ')' sin su '('
			}
		}
		i++;
	}

	if(esperaOperando == 1 || !pilaVacia(pila))//termina en operador o faltan ')'
		valida = 0;

	while(!pilaVacia(pila)){//vaciamos la pila por si sobraron '('
		void* aux = pop(&pila);
		free(aux);
	}
	return valida;
}

void crearArbolExpresion(Arbol *arbol, char *exp)
{
	Pila nodos = inicializarPila(-1);//aqui se van armando los subarboles
	Pila ops = inicializarPila(-1);//aqui esperan los operadores y los '('
	Nodoa* nuevo;
	int i = 0;

	while(exp[i] != '\0'){
		char c = exp[i];

		if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')){
			push(&nodos, crearNodoa(crearEntero(c)));//la variable es una hoja
		}else if(c == '('){
			push(&ops, crearEntero(c));
		}else if(c == ')'){
			while(*(int*)peek(ops) != '('){//se cuelga todo lo que estaba dentro del parentesis
				nuevo = crearNodoa(pop(&ops));//el operador pasa a ser nodo
				nuevo->dch = pop(&nodos);//el primero que sale es el hijo derecho
				nuevo->izq = pop(&nodos);
				push(&nodos, nuevo);
			}
			void* aux = pop(&ops);//quitamos el (
			free(aux);
		}else{
			//antes de meter el operador se cuelgan los de mayor prioridad (o igual, menos con ^)
			while(!pilaVacia(ops)){
				int tope = *(int*)peek(ops);
				if(prioridad(tope) > prioridad(c) || (prioridad(tope) == prioridad(c) && c != '^')){
					nuevo = crearNodoa(pop(&ops));
					nuevo->dch = pop(&nodos);
					nuevo->izq = pop(&nodos);
					push(&nodos, nuevo);
				}else{
					break;
				}
			}
			push(&ops, crearEntero(c));
		}
		i++;
	}

	while(!pilaVacia(ops)){//se cuelgan los operadores que sobraron
		nuevo = crearNodoa(pop(&ops));
		nuevo->dch = pop(&nodos);
		nuevo->izq = pop(&nodos);
		push(&nodos, nuevo);
	}

	arbol->raiz = pop(&nodos);//solo queda un nodo y es la raiz
}

void capturarValores(Nodoa *raiz, double *valores, int *capturada)
{
	if(!raiz)
		return;
	capturarValores(raiz->izq, valores, capturada);//in orden

	int c = *(int*)raiz->dato;
	if(prioridad(c) == 0 && capturada[c] == 0){//es variable y no se ha pedido
		printf("\n %c = ", c);
		scanf("%lf", &valores[c]);
		capturada[c] = 1;
	}

	capturarValores(raiz->dch, valores, capturada);
}

double evaluarArbol(Nodoa *raiz, double *valores)
{
	int c = *(int*)raiz->dato;
	if(prioridad(c) == 0)//es variable, se regresa su valor
		return valores[c];

	double izq = evaluarArbol(raiz->izq, valores);//POSTORDEN: izquierda, derecha y al final el operador
	double dch = evaluarArbol(raiz->dch, valores);

	if(c == '+')
		return izq + dch;
	else if(c == '-')
		return izq - dch;
	else if(c == '*')
		return izq * dch;
	else if(c == '/')
		return izq / dch;
	else
		return pow(izq, dch);
}

void liberarArbol(Nodoa *raiz)
{
	if(!raiz)
		return;
	liberarArbol(raiz->izq);//POSTORDEN: primero los hijos y al final el padre
	liberarArbol(raiz->dch);
	free(raiz->dato);
	free(raiz);
}	
	
	
	
	
	
