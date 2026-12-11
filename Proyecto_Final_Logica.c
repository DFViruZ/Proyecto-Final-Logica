/*
 * PROYECTO FINAL - LOGICA DE PROGRAMACION 2026
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PRODUCTOS 50
#define LONG_NOMBRE   30
#define MAX_CODIGO    99999
#define MAX_CANTIDAD  99999
#define FILAS_MENU    14   /* lineas que ocupa el menu y el panel */
#define FILAS_PANEL   9    /* productos que caben en el panel */

/* ---------- PROTOTIPOS DE FUNCIONES ---------- */

/*No recibe parametros y no regresa valor */
void limpiarBuffer(void);
void mostrarEncabezadoTabla(void);
void limpiarPantalla(void);
void pausa(void);

/*Recibe parametros y no regresa valor */
void leerNombre(char destino[]);
void mostrarPantalla(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
void lineaMenu(int fila);
void lineaPanel(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total, int fila);
void mostrarFila(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int i);
void mostrarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int i);
void mostrarInventario(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
void consultarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
void realizarVenta(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
void mostrarTicket(int codigo, char nombre[], int cantidad, float precio, float importe, int restante);
void ordenarPorNombre(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
void intercambiarProductos(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int a, int b);

/*No recibe parametros pero SI regresa un valor */
float leerPrecio(void);
char leerConfirmacion(void);

/*Recibe parametros y SI regresa un valor */
int leerEnteroEnRango(int min, int max);
int buscarProducto(int codigos[], int total, int codigo);
int buscarPorNombre(char nombres[][LONG_NOMBRE], int total, char nombre[]);
int compararNombres(char a[], char b[]);
int agregarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
int eliminarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
int cargarDatosEjemplo(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total);
float valorTotalInventario(int cantidades[], float precios[], int total);
int productoMasCaro(float precios[], int total);

/* ---------- PROGRAMA PRINCIPAL ---------- */

int main(void)
{
    /* Arreglos paralelos: la informacion del producto i esta en la misma posicion */
    int codigos[MAX_PRODUCTOS];
    char nombres[MAX_PRODUCTOS][LONG_NOMBRE];   /* matriz de caracteres: una cadena por fila */
    int cantidades[MAX_PRODUCTOS];
    float precios[MAX_PRODUCTOS];
    int total=0;      /* cuantos productos hay registrados */
    int opcion;
    int pos;

    do {
        limpiarPantalla();
        mostrarPantalla(codigos, nombres, cantidades, precios, total);
        printf("Elige una opcion: ");
        opcion=leerEnteroEnRango(0, 9);

        switch(opcion) {
            case 1:
                total=agregarProducto(codigos, nombres, cantidades, precios, total);
                break;
            case 2:
                consultarProducto(codigos, nombres, cantidades, precios, total);
                break;
            case 3:
                total=eliminarProducto(codigos, nombres, cantidades, precios, total);
                break;
            case 4:
                mostrarInventario(codigos, nombres, cantidades, precios, total);
                break;
            case 5:
                realizarVenta(codigos, nombres, cantidades, precios, total);
                break;
            case 6:
                ordenarPorNombre(codigos, nombres, cantidades, precios, total);
                limpiarPantalla();   /* se redibuja para que el panel ya salga ordenado */
                mostrarPantalla(codigos, nombres, cantidades, precios, total);
                if(total>0) {
                    printf("\nProductos ordenados por nombre (A-Z).\n");
                } else {
                    printf("\nEl inventario esta vacio.\n");
                }
                break;
            case 7:
                printf("\nValor total del inventario: $%.2f\n",
                       valorTotalInventario(cantidades, precios, total));
                break;
            case 8:
                pos=productoMasCaro(precios, total);
                if(pos==-1) {
                    printf("\nEl inventario esta vacio.\n");
                } else {
                    printf("\nProducto con el precio mas alto:\n");
                    mostrarProducto(codigos, nombres, cantidades, precios, pos);
                }
                break;
            case 9:
                total=cargarDatosEjemplo(codigos, nombres, cantidades, precios, total);
                break;
            case 0:
                printf("\nHasta luego, gracias por usar el sistema.\n");
                break;
        }

        if(opcion!=0) {
            pausa();
        }
    } while(opcion!=0);

    return 0;
}

/* ---------- ENTRADA DE DATOS CON VALIDACION ---------- */

void limpiarBuffer(void)
{
    char c;

    c=getchar();
    while(c!='\n') {
        c=getchar();
    }
}

/* Borra la pantalla (en Windows el comando es cls) */
void limpiarPantalla(void)
{
    system("cls");
}

/* Espera a que el usuario presione Enter para poder leer los resultados */
void pausa(void)
{
    printf("\nPresiona Enter para volver al menu...");
    getchar();
}

/* Lee un entero y repite hasta que sea un numero valido dentro de [min, max] */
int leerEnteroEnRango(int min, int max)
{
    int valor;
    char c;
    int resultado;
    int correcto=0;

    do {
        resultado=scanf("%d%c", &valor, &c);
        if(resultado==2&&c=='\n') {
            if(valor>=min&&valor<=max) {
                correcto=1;
            } else {
                printf("Valor fuera de rango. Debe estar entre %d y %d: ", min, max);
            }
        } else {
            printf("Entrada invalida. Escribe solo numeros enteros: ");
            limpiarBuffer();
        }
    } while(!correcto);

    return valor;
}

/* Lee un precio (decimal) mayor que 0 */
float leerPrecio(void)
{
    float valor;
    char c;
    int resultado;
    int correcto=0;

    do {
        resultado=scanf("%f%c", &valor, &c);
        if(resultado==2&&c=='\n') {
            if(valor>0&&valor<=1000000) {
                correcto=1;
            } else {
                printf("El precio debe ser mayor que 0 y maximo 1000000: ");
            }
        } else {
            printf("Entrada invalida. Escribe un numero (ej. 25.50): ");
            limpiarBuffer();
        }
    } while(!correcto);

    return valor;
}

/* Lee una respuesta S/N y la regresa en mayuscula */
char leerConfirmacion(void)
{
    char letra;
    char c;
    int resultado;
    int correcto=0;

    do {
        resultado=scanf(" %c%c", &letra, &c);
        if(resultado==2&&c=='\n'&&(toupper(letra)=='S'||toupper(letra)=='N')) {
            correcto=1;
        } else {
            printf("Respuesta invalida. Escribe S o N: ");
            if(!(resultado==2&&c=='\n')) {
                limpiarBuffer();
            }
        }
    } while(!correcto);

    return toupper(letra);
}

/* Lee un nombre (puede tener espacios) caracter por caracter con getchar
   y lo guarda en la cadena destino. No permite nombres vacios. */
void leerNombre(char destino[])
{
    int i;
    char c;

    do {
        i=0;
        c=getchar();
        while(c!='\n'&&i<LONG_NOMBRE-1) {
            destino[i]=c;
            i++;
            c=getchar();
        }
        destino[i]='\0';         
        if(c!='\n') {
            limpiarBuffer();        
        }
        if(i==0) {
            printf("El nombre no puede estar vacio. Escribe el nombre: ");
        }
    } while(i==0);
}

/* ---------- MODULO DE ALTAS ---------- */

/* Busqueda secuencial: regresa la posicion del codigo o -1 si no existe */
int buscarProducto(int codigos[], int total, int codigo)
{
    int i;

    for(i=0;i<total;i++) {
        if(codigos[i]==codigo) {
            return i;
        }
    }
    return -1;
}

/* Busqueda secuencial por nombre (sin importar mayusculas): regresa la posicion o -1 */
int buscarPorNombre(char nombres[][LONG_NOMBRE], int total, char nombre[])
{
    int i;

    for(i=0;i<total;i++) {
        if(compararNombres(nombres[i], nombre)==0) {
            return i;
        }
    }
    return -1;
}

/* Agrega un producto y regresa el nuevo total de productos */
int agregarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int codigo;

    if(total>=MAX_PRODUCTOS) {
        printf("\nEl inventario esta lleno (maximo %d productos).\n", MAX_PRODUCTOS);
        return total;
    }

    printf("\n--- AGREGAR PRODUCTO ---\n");
    printf("Codigo (1-%d): ", MAX_CODIGO);
    codigo=leerEnteroEnRango(1, MAX_CODIGO);

    /* Validacion: no permitir codigos repetidos */
    if(buscarProducto(codigos, total, codigo)!=-1) {
        printf("Error: ya existe un producto con el codigo %d.\n", codigo);
        return total;
    }

    codigos[total]=codigo;
    printf("Nombre: ");
    leerNombre(nombres[total]);
    printf("Cantidad (0-%d): ", MAX_CANTIDAD);
    cantidades[total]=leerEnteroEnRango(0, MAX_CANTIDAD);
    printf("Precio: $");
    precios[total]=leerPrecio();

    printf("Producto agregado correctamente.\n");
    return total+1;
}

/* Carga productos de prueba (solo si el inventario esta vacio) */
int cargarDatosEjemplo(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int codEj[6]={101, 102, 103, 104, 105, 106};
    char nomEj[6][LONG_NOMBRE]={"Leche", "Frijol", "Cafe", "Arroz", "Aceite", "Azucar"};
    int cantEj[6]={30, 25, 10, 40, 15, 3};
    float precEj[6]={24.90, 32.00, 120.75, 28.50, 65.00, 41.50};
    int i;

    if(total!=0) {
        printf("\nLos datos de ejemplo solo se cargan con el inventario vacio.\n");
        return total;
    }

    for(i=0;i<6;i++) {
        codigos[i]=codEj[i];
        strcpy(nombres[i], nomEj[i]);
        cantidades[i]=cantEj[i];
        precios[i]=precEj[i];
    }
    printf("\nSe cargaron 6 productos de ejemplo.\n");
    return 6;
}

/* ---------- MODULO DE BAJAS Y CONSULTAS ---------- */

void mostrarEncabezadoTabla(void)
{
    printf("\n%-7s %-29s %8s %10s\n", "CODIGO", "NOMBRE", "CANTIDAD", "PRECIO");
    printf("--------------------------------------------------------------\n");
}

void mostrarFila(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int i)
{
    printf("%-7d %-29s %8d %10.2f\n", codigos[i], nombres[i], cantidades[i], precios[i]);
}

void mostrarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int i)
{
    printf("  Codigo:   %d\n", codigos[i]);
    printf("  Nombre:   %s\n", nombres[i]);
    printf("  Cantidad: %d\n", cantidades[i]);
    printf("  Precio:   $%.2f\n", precios[i]);
}

void mostrarInventario(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int i;

    if(total==0) {
        printf("\nEl inventario esta vacio.\n");
        return;
    }

    mostrarEncabezadoTabla();
    for(i=0;i<total;i++) {
        mostrarFila(codigos, nombres, cantidades, precios, i);
    }
    printf("Total de productos: %d\n", total);
}

void consultarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int codigo;
    int criterio;
    int pos;
    char nombre[LONG_NOMBRE];

    if(total==0) {
        printf("\nEl inventario esta vacio.\n");
        return;
    }

    printf("\n--- BUSCAR PRODUCTO ---\n");
    printf("Buscar por: 1. Codigo  2. Nombre: ");
    criterio=leerEnteroEnRango(1, 2);

    if(criterio==1) {
        printf("Codigo a buscar: ");
        codigo=leerEnteroEnRango(1, MAX_CODIGO);
        pos=buscarProducto(codigos, total, codigo);
    } else {
        printf("Nombre a buscar: ");
        leerNombre(nombre);
        pos=buscarPorNombre(nombres, total, nombre);
    }

    if(pos==-1) {
        printf("No se encontro ningun producto con ese dato.\n");
    } else {
        printf("Producto encontrado:\n");
        mostrarProducto(codigos, nombres, cantidades, precios, pos);
    }
}

