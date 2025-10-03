#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>

int main() {
    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in servaddr;
    int numero, respuesta;

    // Inicializar Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Error al inicializar Winsock. Código: %d\n", WSAGetLastError());
        return 1;
    }

    // Crear socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Error al crear socket. Código: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // Configurar servidor
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000); // mismo puerto que el servidor
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost

    // Conectar
    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error en la conexión\n");
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    printf("Conectado al servidor.\n");

    while (1) {
        printf("Ingresa un número entero (0 para salir): ");
        scanf("%d", &numero);

        // Enviar entero
        int net_numero = htonl(numero);
        send(sockfd, (char*)&net_numero, sizeof(net_numero), 0);

        if (numero == 0) {
            printf("Finalizando conexión...\n");
            break;
        }

        // Recibir respuesta
        int net_respuesta;
        recv(sockfd, (char*)&net_respuesta, sizeof(net_respuesta), 0);
        respuesta = ntohl(net_respuesta);

        printf("Respuesta del servidor: %d\n", respuesta);
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}