#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define TAM_MAX 1000000
#define ITER_MAX 1000 //cantidad ejecuciones para sacar una media

int lista_burbuja[TAM_MAX];
int lista_mejorada[TAM_MAX];
int lista_seleccion[TAM_MAX];
int lista_insercion[TAM_MAX];
int lista_mio[TAM_MAX];
int tam;
int iter;

// Prototipos
int pedir_tam();
int pedir_iteraciones();
void llenar_listas();
void mostrar_lista();
double ordenar_burbuja();
double ordenar_mejorada();
double ordenar_seleccion();
double ordenar_insercion();
double ordednar_mio();

int main() {
    srand(time(NULL));
    tam=pedir_tam();
    iter=pedir_iteraciones();
    double burbuja[iter];
    double suma_burbuja=0;
    double mejorada[iter];
    double suma_mejorada=0;
    double seleccion[iter];
    double suma_seleccion=0;
    double insercion[iter];
    double suma_insercion=0;
    double mio[iter];
    double suma_mio=0;

    printf("\n\tBubbleSort\tBSMejorado\tSelecSort\tInsertSort");
    for(int i=1;i<=iter;i++){
        llenar_listas();
        //mostrar_lista();
        burbuja[i-1]=ordenar_burbuja();
        mejorada[i-1]=ordenar_mejorada();
        seleccion[i-1]=ordenar_seleccion();
        insercion[i-1]=ordenar_insercion();
        mio[i-1]=ordenar_mio();
        //mostrar_lista();
        printf("\n%4d -\t%f\t%f\t%f\t%f",i,
        burbuja[i-1],mejorada[i-1],seleccion[i-1],insercion[i-1],mio[i-1]);
        suma_burbuja+=burbuja[i-1];
        suma_mejorada+=mejorada[i-1];
        suma_seleccion+=seleccion[i-1];
        suma_insercion+=insercion[i-1];
        suma_mio+=mio[i-1];
    }

    printf("\nmedia:\t%f\t%f\t%f\t%f",
    suma_burbuja/iter,suma_mejorada/iter,suma_seleccion/iter,suma_insercion/iter);
    return 0;
}

int pedir_tam(){
    int valor=-1;
    while(valor<1 || valor> TAM_MAX){
        printf("Dame el tamaño de la lista (max %d): ", TAM_MAX);
        scanf("%d", &valor);
        while(getchar()!='\n');
    }
    return valor;
}

int pedir_iteraciones(){
    int dato=-1;
    while(dato<1 || dato> TAM_MAX){
        printf("Dime cuántas veces lo quieres repetir (max %d): ", ITER_MAX);
        scanf("%d", &dato);
        while(getchar()!='\n');
    }
    return dato;
}

void llenar_listas() {
    for (int i = 0; i < tam; i++) {
        lista_burbuja[i] = rand() %tam + 1; // Números entre 1 y tamaño
        lista_mejorada[i]=lista_burbuja[i];
        lista_seleccion[i]=lista_burbuja[i];
        lista_insercion[i]=lista_burbuja[i];
        lista_mio[i]=lista_burbuja[i];
    }
}

void mostrar_lista() {
    //Estoy mostrando sólo la de 'insertion sort' porque ya vi las otras en los
    //ejercicios anteriores -> quiero ver que esta funciona
    //Luego comentaré la llamada porque no quiero ver los datos, sólo los tiempos
    for (int i = 0; i < tam; i++) {
        printf("%d ", lista_mio[i]);
    }
    printf("\n");
}

double ordenar_burbuja() {
    clock_t inicio,fin;
    double tiempo;
    inicio=clock();
    //Al final del bucle para i=0 habré colocado el mayor elemento en la última posición de la lista
    //Al final de i=1 habré colocado el segundo mayor en la penúltima posición... y así sigue
    for (int i = 0; i < tam - 1; i++) {
        for (int j = 0; j < tam - 1 - i; j++) {
            if (lista_burbuja[j] > lista_burbuja[j + 1]) {
                // Intercambiar los elementos
                int temporal = lista_burbuja[j];
                lista_burbuja[j] = lista_burbuja[j + 1];
                lista_burbuja[j + 1] = temporal;
            }
        }
    }
    fin=clock();
    tiempo=(double)(fin-inicio)/CLOCKS_PER_SEC;
    return tiempo;
}

double ordenar_mejorada() {
    clock_t inicio,fin;
    double tiempo;
    inicio=clock();
    for (int i = 0; i < tam - 1; i++) {
        bool cambios=false;
        for (int j = 0; j < tam - 1 - i; j++) {
            if (lista_mejorada[j] > lista_mejorada[j + 1]) {
                int temporal = lista_mejorada[j];
                lista_mejorada[j] = lista_mejorada[j + 1];
                lista_mejorada[j + 1] = temporal;
                cambios=true;
            }
        }
        if (!cambios) break;// <<<<<<<<<---------- esta es la mejora
    }
    fin=clock();
    tiempo=(double)(fin-inicio)/CLOCKS_PER_SEC;
    return tiempo;
}

double ordenar_seleccion() {
    clock_t inicio,fin;
    double tiempo;
    int minimo;
    inicio=clock();
    //En cada pasada de este bucle quedará correctamente colocado el de la posición i
    for (int i = 0; i < tam - 1; i++) {
        minimo=i;
        //Miro todos los que están a la derecha de i, a ver si alguno es menor
        for (int j = i+1; j < tam; j++) {
            if (lista_seleccion[j]<lista_seleccion[minimo]) {
                minimo=j;
            }
        }
        //El menor de todos lo pongo en la posición i
        int auxiliar = lista_seleccion[i];
        lista_seleccion[i] = lista_seleccion[minimo];
        lista_seleccion[minimo] = auxiliar;
    }
    fin=clock();
    tiempo=(double)(fin-inicio)/CLOCKS_PER_SEC;
    return tiempo;
}

double ordenar_insercion() {
    clock_t inicio,fin;
    double tiempo;
    int copia;
    inicio=clock();

    //En cada pasada de este bucle quedarán correctamente colocados hasta la posición i
    for (int i = 1; i < tam; i++) {
        copia=lista_insercion[i];
        //Miro todos los que están antes de i, y los que sean mayores que él se
        //desplazan a la derecha para dejarle hueco
        int j;

        for (j = i-1; j>=0 && lista_insercion[j]>copia; j--) {
            lista_insercion[j+1]=lista_insercion[j];
        }
        lista_insercion[j+1]=copia;//j+1 porque lo último que hace el bucle es j--
    }
    fin=clock();
    tiempo=(double)(fin-inicio)/CLOCKS_PER_SEC;
    return tiempo;
}

double ordenar_mio() {
    clock_t inicio,fin;
    double tiempo;
    inicio=clock();

    for (int contador=0; contador < tam -1; contador++) {
        int array_&contador=lista_mio[contador];
    }
    fin=clock();
    tiempo=(double)(fin-inicio)/CLOCKS_PER_SEC;
    return tiempo;
}