/* Elimina un producto recorriendo los elementos para tapar el hueco.
   Regresa el nuevo total de productos. */
int eliminarProducto(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int codigo;
    int pos;
    int i;
    char respuesta;

    if(total==0) {
        printf("\nEl inventario esta vacio.\n");
        return total;
    }

    printf("\n--- ELIMINAR PRODUCTO ---\n");
    printf("Codigo del producto a eliminar: ");
    codigo=leerEnteroEnRango(1, MAX_CODIGO);
    pos=buscarProducto(codigos, total, codigo);

    if(pos==-1) {
        printf("No existe ningun producto con el codigo %d.\n", codigo);
        return total;
    }

    mostrarProducto(codigos, nombres, cantidades, precios, pos);
    printf("Seguro que deseas eliminarlo? (S/N): ");
    respuesta=leerConfirmacion();

    if(respuesta=='S') {
        /* Mover cada elemento una posicion hacia la izquierda */
        for(i=pos;i<total-1;i++) {
            codigos[i]=codigos[i+1];
            strcpy(nombres[i], nombres[i+1]);
            cantidades[i]=cantidades[i+1];
            precios[i]=precios[i+1];
        }
        printf("Producto eliminado.\n");
        return total-1;
    }

    printf("Eliminacion cancelada.\n");
    return total;
}

