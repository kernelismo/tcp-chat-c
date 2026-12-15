#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>

#define TAM_BUFFER 1024

int main() {
    int sockfd;
    struct sockaddr_in serverAddr;

    char msg[TAM_BUFFER];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("[CLIENT] Socket error");
        return 1;
    }
    
    printf("[CLIENT] Socket created successfully!\n");

    memset(&serverAddr, 0, sizeof(serverAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    // ----------- connect() tenta fazer a conexão ao IP do servidor
    int connectfd = connect(sockfd, (struct sockaddr *) &serverAddr, sizeof(serverAddr));

    if (connectfd < 0) {
        perror("[CLIENT] Connect error");
        close(sockfd);
        return 1;
    }

    printf("[CLIENT] Connected to server!\n");

    // ----------- send() permite o envio de mensagem para o servidor
    while (1) {
        printf("[CLIENT] - Type your message: ");
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = '\0';

        if (strcmp(msg, "/sair") == 0) {
            break;
        }

        size_t tam_msg_send = strlen(msg);

        ssize_t bytes_send = send(sockfd, msg, tam_msg_send, 0);

        if (bytes_send < 0) {
            perror("[CLIENT] Send error");
            close(sockfd);
            return 1;
        } else {
            if (bytes_send == (ssize_t)tam_msg_send) {
                printf("[CLIENT] Message sent! All data has been sent!\n");
            } else {
                printf("[CLIENT] Message sent! Not all data was sent!\n");
            }
        }
    }
    
    close(sockfd);
    return 0;
}