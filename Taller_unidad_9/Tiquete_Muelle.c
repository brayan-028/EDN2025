#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct Pasajero {
    int documento;
    char destino[30];
    int tipo_pasaje;  // 0: Ida, 1: Ida y Regreso
    struct Pasajero *izq;
    struct Pasajero *der;
} Pasajero;


Pasajero* crearNodo(int doc, char* dest, int tipo);
Pasajero* insertar(Pasajero* raiz, int doc, char* dest, int tipo);
void inorden(Pasajero* raiz);
void preorden(Pasajero* raiz);
void postorden(Pasajero* raiz);
int contarPasajeros(Pasajero* raiz);
Pasajero* buscar(Pasajero* raiz, int doc);
Pasajero* minimo(Pasajero* nodo);
Pasajero* eliminar(Pasajero* raiz, int doc);
void liberarArbol(Pasajero* raiz);


int main() {
    Pasajero* raiz = NULL;
    int doc, tipo;
    char destino[30];
    int opcion;

    do {
        printf("\n=== SISTEMA GESTION TIQUETES MUELLE TURISTICO ===\n");
        printf("1. Registrar pasajero\n");
        printf("2. Mostrar Inorden\n");
        printf("3. Mostrar Preorden\n");
        printf("4. Mostrar Postorden\n");
        printf("5. Contar pasajeros\n");
        printf("6. Eliminar pasajero\n");
        printf("7. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                printf("Documento: ");
                scanf("%d", &doc);
                printf("Destino (Timbiqui/Juanchaco/Tumaco/Guapi): ");
                scanf("%s", destino);
                printf("Tipo (0=Ida, 1=Ida y Regreso): ");
                scanf("%d", &tipo);
                raiz = insertar(raiz, doc, destino, tipo);
                break;

            case 2:
                printf("\nLISTADO INORDEN:\n");
                if (raiz == NULL) printf("Arbol vacio\n");
                else inorden(raiz);
                break;

            case 3:
                printf("\nLISTADO PREORDEN:\n");
                if (raiz == NULL) printf("Arbol vacio\n");
                else preorden(raiz);
                break;

            case 4:
                printf("\nLISTADO POSTORDEN:\n");
                if (raiz == NULL) printf("Arbol vacio\n");
                else postorden(raiz);
                break;

            case 5:
                printf("Total pasajeros: %d\n", contarPasajeros(raiz));
                break;

            case 6:
                printf("Documento a eliminar: ");
                scanf("%d", &doc);
                if (buscar(raiz, doc)) {
                    raiz = eliminar(raiz, doc);
                    printf("Pasajero eliminado.\n");
                } else {
                    printf("Documento no encontrado.\n");
                }
                break;
        }
    } while (opcion != 7);

    liberarArbol(raiz);
    return 0;
}




Pasajero* crearNodo(int doc, char* dest, int tipo) {
    Pasajero* nuevo = (Pasajero*)malloc(sizeof(Pasajero));
    if (!nuevo) {
        printf("Error de memoria\n");
        exit(1);
    }
    nuevo->documento = doc;
    strcpy(nuevo->destino, dest);
    nuevo->tipo_pasaje = tipo;
    nuevo->izq = nuevo->der = NULL;
    return nuevo;
}


Pasajero* insertar(Pasajero* raiz, int doc, char* dest, int tipo) {
    if (raiz == NULL) {
        return crearNodo(doc, dest, tipo);
    }

    if (doc == raiz->documento) {
        printf("Documento %d ya existe. Nodo ignorado.\n", doc);
        return raiz;
    }

    if (doc < raiz->documento) {
        raiz->izq = insertar(raiz->izq, doc, dest, tipo);
    } else {
        raiz->der = insertar(raiz->der, doc, dest, tipo);
    }
    return raiz;
}


void inorden(Pasajero* raiz) {
    if (raiz != NULL) {
        inorden(raiz->izq);
        printf("Doc: %d | Destino: %s | Tipo: %s\n",
               raiz->documento, raiz->destino,
               raiz->tipo_pasaje ? "Ida y Regreso" : "Ida");
        inorden(raiz->der);
    }
}


void preorden(Pasajero* raiz) {
    if (raiz != NULL) {
        printf("Doc: %d | Destino: %s | Tipo: %s\n",
               raiz->documento, raiz->destino,
               raiz->tipo_pasaje ? "Ida y Regreso" : "Ida");
        preorden(raiz->izq);
        preorden(raiz->der);
    }
}


void postorden(Pasajero* raiz) {
    if (raiz != NULL) {
        postorden(raiz->izq);
        postorden(raiz->der);
        printf("Doc: %d | Destino: %s | Tipo: %s\n",
               raiz->documento, raiz->destino,
               raiz->tipo_pasaje ? "Ida y Regreso" : "Ida");
    }
}


int contarPasajeros(Pasajero* raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarPasajeros(raiz->izq) + contarPasajeros(raiz->der);
}


Pasajero* buscar(Pasajero* raiz, int doc) {
    if (raiz == NULL || raiz->documento == doc) {
        return raiz;
    }
    if (doc < raiz->documento) {
        return buscar(raiz->izq, doc);
    }
    return buscar(raiz->der, doc);
}


Pasajero* minimo(Pasajero* nodo) {
    while (nodo != NULL && nodo->izq != NULL) {
        nodo = nodo->izq;
    }
    return nodo;
}


Pasajero* eliminar(Pasajero* raiz, int doc) {
    if (raiz == NULL) return raiz;

    if (doc < raiz->documento) {
        raiz->izq = eliminar(raiz->izq, doc);
    } else if (doc > raiz->documento) {
        raiz->der = eliminar(raiz->der, doc);
    } else {
        if (raiz->izq == NULL) {
            Pasajero* temp = raiz->der;
            free(raiz);
            return temp;
        } else if (raiz->der == NULL) {
            Pasajero* temp = raiz->izq;
            free(raiz);
            return temp;
        }
        Pasajero* temp = minimo(raiz->der);
        raiz->documento = temp->documento;
        strcpy(raiz->destino, temp->destino);
        raiz->tipo_pasaje = temp->tipo_pasaje;
        raiz->der = eliminar(raiz->der, temp->documento);
    }
    return raiz;
}


void liberarArbol(Pasajero* raiz) {
    if (raiz != NULL) {
        liberarArbol(raiz->izq);
        liberarArbol(raiz->der);
        free(raiz);
    }
}
