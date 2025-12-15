#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo {
    char genero[20];
    char apellido[50];
    struct nodo *sig;
} nodo;

nodo *primero = NULL;
nodo *primerAbordado = NULL;
nodo *primerNoAbordado = NULL;
int capacidad = 0;
int vendidos = 0;
int yaEmpezoAbordaje = 0;

void ponerCapacidad();
void vender();
void empezarAbordaje();
void verAbordados();
void verNoAbordados();
void liberarMemoria();

int main() {
    int opc;
    
    do {
        printf("\n--- MENU ---\n");
        printf("1. Poner capacidad del avion\n");
        printf("2. Vender tiquete\n");
        printf("3. Empezar abordaje\n");
        printf("4. Ver quienes abordaron\n");
        printf("5. Ver quienes no abordaron\n");
        printf("6. Salir\n");
        
        
        printf("\n Escoge una opcion: ");
        scanf("%d", &opc);
        
        switch (opc) {
            case 1:
                ponerCapacidad();
                break;
            case 2:
                vender();
                break;
            case 3:
                empezarAbordaje();
                break;
            case 4:
                verAbordados();
                break;
            case 5:
                verNoAbordados();
                break;
        }
    } while(opc != 6);
    
    liberarMemoria();
    return 0;
}

void ponerCapacidad() {
    if (capacidad != 0) {
        printf("\n--- PONER CAPACIDAD DEL AVION ---\n");
        printf("\n Ya pusiste la capacidad antes!\n");
        printf("Capacidad actual: %d\n", capacidad);
        return;
    }
    

    printf("Cuantos pasajeros caben en el avion? ");
    scanf("%d", &capacidad);
    
    if (capacidad <= 0) {
        printf("Tienes que poner un numero mayor que 0 \n");
        capacidad = 0;
        return;
    }
    
    int maximo = capacidad + (capacidad / 10);
    printf("OK! Capacidad: %d pasajeros\n", capacidad);
    printf("Puedo vender hasta %d tiquetes (con el 10%% extra)\n", maximo);
}

void vender() {
    if (capacidad == 0) {
        printf("\n Error! Primero pon la capacidad del avion \n");
        return;
    }
    
    if (yaEmpezoAbordaje == 1) {
        printf("\n Error! Ya empezo el abordaje, no puedo vender mas \n");
        return;
    }
    
    int maximo = capacidad + (capacidad / 10);
    
    if (vendidos >= maximo) {
        printf("\n No puedo vender mas! Ya llegue al limite  \n");
        return;
    }
    
    printf("\n--- VENDER TIQUETE ---\n");

    int opcion;
    char gen[10];
    printf("Genero del pasajero:\n");
    printf("1. Femenino\n");
    printf("2. Masculino\n");
    printf("3. No Binario\n");
    printf("\n Escoge una opcion: ");
    scanf("%d", &opcion);
    
    switch(opcion) {
        case 1:
            strcpy(gen, "Femenino");
            break;
        case 2:
            strcpy(gen, "Masculino");
            break;
        case 3:
            strcpy(gen, "No Binario");
            break;
        default:
            printf("Opcion incorrecta\n");
            return;
    }
    
    char ape[20];
    printf("Primer apellido: ");
    scanf("%s", ape);
    
    if (primero == NULL) {
        primero = (nodo *) malloc(sizeof(nodo));
        if (primero == NULL) {
            printf("Error en la asignacion de memoria\n");
            return;
        }
        strcpy(primero->genero, gen);
        strcpy(primero->apellido, ape);
        primero->sig = NULL;
    } else {
        nodo *nuevo = (nodo *) malloc(sizeof(nodo));
        if (nuevo == NULL) {
            printf("Error en la asignacion de memoria\n");
            return;
        }
        strcpy(nuevo->genero, gen);
        strcpy(nuevo->apellido, ape);
        nuevo->sig = primero;
        primero = nuevo;
    }
    
    vendidos++;
    printf("\nTiquete vendido!\n");
    printf("Total vendidos: %d de %d\n", vendidos, maximo);
}

