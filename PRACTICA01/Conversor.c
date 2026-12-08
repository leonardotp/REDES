// Librerías para poder immprimir en la consola, medir los strings, 
// generar números random y para usar el tiempo de la lap como base 
#include <stdio.h> 
#include <string.h> 
#include <stdlib.h> 
#include <time.h> 

// Sección para la simulación del voltaje.
// Si es 1 imprime alto, si es 0 imprime bajo
// (Aquí usé 5V porque los 5 son el estándar clásico 
// como RS-232/RS-422 para representar señales polares en Capa 1.)
void transmitir_bit_nrz(int bit) { 
    if (bit == 1) { 
        printf("[+5V] "); 
    } else { 
        printf("[-5V] "); 
    } 
} 


// Programa central
// Usé arreglos de 100 para que no pase nada de desbordamientos y bits[8] porque cada 
// cada ASCII ocupa 1 byte = 8 bits.
int main() {
    char palabra[100]; 
    char palabra_recibida[100]; 
    float probabilidad; 
    int bits[8]; 
    srand(time(NULL)); 

    // Nombre del programa y pedimos una palabra para leerla ya sin espacios
    printf("======SIMULADOR DE CAPA 1======  \n"); 
    printf("Introduce una palabra: "); 
    scanf("%s", palabra); 

    // Pedimos el rango para el ruido y lo guardamos en decimal
    printf("Introduce la probabilidad de ruido en el canal (0.0 a 1.0): ");
    scanf("%f", &probabilidad);

    // Aquí empieza la primera parte
    printf("\n========================================================\n"); 
    printf("\n1. PRIMERA PARTE: BITS Y VOLTAJE \n"); 

    // Contamos el largo de las palabas
    // Con un for la recorremos y sacamos su valor para la tabla ASCII
    // para despues imprimirla con su valor
    int largo = strlen(palabra); 
    for (int i = 0; i < largo; i++) { 
        char letra = palabra[i]; 
        int numero_ascii = (int)letra; 
        printf("Caracter '%c' (ASCII %d):\n", letra, numero_ascii); 

        // Luego se copia ese número ascii para irlo rompiendo en 2 poco a poco
        int temp = numero_ascii; 
        for (int j = 7; j >= 0; j--) { 
            bits[j] = temp % 2; 
            temp = temp / 2;
        }

        // Imprimimos la etiqueta y recorremos el arreglo con un for
        // para mostrar los 8 bits limpios de izquierda a derecha antes del ruido
        printf("Bits originales: "); 
        for (int j = 0; j < 8; j++) { 
            printf("%d", bits[j]); 
        } 
        printf("\n"); 

        // Imprimimos la etiqueta y recorremos los 8 bits con un for
        // llamando a nuestra función para convertir cada 0 o 1 a voltaje 
        printf("Señal Fisica:    "); 
        for (int j = 0; j < 8; j++) { 
            transmitir_bit_nrz(bits[j]); 
        } 
        printf("\n");

        // SIMULACIÓN DE BIT-FLIP
        // agregamos una variable para calcular la letra que cambia y
        // empezamos la potencia en 128 porque es el valor del primer bit (2^7)
        // para irlo dividiendo entre 2
        int nuevo_ascii = 0; 
        int potencia = 128; 

        // La etiqueta para mostrar que bit cambia, se recorre con el for para ir poniendo
        // el ruido que nos dieron y usa la función random para sacar un número entre 0.0 y 1.0
        // si el número aleatorio cae dentro el ruido entonces cambia su estado
        printf("Bits alterados:  "); 
        for (int j = 0; j < 8; j++) { 
            float dado = (float)rand() / RAND_MAX; 

            if (dado < probabilidad) { 
                if (bits[j] == 0) { 
                    bits[j] = 1; 
                } else { 
                    bits[j] = 0; 
                } 
            } 

            // Se muestra el bit (no importa si cambió o no) y lo sumo para el nuevo ascii
            printf("%d", bits[j]); 
            nuevo_ascii = nuevo_ascii + (bits[j] * potencia); 
            potencia = potencia / 2; 
        } 
        printf("\n");

        // Imprimimos la etiqueta y recorremos los 8 bits ya alterados por el ruido
        // para convertirlos de nuevo a voltaje (-5V o +5V), y finalmente guardamos
        // el nuevo número ASCII convertido a letra dentro del arreglo de salida
        printf("Señal alterada:  "); 
        for (int j = 0; j < 8; j++) { 
            transmitir_bit_nrz(bits[j]); 
        } 
        printf("\n\n"); 

        palabra_recibida[i] = (char)nuevo_ascii; 
    }

    // cerramos la cadena
    palabra_recibida[largo] = '\0'; 

    // Entrega en donde imprimimos como quedó ya todo al final
    printf("TRANSMICIÓN CON RUIDO\n"); 
    printf("Palabra recibido: %s\n", palabra_recibida); 

    // cerramos ya todo el programa
    return 0; 
}