/* ---------- MODULO DE VENTAS ---------- */

void realizarVenta(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int codigo;
    int pos;
    int cantidad;
    float importe;

    if(total==0) {
        printf("\nEl inventario esta vacio, no hay nada que vender.\n");
        return;
    }

    printf("\n--- REALIZAR VENTA ---\n");
    printf("Codigo del producto: ");
    codigo=leerEnteroEnRango(1, MAX_CODIGO);
    pos=buscarProducto(codigos, total, codigo);

    if(pos==-1) {
        printf("No existe ningun producto con el codigo %d.\n", codigo);
        return;
    }

    printf("Producto: %s | Stock: %d | Precio: $%.2f\n", nombres[pos], cantidades[pos], precios[pos]);
    if(cantidades[pos]==0) {
        printf("Venta cancelada: el producto no tiene stock.\n");
        return;
    }

    printf("Cantidad a vender: ");
    cantidad=leerEnteroEnRango(1, MAX_CANTIDAD);

    /* Validacion de stock */
    if(cantidad>cantidades[pos]) {
        printf("Venta cancelada: stock insuficiente (disponible: %d, solicitado: %d).\n",
               cantidades[pos], cantidad);
        return;
    }

    importe=(float)cantidad*precios[pos];
    cantidades[pos]=cantidades[pos]-cantidad;
    mostrarTicket(codigos[pos], nombres[pos], cantidad, precios[pos], importe, cantidades[pos]);
}

