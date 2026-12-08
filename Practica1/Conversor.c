#include <stdio.h> // Libreria para imprimir y leer en consola
#include <string.h> // Libreria para medir el largo de la palabra
#include <stdlib.h> // Libreria para generar numeros aleatorios
#include <time.h> // Libreria para usar el tiempo actual como semilla

// Simula la codificacion de un bit a una señal fisica (Voltaje)
void transmitir_bit_nrz(int bit) { // Firma exacta pedida en la practica
    if (bit == 1) { // Si el bit recibido es un 1
        printf("[+5V] "); // Imprime voltaje alto
    } else { // Si el bit recibido no es 1 (o sea es 0)
        printf("[-5V] "); // Imprime voltaje bajo
    } // Fin del if-else
} // Fin de la funcion de voltaje

int main() { // Funcion principal del programa
    char palabra[100]; // Arreglo para guardar la palabra que escribe el usuario
    char palabra_recibida[100]; // Arreglo para guardar la palabra ya alterada
    float probabilidad; // Variable para guardar la probabilidad de ruido
    int bits[8]; // Arreglo de 8 espacios para guardar los bits de una letra

    srand(time(NULL)); // Inicia los numeros aleatorios usando el reloj de la compu

    printf("SIMULADOR DE CAPA 1 (CAPA FISICA)\n"); // Titulo del programa
    printf("Introduce una palabra para transmitir: "); // Pide la palabra
    scanf("%s", palabra); // Lee la palabra ingresada sin espacios

    printf("Introduce la probabilidad de ruido en el canal (0.0 a 1.0): "); // Pide el ruido
    scanf("%f", &probabilidad); // Guarda el numero decimal de probabilidad

    printf("\n1. PROCESAMIENTO DE BITS Y VOLTAJES\n"); // Encabezado de la primera parte

    int largo = strlen(palabra); // Cuenta cuantas letras tiene la palabra

    for (int i = 0; i < largo; i++) { // Recorre la palabra letra por letra
        char letra = palabra[i]; // Toma la letra actual
        int numero_ascii = (int)letra; // Saca su valor numerico en la tabla ASCII

        printf("Caracter '%c' (ASCII %d):\n", letra, numero_ascii); // Muestra la letra y su ASCII

        int temp = numero_ascii; // Copia el numero ASCII para irlo dividiendo entre 2
        for (int j = 7; j >= 0; j--) { // Llena el arreglo de bits de derecha a izquierda
            bits[j] = temp % 2; // Guarda el residuo de dividir entre 2 (da 0 o 1)
            temp = temp / 2; // Divide el numero entre 2 para sacar el siguiente bit
        } // Fin del ciclo que convierte a binario

        printf("Bits originales: "); // Etiqueta para los bits limpios
        for (int j = 0; j < 8; j++) { // Recorre los 8 bits obtenidos
            printf("%d", bits[j]); // Imprime cada 0 o 1
        } // Fin de impresion de bits
        printf("\n"); // Salto de linea

        printf("Señal Fisica:    "); // Etiqueta para los voltajes
        for (int j = 0; j < 8; j++) { // Recorre otra vez los 8 bits
            transmitir_bit_nrz(bits[j]); // Llama a la funcion para imprimir +5V o -5V
        } // Fin de impresion de voltajes
        printf("\n"); // Salto de linea

        // --- Aqui empieza la simulacion del Bit-Flip ---
        int nuevo_ascii = 0; // Variable para calcular la nueva letra alterada
        int potencia = 128; // Valor posicional del primer bit (2^7 = 128)

        printf("Bits alterados:  "); // Etiqueta para mostrar si cambio algun bit
        for (int j = 0; j < 8; j++) { // Recorre los 8 bits para aplicarles ruido
            float dado = (float)rand() / RAND_MAX; // Saca un numero al azar entre 0.0 y 1.0

            if (dado < probabilidad) { // Si el numero al azar cae dentro de la probabilidad de ruido
                if (bits[j] == 0) { // Si el bit era 0
                    bits[j] = 1; // Lo voltea a 1
                } else { // Si el bit era 1
                    bits[j] = 0; // Lo voltea a 0
                } // Fin del volteo de bit
            } // Fin de la comprobacion de ruido

            printf("%d", bits[j]); // Imprime el bit ya sea igual o volteado
            nuevo_ascii = nuevo_ascii + (bits[j] * potencia); // Suma su valor para armar el nuevo ASCII
            potencia = potencia / 2; // Baja la potencia a la mitad (64, 32, 16, 8, 4, 2, 1)
        } // Fin del ciclo de ruido
        printf("\n"); // Salto de linea

        printf("Señal alterada:  "); // Etiqueta para la nueva señal con ruido
        for (int j = 0; j < 8; j++) { // Recorre los bits ya con ruido
            transmitir_bit_nrz(bits[j]); // Imprime los nuevos voltajes fisicos
        } // Fin de impresion de señal alterada
        printf("\n\n"); // Doble salto de linea para separar cada letra

        palabra_recibida[i] = (char)nuevo_ascii; // Convierte el nuevo ASCII a letra y la guarda
    } // Fin del recorrido de toda la palabra

    palabra_recibida[largo] = '\0'; // Pone el caracter nulo al final para cerrar la cadena

    printf("2. SIMULACION DE TRANSMISION CON RUIDO\n"); // Encabezado final
    printf("Texto recibido: %s\n", palabra_recibida); // Imprime como quedo la palabra al final
    printf("Transmision finalizada.\n"); // Mensaje de cierre

    return 0; // Termina el programa correctamente
} // Fin del main