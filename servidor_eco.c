/*
 * Servidor de Eco en C para Windows (Winsock2)
 * Autor: Miguel Uribe
 * Compilar: gcc servidor_eco.c -o servidor_eco.exe -lws2_32
 * Ejecutar: servidor_eco.exe <puerto>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define MAXLINE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <puerto>\n", argv[0]);
        exit(1);
    }

    int puerto = atoi(argv[1]);
    WSADATA wsa;
    SOCKET sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int len;
    char buffer[MAXLINE];

    // Inicializar Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("Error en WSAStartup. Código: %d\n", WSAGetLastError());
        return 1;
    }

    // Crear socket TCP
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Error al crear socket. Código: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // Configurar dirección del servidor
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(puerto);

    // Enlazar socket
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == SOCKET_ERROR) {
        printf("Error en bind. Código: %d\n", WSAGetLastError());
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    // Escuchar
    if (listen(sockfd, 5) == SOCKET_ERROR) {
        printf("Error en listen. Código: %d\n", WSAGetLastError());
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    printf("Servidor de Eco escuchando en el puerto %d...\n", puerto);

    while (1) {
        len = sizeof(cliaddr);
        connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &len);
        if (connfd == INVALID_SOCKET) {
            printf("Error en accept. Código: %d\n", WSAGetLastError());
            continue;
        }

        printf("Cliente conectado.\n");

        int n;
        while ((n = recv(connfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
            buffer[n] = '\0';
            printf("Cliente dijo: %s\n", buffer);

            // Enviar eco
            send(connfd, buffer, n, 0);
        }

        printf("Cliente desconectado.\n");
        closesocket(connfd);
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}