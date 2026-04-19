//UVM - Logica de programación -Proyecto integrador Etapa 2
//DEREK HERNANDEZ GARCIA Id= 940129613
//LUISA FERNANDA JAIME MARTINEZ Id=940130675
//CESAR MONFIL RAMIREZ Id=940094770
//OMAR VILLEDA OLGUIN Id=237337789

/*********/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100  //se define el tamaño del arreglo

struct Producto {   //Aqui el se definen las caracteristicas de lo que se requiere ingresar o registrar
    int clave;
    char nombre[50];
    float precio;
    int stock;
};

struct Producto inventario[MAX];   // Se crea el arreglo para los productos que se van a registrar
int total = 0;  // Se define un contador para aquellos productos que se van a guardar

// Guardar archivo en esta funcion se crea el archivo TXT donde nos ayudara a registrar los productos, asi como su modificacion 
// eliminacion, recibir productos y que quede guardado en este documento para su reutilizacion en cada opcion de este programa
void guardarArchivo() {
    FILE *archivo = fopen("InventPapeleria.txt", "w"); //Aqui se crea o sobreescribe el archivo donde se guardara la informacion
                                                       // del inventario , esta como 'w' en modo de escritura   
    for (int i = 0; i < total; i++) {         //Ciclo for donde recorre todos los elementos almacenados en el arreglo
        fprintf(archivo, "%d|%s|%.2f|%d\n", //Aqui se le asigna un formato a cada atributo
                inventario[i].clave,        //%d tipo entero para la clave del producto
                inventario[i].nombre,      //%s tipo string para el nombre del producto
                inventario[i].precio,      //%d tipo flotante para el costo del producto con 2 decimales
                inventario[i].stock);      //%d tipo entero para la existencia del prodcuto
    }

    fclose(archivo); // al terminar el ciclo, cerramos el archivo con la informacion que se tiene
}

// Cargar archivo, 
void cargarArchivo() {   // nombre de la funcion 
    FILE *archivo = fopen("InventPapeleria.txt", "r");  //La funcion abre el archivo con el nombre InventPapeleria en el modo lectura
                                                        
    if (archivo == NULL) return;  // si el archivo no se encuentra se aborta la ejecucion del resto del codigo

    while (fscanf(archivo, "%d|%49[^|]|%f|%d\n",   // una vez que se apertura el archivo se muestran los datos con formato especifico
                  &inventario[total].clave,        // mientras la condicion while se cumpla y no sea EOF "End of File"
                  inventario[total].nombre,
                  &inventario[total].precio,
                  &inventario[total].stock) != EOF) { 
        total++;                                    // contador que continua recorriendo el archivo hasta EOF
    }

    fclose(archivo);  // al terminar se cierra el archivo
}

// Buscar producto
int buscarProducto(int clave) {   // funcion donde se busca el prodcuto por medio del ID que se ingreso en el alta del producto
    for (int i = 0; i < total; i++) {   // se busca en el arreglo el ID (entero) una vez que se encuentra se muestra en caso contario
        if (inventario[i].clave == clave) return i;   // no se muestra nada
    }
    return -1;
}

// Agregar producto - primero verificamos en el arreglo que se tenga espacio para poder dar de alta nuevos productos
void agregarProducto() {
    if (total >= MAX) {   // si la condicion se cumple se envia le mensaje de "Inventario LLeno" y ya no permite registrar nuevo
        printf("Inventario lleno\n");
        return;
    }

    printf("\nClave: "); // si no se excede el limite del arreglo entonces el programa pide la clave del nuevo producto
    scanf("%d", &inventario[total].clave); //y este es asignado 

    if (buscarProducto(inventario[total].clave) != -1) {  // aqui se verifica que el ID no se encuentre ya asignado a otro producto
        printf("Clave ya existe\n"); // en caso de que si exista se envia mensaje de que ya existe ese ID
        return;
    }

    printf("Nombre: "); // se solicita ingresar el nombre del producto
    getchar();
    fgets(inventario[total].nombre, 50, stdin);  //se guarda la informacion ingresada en la estructura con un limite de 50 caracteres
    inventario[total].nombre[strcspn(inventario[total].nombre, "\n")] = 0; // aqui la funcion busca la posición del primer carácter de salto de línea

    printf("Precio: "); // Ingresamos el costo del producto y se guarda en nuestro arreglo
    scanf("%f", &inventario[total].precio);

    printf("Stock: "); //Ingresamos el stock del producto que se esta dando de alta
    scanf("%d", &inventario[total].stock);

    total++;    //aumenta el cotador para nuestro arreglo
    guardarArchivo();// se guarda en archivo de texto (nuestro arreglo)

    printf("Producto agregado\n"); //si todo es correcto se envia el mensaje de Producto agregado
}

