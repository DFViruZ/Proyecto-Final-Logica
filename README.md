# Sistema de Gestión de Inventario

Proyecto Final de **Lógica de Programación** (Opción 1), Ingeniería en Sistemas Computacionales, Universidad Autónoma de Aguascalientes, 2026.

Programa en **ANSI C** que corre en la consola y permite administrar el inventario de una tienda: registrar productos, consultarlos, eliminarlos, vender y obtener reportes. Está hecho solo con los temas del curso: estructuras de control, arreglos y matrices, y funciones. No usa `struct`, apuntadores, memoria dinámica, archivos ni recursividad.

## Contenido del repositorio

| Archivo | Descripción |
|---|---|
| `Proyecto_Final_Logica.c` | Código fuente completo (~650 líneas) |
| `Reporte_Sistema_de_Inventario_final.pdf` | Reporte técnico: análisis, diseño, implementación, plan de pruebas y manual de usuario |

## Funciones del programa

| Opción | Qué hace |
|---|---|
| 1 | Agregar producto (código único, nombre, cantidad y precio) |
| 2 | Buscar producto por código o por nombre (sin distinguir mayúsculas) |
| 3 | Eliminar producto, con confirmación S/N |
| 4 | Mostrar todos los productos |
| 5 | Realizar una venta con validación de stock y ticket |
| 6 | Ordenar productos por nombre (A-Z) con ordenamiento por selección |
| 7 | Calcular el valor total del inventario |
| 8 | Mostrar el producto con el precio más alto |
| 9 | Cargar 6 productos de ejemplo (solo con el inventario vacío) |
| 0 | Salir |

Junto al menú aparece un panel **"Inventario en vivo"** que se redibuja cada vez que se vuelve al menú. Todas las entradas se validan: letras donde se esperan números, valores fuera de rango, códigos repetidos, nombres vacíos, ventas sin stock suficiente, etc. El programa no se interrumpe y muestra un mensaje claro en cada caso.

## Cómo compilar y ejecutar

Requisitos:

- Windows y un compilador de C (gcc/MinGW, Dev-C++ o Visual Studio Code con gcc).
- Una consola de al menos 110 columnas de ancho para que el panel quepa a la derecha del menú.

```bash
gcc -std=c89 -Wall -Wextra -pedantic Proyecto_Final_Logica.c -o inventario
./inventario
```

En Windows, ejecuta `inventario.exe`. En Dev-C++ basta con abrir el archivo y presionar **F11**.

> **Nota:** el programa limpia la pantalla con `system("cls")`, un comando de Windows. En Linux o macOS cambia esa línea por `system("clear")`.

## Ejemplo de uso

1. Escribe `9` para cargar los datos de ejemplo (valor del inventario: $4994.00).
2. Escribe `1` y agrega el código 107, nombre `Pan Integral`, cantidad 12 y precio 8.5.
3. Escribe `5`, código 104 y cantidad 3. Se imprime el ticket por $85.50.
4. Escribe `2`, elige `2` (por nombre) y busca `Cafe`.
5. Escribe `6` para ordenar el inventario de la A a la Z.
6. Escribe `0` para salir.

## Diseño

Cada producto se guarda en **arreglos paralelos**, donde la posición `i` de los cuatro arreglos corresponde al mismo producto:

| Arreglo | Tipo | Contenido |
|---|---|---|
| `codigos[50]` | `int` | Código del producto |
| `nombres[50][30]` | matriz de `char` | Una cadena por fila (máximo 29 caracteres) |
| `cantidades[50]` | `int` | Existencias |
| `precios[50]` | `float` | Precio unitario |

- Capacidad máxima de 50 productos.
- Los datos viven en memoria y se pierden al cerrar el programa, como pide la Opción 1 del proyecto.
- El programa tiene 27 funciones además de `main`, de los cuatro tipos vistos en clase: sin parámetros y sin retorno, con parámetros y sin retorno, sin parámetros y con retorno, y con parámetros y con retorno.
- Algoritmos usados: búsqueda secuencial, eliminación con desplazamiento de elementos y ordenamiento por selección.

El reporte en PDF incluye los diagramas de flujo, el pseudocódigo, el catálogo de funciones, 24 pruebas con sus resultados y el manual de usuario.

## Pruebas

El reporte documenta 24 casos de prueba, entre ellos entradas inválidas, códigos duplicados, ventas con stock insuficiente, inventario vacío e inventario lleno. En la prueba de flujo completo (cargar ejemplos, agregar el 107, vender 3 de arroz y eliminar el 101) el valor final del inventario fue **$4263.50**, igual al cálculo hecho por separado.

## Posibles mejoras

Guardar el inventario en archivos, usar `struct` en lugar de arreglos paralelos, buscar por nombre parcial, agregar más filtros de ordenamiento y alertas de stock bajo, y permitir ventas de varios productos en un mismo ticket.

## Autor

**Juan Carlos Díaz López** · Grupo C
Profesora: Estela Lizbeth Muñoz Andrade
