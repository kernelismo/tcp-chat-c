# TCP Chat in C

Chat TCP em C puro usando sockets POSIX, desenvolvido para estudar redes e programação de sistemas.

## Funcionalidades
- Servidor com `socket`, `bind`, `listen` e `accept`.
- Cliente com `connect`.
- Troca de mensagens contínua via `send` e `recv`.
- Comando `/sair` para encerrar a conexão.

## Como compilar e rodar
```bash
gcc -Wall -Wextra server.c -o server (Rode o servidor em um terminal: ./server)
gcc -Wall -Wextra client.c -o client (Rode o cliente em outro: ./client)