void mostrarTicket(int codigo, char nombre[], int cantidad, float precio, float importe, int restante)
{
    printf("\n==============================\n");
    printf("         TICKET DE VENTA\n");
    printf("==============================\n");
    printf("Codigo:          %d\n", codigo);
    printf("Producto:        %s\n", nombre);
    printf("Cantidad:        %d\n", cantidad);
    printf("Precio unitario: $%.2f\n", precio);
    printf("------------------------------\n");
    printf("TOTAL A PAGAR:   $%.2f\n", importe);
    printf("==============================\n");
    printf("Stock restante:  %d\n", restante);
}

/* ---------- MODULO DE REPORTES Y UTILIDADES ---------- */

/* Compara dos cadenas ignorando mayusculas/minusculas.
   Regresa <0 si a va antes que b, 0 si son iguales, >0 si va despues. */
int compararNombres(char a[], char b[])
{
    int i=0;

    while(a[i]!='\0'&&b[i]!='\0'&&tolower(a[i])==tolower(b[i])) {
        i++;
    }
    return tolower(a[i])-tolower(b[i]);
}

/* Intercambia el producto de la posicion a con el de la posicion b en los 4 arreglos */
void intercambiarProductos(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int a, int b)
{
    int auxInt;
    float auxFloat;
    char auxNombre[LONG_NOMBRE];

    auxInt=codigos[a];
    codigos[a]=codigos[b];
    codigos[b]=auxInt;

    strcpy(auxNombre, nombres[a]);
    strcpy(nombres[a], nombres[b]);
    strcpy(nombres[b], auxNombre);

    auxInt=cantidades[a];
    cantidades[a]=cantidades[b];
    cantidades[b]=auxInt;

    auxFloat=precios[a];
    precios[a]=precios[b];
    precios[b]=auxFloat;
}

