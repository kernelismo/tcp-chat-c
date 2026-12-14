#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT_SERVER 8080

int main() {
    // ----------- criando o socket
    int sockfd, clientfd;
    struct sockaddr_in serverAddr;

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

    // ----------- fixando o FD ao endereço do serverAddr (Familia, IP e Porta)
    if (bind(sockfd, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) == -1) {
        perror("[SERVER] Bind error");
        return 1;
    }

    printf("[SERVER] Bind successful on port %d!\n", PORT_SERVER);

    // ----------- prepara o servidor para receber tentativas de conexões
    if (listen(sockfd, 5) < 0) {
        perror("[SERVER] Listen error");
        return 1;
    }

    printf("[SERVER] Listening on port %d\n", PORT_SERVER);

    // ----------- aceita as conexoes externas
    clientfd = accept(sockfd, NULL, NULL);

    if (clientfd < 0) {
        perror("[SERVER] Accept error");
        return 1;
    }

    printf("[SERVER] Client connected!\n");

    close(clientfd);
    close(sockfd);
    return 0;
}