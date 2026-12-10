// Librerías para imprimir en pantalla, manejar los textos,
// pausar y usar las funciones de red que necesitamos como en el otro archivo
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pcap.h>

// Función que se activa cuando llega una trama a la tarjeta de red
void procesar_trama(u_char *args, const struct pcap_pkthdr *header, const u_char *paquete) {
    // Este primer if es para verificar que el paquete tenga al menos el encabezado 
    // que se checa verificando el tamaño mínimo de 14
    if (header->len < 14) {
        return;
    }

    // Con un segundo if checamos el paquete 12 y 13 para verificar si es la etiqueta que puse antes,
    // si no es la que esperabamos no salimos de la función
    if (paquete[12] != 0x88 || paquete[13] != 0xB5) {
        return;
    }

    // Si si cumpe con el mínimo de caracteres y es una trama nuestra (checando lo de las etiquetas)
    // entonces se dispara un mensaje de confirmación y ponemos un tiempo de espera de 3 segundos 
    printf("\n========== Trama validad y recibida ==========\n");
    printf("Procesando en 3..2...\n");
    sleep(3); 

    // Se imprime la mac que venía en los paquetes del 6 al 11
    printf("MAC emisora:  %02X:%02X:%02X:%02X:%02X:%02X\n",
           paquete[6], paquete[7], paquete[8], paquete[9], paquete[10], paquete[11]);

    // Mencionamos para donde va
    printf("MAC receptora: %02X:%02X:%02X:%02X:%02X:%02X",
           paquete[0], paquete[1], paquete[2], paquete[3], paquete[4], paquete[5]);
    
    // bytes de la MAC receptora, también puse la etiqueta 
    // de que es un Broadcast ahí mismo
    if (paquete[0] == 0xFF && paquete[1] == 0xFF && paquete[2] == 0xFF &&
        paquete[3] == 0xFF && paquete[4] == 0xFF && paquete[5] == 0xFF) {
        printf(" Broadcast");
    }
    printf("\n");

    // imprimimos la etiqueta de antes 
    printf("EtherType:   0x%02X%02X \n", paquete[12], paquete[13]);

    // A toda la trama le quitamos los 14 bytes de la cabecera para saber el tamaño del mensaje
    // El arreglo es de 1501 para que quepan los 1500 bytes máximos del payload más el cierre '\0'.
    int tamano_payload = header->len - 14;
    char mensaje_recibido[1501]; 

    // Si hay datos válidos, copiamos el mensaje desde la 14 y lo cerramos con '\0' para imprimirlo presentable
    if (tamano_payload > 0 && tamano_payload <= 1500) {
        memcpy(mensaje_recibido, &paquete[14], tamano_payload);
        mensaje_recibido[tamano_payload] = '\0'; 
        printf("Mensaje:     %s\n", mensaje_recibido);
    } else {
        printf("Mensaje:       \n");
    }

    printf(" ========== Fin del programa ========== \n\n");
}         

// Programa central
// igual, mi tarjeta, el bufer para errores y la conexión con la tarjeta
int main() {
    char interfaz[] = "wlp0s20f3";
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;

    // Activamos la tarjeta en modo activo y promiscuo 
    handle = pcap_open_live(interfaz, 1518, 1, 1000, errbuf);
    if (handle == NULL) {
        printf("Error al iniciar la interfaz %s: %s\n", interfaz, errbuf);
        return 1;
    }

    printf("Tarjeta activa %s esperando recibir tramas ...\n", interfaz);

    // Se inicia el ciclo de escucha y cada paquete activa procesar_trama
    pcap_loop(handle, -1, procesar_trama, NULL);

    // Cierre de la interfaz
    pcap_close(handle);
    return 0;
}