/* Ordenamiento por seleccion (por nombre, de la A a la Z) */
void ordenarPorNombre(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int i;
    int j;
    int menor;

    for(i=0;i<total-1;i++) {
        menor=i;
        for(j=i+1;j<total;j++) {
            if(compararNombres(nombres[j], nombres[menor])<0) {
                menor=j;
            }
        }
        if(menor!=i) {
            intercambiarProductos(codigos, nombres, cantidades, precios, i, menor);
        }
    }
}

/* Suma de cantidad * precio de todos los productos */
float valorTotalInventario(int cantidades[], float precios[], int total)
{
    int i;
    float suma=0;

    for(i=0;i<total;i++) {
        suma=suma+(float)cantidades[i]*precios[i];
    }
    return suma;
}

/* Regresa la posicion del producto con mayor precio (-1 si no hay productos) */
int productoMasCaro(float precios[], int total)
{
    int i;
    int mayor=0;

    if(total==0) {
        return -1;
    }

    for(i=1;i<total;i++) {
        if(precios[i]>precios[mayor]) {
            mayor=i;
        }
    }
    return mayor;
}

/* ---------- MENU ---------- */

/* Dibuja el menu a la izquierda y el inventario a la derecha, linea por linea */
void mostrarPantalla(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total)
{
    int fila;

    for(fila=0;fila<FILAS_MENU;fila++) {
        lineaMenu(fila);
        lineaPanel(codigos, nombres, cantidades, precios, total, fila);
        printf("\n");
    }
}

/* Imprime la linea "fila" del menu, rellenada hasta el ancho de la columna */
void lineaMenu(int fila)
{
    switch(fila) {
        case 0:  printf("%-64s", "====================================="); break;
        case 1:  printf("%-64s", "   SISTEMA DE GESTION DE INVENTARIO"); break;
        case 2:  printf("%-64s", "====================================="); break;
        case 3:  printf("%-64s", " 1. Agregar producto"); break;
        case 4:  printf("%-64s", " 2. Buscar producto por codigo"); break;
        case 5:  printf("%-64s", " 3. Eliminar producto"); break;
        case 6:  printf("%-64s", " 4. Mostrar todos los productos"); break;
        case 7:  printf("%-64s", " 5. Realizar una venta"); break;
        case 8:  printf("%-64s", " 6. Ordenar productos por nombre"); break;
        case 9:  printf("%-64s", " 7. Valor total del inventario"); break;
        case 10: printf("%-64s", " 8. Producto con el precio mas alto"); break;
        case 11: printf("%-64s", " 9. Cargar datos de ejemplo"); break;
        case 12: printf("%-64s", " 0. Salir"); break;
        case 13: printf("%-64s", "-------------------------------------"); break;
    }
}

/* Imprime la linea "fila" del panel con el inventario actual */
void lineaPanel(int codigos[], char nombres[][LONG_NOMBRE], int cantidades[], float precios[], int total, int fila)
{
    int i;

    if(fila==0) {
        printf("=== INVENTARIO EN VIVO ===");
    } else if(fila==1) {
        printf("Productos: %d   Valor: $%.2f", total, valorTotalInventario(cantidades, precios, total));
    } else if(fila==2) {
        printf("%-6s %-20s %5s %9s", "COD", "NOMBRE", "CANT", "PRECIO");
    } else if(fila==3) {
        printf("-------------------------------------------");
    } else if(fila<4+FILAS_PANEL) {
        i=fila-4;
        if(i<total) {
            printf("%-6d %-20.20s %5d %9.2f", codigos[i], nombres[i], cantidades[i], precios[i]);
        }
    } else if(total>FILAS_PANEL) {
        printf("... y %d mas (opcion 4 para verlos)", total-FILAS_PANEL);
    }
}