// Mostrar inventario - aqui se recorre el arreglo y se muestra con saltos de linea y formato para cada atributo que se tiene
void mostrarInventario() {
    printf("\n--- INVENTARIO ---\n");

    for (int i = 0; i < total; i++) {
        printf("%d | %s | %.2f | %d\n",
               inventario[i].clave,
               inventario[i].nombre,
               inventario[i].precio,
               inventario[i].stock);
    }
}

// Modificar producto - en esta funcion se solicita el ID del productos para sobreescribir la informacion que se tiene en el arreglo
void modificarProducto() {
    int clave, i;

    printf("Clave: "); // se solicita el id del producto a modificar
    scanf("%d", &clave); // se lee la informacion del ID

    i = buscarProducto(clave);  // se hace un llamado a la funcion buscarProducto con el ID que ingreso el usuario

    if (i == -1) {      // Se verifica que el id exista en el arreglo, en caso contrario se envia el mensaje de que no existe
        printf("No existe\n");
        return;
    }

    printf("Nuevo nombre: ");  // una vez que se encuentra el id, se solicitan los nuevos datos del producto seleccionado
    getchar();
    fgets(inventario[i].nombre, 50, stdin); // se asigana el nuevo nombre con la condicion de 50 caracteres
    inventario[i].nombre[strcspn(inventario[i].nombre, "\n")] = 0;

    printf("Nuevo precio: "); // se solicita el nuevo precio del producto seleccionado
    scanf("%f", &inventario[i].precio);

    printf("Nuevo stock: ");  // se solicita el nuevo stock del producto seleccionado
    scanf("%d", &inventario[i].stock);

    guardarArchivo();  // se guarda la informacion en el archivo de texto y se envia mensaje de "Modificado"
    printf("Modificado\n");
}

// Eliminar producto
void eliminarProducto() {  //En esta funcion se busca el ID del producto para poder liberar del arreglo el espacio que ocupa 
    int clave, i;          // el producto "Eliminar"

    printf("Clave: ");  // Se ingresa la clave del producto
    scanf("%d", &clave);

    i = buscarProducto(clave); //Se busca el producto con el ID ingresado

    if (i == -1) {
        printf("No existe\n");  // en el caso de que no exista se envia mensaje
        return;
    }

    for (int j = i; j < total - 1; j++) {  //En este ciclo se evita salir de los límites del arreglo al acceder a j + 1
        inventario[j] = inventario[j + 1];// Si el producto existe, utiliza un ciclo for que comienza en la posición i. 
                                            //Mueve cada elemento siguiente una posición hacia atrás
    }

    total--;  //Esto funciona porque total es una variable global esto ayuda a la funcion eliminar
    guardarArchivo();

    printf("Eliminado\n");  // se confirma que se elimina el producto seleccionado
}

// Recibir producto - En esta funcion se se usa una parte de la funcion modificar, ya  que busca si existe el producto a recibir,
void recibirProducto() {    //se verifica que no exista el producto a recibir y actualiza la cantidad que se recibe, solo este
    int clave, cantidad, i;  // atributo

    printf("Clave: ");
    scanf("%d", &clave);

    i = buscarProducto(clave);

    if (i == -1) {
        printf("No existe\n");
        return;
    }

    printf("Cantidad: ");
    scanf("%d", &cantidad);

    inventario[i].stock += cantidad;
    guardarArchivo();   // una vez que esta actualizado el stock, se guarda en el archivo

    printf("Stock actualizado\n");
}

void menu(){
    int op;
                // Aqui se llaman a las funciones mediante un menu de opciones donde se ejecutan las funciones desarrolladas
    do {    // Conidicion "hacer - Mientras"
        printf("\n=== INVENTARIO PAPELERIA ===\n");
        printf("1. Ver inventario\n");
        printf("2. Agregar producto\n");
        printf("3. Modificar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Recibir producto\n");
        printf("6. Salir\n");
        printf("Opcion: ");
        scanf("%d", &op);

        switch (op) { // elegir un caso para ejecutar una funcion
            case 1: mostrarInventario(); break;
            case 2: agregarProducto(); break;
            case 3: modificarProducto(); break;
            case 4: eliminarProducto(); break;
            case 5: recibirProducto(); break;
        }

    } while (op != 6);  // si la opcion ingresada no esta en el menu solo repite el menu para nuevamente ingresar un numero valido
}

int main(){  // Main donde se ejecuta la funcion de cargar archivo y ejecutar funcion menu
    cargarArchivo();
    menu();
    return 0;
}
