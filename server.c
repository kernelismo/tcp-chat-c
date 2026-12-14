#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT_SERVER 8080
#define TAM_BUFFER 1024

int main() {
    // ----------- socket() criando o socket
    int sockfd, clientfd;
    struct sockaddr_in serverAddr;

    char msg[TAM_BUFFER];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("[SERVER] Socket error");
        return 1;
    }
    
    printf("[SERVER] Socket created successfully!\n");

    //  ----------- definindo IP e Porta do servidor
    memset(&serverAddr, 0, sizeof(serverAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT_SERVER);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // ----------- bind() fixando o FD ao endereço do serverAddr (Familia, IP e Porta)
    if (bind(sockfd, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0) {
        perror("[SERVER] Bind error");
        close(sockfd);
        return 1;
    }

    printf("[SERVER] Bind successful on port %d!\n", PORT_SERVER);

    // ----------- listen() prepara o servidor para receber tentativas de conexões
    if (listen(sockfd, 5) < 0) {
        perror("[SERVER] Listen error");
        close(sockfd);
        return 1;
    }

    printf("[SERVER] Listening on port %d\n", PORT_SERVER);

    // ----------- accept() aceita as conexoes externas
    clientfd = accept(sockfd, NULL, NULL);

    if (clientfd < 0) {
        perror("[SERVER] Accept error");
        close(sockfd);
        return 1;
    }

    printf("[SERVER] Client connected!\n");

    // ----------- recv() esperar dados do cliente antes de fechar a conexão
    int bytes_rec = recv(clientfd, msg, sizeof(msg) - 1, 0);

    if (bytes_rec < 0) {
        perror("[SERVER] Recv error");
        close(clientfd);
        close(sockfd);
        return 1;
    } else if (bytes_rec == 0) {
        printf("[SERVER] Connection closed!\n");
        close(clientfd);
        close(sockfd);
        return 0;
    } else {
        int n = bytes_rec;
        msg[n] = '\0';
        printf("[SERVER] - Message received: %s\n", msg);
    }

    close(clientfd);
    close(sockfd);
    return 0;
}