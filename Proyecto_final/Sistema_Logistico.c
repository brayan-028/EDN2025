#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo_pedido {
    char nombre_destino[50];
    int cantidad_solicitada;
    struct nodo_pedido* siguiente;
} nodo_pedido;

typedef struct nodo_avl {
    int fecha_vencimiento;
    int stock_total;
    char nombre_producto[50];
    nodo_pedido* cabeza_pedidos;
    int altura;
    struct nodo_avl* izq;
    struct nodo_avl* der;
} nodo_avl;


int altura(nodo_avl* nodo);
int factor_equilibrio(nodo_avl* nodo);
void actualizar_altura(nodo_avl* nodo);
nodo_avl* rotacion_simple_izquierda(nodo_avl* nodo);
nodo_avl* rotacion_simple_derecha(nodo_avl* nodo);
nodo_avl* rotacion_doble_izquierda(nodo_avl* nodo);
nodo_avl* rotacion_doble_derecha(nodo_avl* nodo);
nodo_avl* balancear(nodo_avl* nodo);
nodo_avl* insertar_avl(nodo_avl* raiz, int fecha, int cantidad, char* producto);
nodo_avl* buscar_fecha(nodo_avl* raiz, int fecha);
nodo_avl* nodo_mas_izquierda(nodo_avl* nodo);
nodo_avl* eliminar_avl(nodo_avl* raiz, int fecha);
nodo_pedido* encolar(nodo_pedido* cabeza, char* destino, int cantidad);
nodo_pedido* cancelar_pedido(nodo_pedido* cabeza, char* destino, int cantidad);
int contar_pedidos(nodo_pedido* cabeza);
void liberar_cola(nodo_pedido* cabeza);
void liberar_arbol(nodo_avl* raiz);
void recepcion_mercancia(nodo_avl** raiz);
void registrar_despacho(nodo_avl* raiz);
void cancelar_operacion(nodo_avl** raiz);
void reporte_estado(nodo_avl* raiz);


int main() {
    nodo_avl* raiz = NULL;
    int opcion;

    do {
        printf("\n=== Sistema logistico puerto de buenaventura ===\n");
        printf("1. Recepcion de mercancia\n");
        printf("2. Registrar pedido de despacho\n");
        printf("3. Cancelacion (Baja de producto / Cancelar pedido)\n");
        printf("4. Reporte de estado\n");
        printf("5. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                recepcion_mercancia(&raiz);
                break;
            case 2:
                registrar_despacho(raiz);
                break;
            case 3:
                cancelar_operacion(&raiz);
                break;
            case 4:
                if (raiz == NULL) {
                    printf("inventario vacio.\n");
                } else {
                    reporte_estado(raiz);
                }
                break;
            case 5:
                printf("saliendo...\n");
                break;
            default:
                printf("opcion invalida.\n");
        }
    } while (opcion != 5);

    liberar_arbol(raiz);
    return 0;
}



int altura(nodo_avl* nodo) {
    if (nodo == NULL) return 0;
    return nodo->altura;
}

int factor_equilibrio(nodo_avl* nodo) {
    if (nodo == NULL) return 0;
    return altura(nodo->der) - altura(nodo->izq);
}

void actualizar_altura(nodo_avl* nodo) {
    if (nodo != NULL) {
        int alt_izq = altura(nodo->izq);
        int alt_der = altura(nodo->der);
        nodo->altura = (alt_izq > alt_der ? alt_izq : alt_der) + 1;
    }
}

nodo_avl* rotacion_simple_izquierda(nodo_avl* nodo) {
    nodo_avl* nueva_raiz = nodo->der;
    nodo->der = nueva_raiz->izq;
    nueva_raiz->izq = nodo;
    actualizar_altura(nodo);
    actualizar_altura(nueva_raiz);
    return nueva_raiz;
}

nodo_avl* rotacion_simple_derecha(nodo_avl* nodo) {
    nodo_avl* nueva_raiz = nodo->izq;
    nodo->izq = nueva_raiz->der;
    nueva_raiz->der = nodo;
    actualizar_altura(nodo);
    actualizar_altura(nueva_raiz);
    return nueva_raiz;
}

nodo_avl* rotacion_doble_izquierda(nodo_avl* nodo) {
    nodo->der = rotacion_simple_derecha(nodo->der);
    return rotacion_simple_izquierda(nodo);
}

nodo_avl* rotacion_doble_derecha(nodo_avl* nodo) {
    nodo->izq = rotacion_simple_izquierda(nodo->izq);
    return rotacion_simple_derecha(nodo);
}

