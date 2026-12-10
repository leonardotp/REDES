// Librerías para imprimir en pantalla, medir textos
// y usar las funciones de red que necesitamos s
#include <stdio.h>
#include <string.h>
#include <pcap.h>

// Programa central
// Para el arreglo lo puse con 1514 bytes porque según estuve investigando es 
// el tamaño máximo estándar de una trama Ethernet, que serían los 
// 14 bytes de cabecera y los otros 1500 bytes son para que no haya desbordamientos.
int main() {
    // Mi tarjeta de red 
    char interfaz[] = "wlp0s20f3";
    
    // Bufer para guardar los mensajes de error
    char errbuf[PCAP_ERRBUF_SIZE]; 
    
    // Conexióon con la tarjeta de red
    pcap_t *handle; 

    // Inicio de la interfaz en modo promiscuo a 1000ms de espera
    // y mensaje al usuario por si no se pudo conectar con la interfaz 
    handle = pcap_open_live(interfaz, 1518, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("No fue posible iniciar la interfaz %s: %s\n", interfaz, errbuf);
        return 1;
    }

    // Armado de la trama de ethernet parte por parte 
    unsigned char trama[1514];
    memset(trama, 0, sizeof(trama));

    // cabecera del etherbet 
    // Los primeros 6 van con 0xFF para que cualquier dispositivo en la red lo escuche
    trama[0] = 0xFF;
    trama[1] = 0xFF;
    trama[2] = 0xFF;
    trama[3] = 0xFF;
    trama[4] = 0xFF;
    trama[5] = 0xFF;
    // los siguientes 6 si ya llevan la MAC de la compu
    trama[6]  = 0x36;
    trama[7]  = 0xD8;
    trama[8]  = 0x7B;
    trama[9]  = 0xEF;
    trama[10] = 0x8C;
    trama[11] = 0xD4;
    // Los siguientes dos solo sirven como etiqueta 
    // para que el receptor sepa que esta es la trama que está esperando
    trama[12] = 0x88;
    trama[13] = 0xB5;



    // Parte del payload
    // Mensaje que venía en el PDF
    char mensaje[] = "Hola Redes2027-1";
    int largo_mensaje = strlen(mensaje);

    // Configuración para que el texto vaya despuesito del encabezado
    memcpy(&trama[14], mensaje, largo_mensaje);

    // Sacamos el tamaño de la trama
    int tamano_trama = 14 + largo_mensaje;

    // Se inyecta y manda el mensaje por la tarjeta 
    if (pcap_sendpacket(handle, trama, tamano_trama) != 0) {
        printf("No se pudo enviar el paquete %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return 1;
    }

    // Confirmación como la del PDF
    printf("El Mensaje enviado es: %s en %s.\n", mensaje, interfaz);

    // Se cierra la interfaz
    pcap_close(handle);
    return 0;
}