void empezarAbordaje() {
    if (capacidad == 0) {
        printf("\nError! Primero pon la capacidad\n");
        return;
    }
    
    if (yaEmpezoAbordaje == 1) {
        printf("\n Ya empece el abordaje antes!\n");
        return;
    }
    
    if (vendidos == 0) {
        printf("\n No hay tiquetes vendidos!\n");
        return;
    }
    
    printf("\n--- EMPEZANDO ABORDAJE ---\n");
    yaEmpezoAbordaje = 1;
    
    nodo *actual = primero;
    int posicion = 0;
    
    while (actual != NULL) {
        if (posicion < capacidad) {
            if (primerAbordado == NULL) {
                primerAbordado = (nodo *) malloc(sizeof(nodo));
                if (primerAbordado == NULL) {
                    printf("Error en la asignacion de memoria\n");
                    return;
                }
                strcpy(primerAbordado->genero, actual->genero);
                strcpy(primerAbordado->apellido, actual->apellido);
                primerAbordado->sig = NULL;
            } else {
                nodo *nuevo = (nodo *) malloc(sizeof(nodo));
                if (nuevo == NULL) {
                    printf("Error en la asignacion de memoria\n");
                    return;
                }
                strcpy(nuevo->genero, actual->genero);
                strcpy(nuevo->apellido, actual->apellido);
                nuevo->sig = primerAbordado;
                primerAbordado = nuevo;
            }
        } else {
            if (primerNoAbordado == NULL) {
                primerNoAbordado = (nodo *) malloc(sizeof(nodo));
                if (primerNoAbordado == NULL) {
                    printf("Error en la asignacion de memoria\n");
                    return;
                }
                strcpy(primerNoAbordado->genero, actual->genero);
                strcpy(primerNoAbordado->apellido, actual->apellido);
                primerNoAbordado->sig = NULL;
            } else {
                nodo *nuevo = (nodo *) malloc(sizeof(nodo));
                if (nuevo == NULL) {
                    printf("Error en la asignacion de memoria\n");
                    return;
                }
                strcpy(nuevo->genero, actual->genero);
                strcpy(nuevo->apellido, actual->apellido);
                nuevo->sig = primerNoAbordado;
                primerNoAbordado = nuevo;
            }
        }
        
        actual = actual->sig;
        posicion++;
    }
    
    printf("Abordaje terminado!\n");
    
    nodo *temp = primerAbordado;
    int totalAbordados = 0;
    while (temp != NULL) {
        totalAbordados++;
        temp = temp->sig;
    }
    
    temp = primerNoAbordado;
    int totalNoAbordados = 0;
    while (temp != NULL) {
        totalNoAbordados++;
        temp = temp->sig;
    }
    
    printf("- Abordaron: %d\n", totalAbordados);
    printf("- No abordaron: %d\n", totalNoAbordados);
}

void verAbordados() {
    printf("\n--- PASAJEROS QUE ABORDARON ---\n");
    
    if (yaEmpezoAbordaje == 0) {
        printf("Todavia no ha empezado el abordaje\n");
        return;
    }
    
    if (primerAbordado == NULL) {
        printf("  (No hay nadie)\n");
        return;
    }
    
    nodo *actual = primerAbordado;
    int num = 1;
    
    while (actual != NULL) {
        printf("  %d. %s (%s)\n", num, actual->apellido, actual->genero);
        actual = actual->sig;
        num++;
    }
    
    printf("Total: %d\n", num - 1);
}

void verNoAbordados() {
    printf("\n--- PASAJEROS QUE NO ABORDARON ---\n");
    
    if (yaEmpezoAbordaje == 0) {
        printf("Todavia no ha empezado el abordaje\n");
        return;
    }
    
    if (primerNoAbordado == NULL) {
        printf("  (No hay nadie)\n");
        return;
    }
    
    nodo *actual = primerNoAbordado;
    int num = 1;
    
    while (actual != NULL) {
        printf("  %d. %s (%s)\n", num, actual->apellido, actual->genero);
        actual = actual->sig;
        num++;
    }
    
    printf("Total: %d\n", num - 1);
}

void liberarMemoria() {
    nodo *actual;
    nodo *siguiente;
    
    
    actual = primero;
    while (actual != NULL) {
        siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
    
   
    actual = primerAbordado;
    while (actual != NULL) {
        siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
    
    
    actual = primerNoAbordado;
    while (actual != NULL) {
        siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
}