nodo_avl* balancear(nodo_avl* nodo) {
    if (nodo == NULL) return nodo;

    actualizar_altura(nodo);
    int fe = factor_equilibrio(nodo);

    if (fe < -1) {
        int fe_hijo = factor_equilibrio(nodo->izq);
        if (fe_hijo <= 0) {
            nodo = rotacion_simple_derecha(nodo);
        } else {
            nodo = rotacion_doble_derecha(nodo);
        }
    } else if (fe > 1) {
        int fe_hijo = factor_equilibrio(nodo->der);
        if (fe_hijo >= 0) {
            nodo = rotacion_simple_izquierda(nodo);
        } else {
            nodo = rotacion_doble_izquierda(nodo);
        }
    }

    return nodo;
}

nodo_avl* insertar_avl(nodo_avl* raiz, int fecha, int cantidad, char* producto) {
    if (raiz == NULL) {
        nodo_avl* nuevo = (nodo_avl*)malloc(sizeof(nodo_avl));
        nuevo->fecha_vencimiento = fecha;
        nuevo->stock_total = cantidad;
        strcpy(nuevo->nombre_producto, producto);
        nuevo->cabeza_pedidos = NULL;
        nuevo->altura = 1;
        nuevo->izq = nuevo->der = NULL;
        return nuevo;
    }

    if (fecha < raiz->fecha_vencimiento) {
        raiz->izq = insertar_avl(raiz->izq, fecha, cantidad, producto);
    } else if (fecha > raiz->fecha_vencimiento) {
        raiz->der = insertar_avl(raiz->der, fecha, cantidad, producto);
    } else {
        printf("Error: ya existe un lote con fecha de vencimiento %d.\n", fecha);
        return raiz;
    }

    return balancear(raiz);
}

nodo_avl* buscar_fecha(nodo_avl* raiz, int fecha) {
    if (raiz == NULL || raiz->fecha_vencimiento == fecha) {
        return raiz;
    }
    if (fecha < raiz->fecha_vencimiento) {
        return buscar_fecha(raiz->izq, fecha);
    } else {
        return buscar_fecha(raiz->der, fecha);
    }
}

nodo_avl* nodo_mas_izquierda(nodo_avl* nodo) {
    while (nodo && nodo->izq != NULL) {
        nodo = nodo->izq;
    }
    return nodo;
}


void liberar_cola(nodo_pedido* cabeza);

nodo_avl* eliminar_avl(nodo_avl* raiz, int fecha) {
    if (raiz == NULL) return raiz;

    if (fecha < raiz->fecha_vencimiento) {
        raiz->izq = eliminar_avl(raiz->izq, fecha);
    } else if (fecha > raiz->fecha_vencimiento) {
        raiz->der = eliminar_avl(raiz->der, fecha);
    } else {
        if (raiz->izq == NULL) {
            nodo_avl* temp = raiz->der;
            free(raiz);
            return temp;
        } else if (raiz->der == NULL) {
            nodo_avl* temp = raiz->izq;
            free(raiz);
            return temp;
        }

        nodo_avl* sucesor = nodo_mas_izquierda(raiz->der);
        raiz->fecha_vencimiento = sucesor->fecha_vencimiento;
        raiz->stock_total = sucesor->stock_total;
        strcpy(raiz->nombre_producto, sucesor->nombre_producto);
        liberar_cola(sucesor->cabeza_pedidos);
        raiz->der = eliminar_avl(raiz->der, sucesor->fecha_vencimiento);
    }

    return balancear(raiz);
}



nodo_pedido* encolar(nodo_pedido* cabeza, char* destino, int cantidad) {
    nodo_pedido* nuevo = (nodo_pedido*)malloc(sizeof(nodo_pedido));
    strcpy(nuevo->nombre_destino, destino);
    nuevo->cantidad_solicitada = cantidad;
    nuevo->siguiente = NULL;

    if (cabeza == NULL) {
        return nuevo;
    }

    nodo_pedido* temp = cabeza;
    while (temp->siguiente != NULL) {
        temp = temp->siguiente;
    }
    temp->siguiente = nuevo;
    return cabeza;
}

nodo_pedido* cancelar_pedido(nodo_pedido* cabeza, char* destino, int cantidad) {
    if (cabeza == NULL) return NULL;

    nodo_pedido* actual = cabeza;
    nodo_pedido* anterior = NULL;

    while (actual != NULL) {
        if (strcmp(actual->nombre_destino, destino) == 0 &&
            actual->cantidad_solicitada == cantidad) {
            if (anterior == NULL) {
                cabeza = actual->siguiente;
            } else {
                anterior->siguiente = actual->siguiente;
            }
            free(actual);
            return cabeza;
        }
        anterior = actual;
        actual = actual->siguiente;
    }

    printf("Pedido no encontrado.\n");
    return cabeza;
}

int contar_pedidos(nodo_pedido* cabeza) {
    int cont = 0;
    nodo_pedido* temp = cabeza;
    while (temp != NULL) {
        cont++;
        temp = temp->siguiente;
    }
    return cont;
}

void liberar_cola(nodo_pedido* cabeza) {
    nodo_pedido* temp;
    while (cabeza != NULL) {
        temp = cabeza;
        cabeza = cabeza->siguiente;
        free(temp);
    }
}



void liberar_arbol(nodo_avl* raiz) {
    if (raiz == NULL) return;

    liberar_arbol(raiz->izq);
    liberar_arbol(raiz->der);
    liberar_cola(raiz->cabeza_pedidos);
    free(raiz);
}



void recepcion_mercancia(nodo_avl** raiz) {
    int fecha, cantidad;
    char producto[50];

    printf("Ingrese fecha de vencimiento (AAAAMMDD): ");
    scanf("%d", &fecha);
    printf("Ingrese cantidad: ");
    scanf("%d", &cantidad);
    printf("Ingrese nombre del producto: ");
    scanf("%s", producto);

    if (buscar_fecha(*raiz, fecha) != NULL) {
        printf("Error: Ya existe un lote con fecha %d.\n", fecha);
        return;
    }

    *raiz = insertar_avl(*raiz, fecha, cantidad, producto);
    printf("Lote insertado correctamente.\n");
}

void registrar_despacho(nodo_avl* raiz) {
    int fecha, cantidad;
    char destino[50];

    printf("Buscar producto para despacho (fecha AAAAMMDD): ");
    scanf("%d", &fecha);

    nodo_avl* nodo = buscar_fecha(raiz, fecha);
    if (nodo == NULL) {
        printf("No se encontro un lote con esa fecha.\n");
        return;
    }

    printf("Ingrese destino: ");
    scanf("%s", destino);
    printf("ingrese cantidad solicitada: ");
    scanf("%d", &cantidad);

    if (cantidad > nodo->stock_total) {
        printf("Stock insuficiente. disponible: %d\n", nodo->stock_total);
        return;
    }

    nodo->cabeza_pedidos = encolar(nodo->cabeza_pedidos, destino, cantidad);
    nodo->stock_total -= cantidad;
    printf("Pedido registrado y stock actualizado.\n");
}

void cancelar_operacion(nodo_avl** raiz) {
    int opcion;
    printf("1. Baja de producto (eliminar nodo avl)\n");
    printf("2. Cancelar pedido especifico\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    if (opcion == 1) {
        int fecha;
        printf("Ingrese fecha de vencimiento a eliminar: ");
        scanf("%d", &fecha);

        nodo_avl* nodo = buscar_fecha(*raiz, fecha);
        if (nodo == NULL) {
            printf("No se encontro el lote.\n");
            return;
        }

        liberar_cola(nodo->cabeza_pedidos);
        *raiz = eliminar_avl(*raiz, fecha);
        printf("Lote eliminado y arbol balanceado.\n");
    } else if (opcion == 2) {
        int fecha, cantidad;
        char destino[50];

        printf("Fecha del lote: ");
        scanf("%d", &fecha);
        nodo_avl* nodo = buscar_fecha(*raiz, fecha);
        if (nodo == NULL) {
            printf("Lote no encontrado.\n");
            return;
        }

        printf("Destino del pedido: ");
        scanf("%s", destino);
        printf("Cantidad del pedido: ");
        scanf("%d", &cantidad);

        nodo->cabeza_pedidos = cancelar_pedido(nodo->cabeza_pedidos, destino, cantidad);
        nodo->stock_total += cantidad;
        printf("Pedido cancelado y stock restablecido.\n");
    } else {
        printf("Opcion invalida.\n");
    }
}

void reporte_estado(nodo_avl* raiz) {
    if (raiz == NULL) return;

    reporte_estado(raiz->izq);

    printf("Fecha: %d\n", raiz->fecha_vencimiento);
    printf("Producto: %s\n", raiz->nombre_producto);
    printf("Stock disponible: %d\n", raiz->stock_total);
    printf("Pedidos en espera: %d\n", contar_pedidos(raiz->cabeza_pedidos));
    printf("------------------------\n");

    reporte_estado(raiz->der);
}
