#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>


void error_handling(char *message);

int main(int argc, char *argv[])
{
    int sock;
    struct sockaddr_in serv_addr;
    char message[100];
    int str_len, fd_num, fd_max;
    fd_set reads, cpy_reads;
    struct timeval timeout;

    if (argc != 3) {
        printf("Usage: %s <IP> <port>\n", argv[0]);
        exit(1);
    }

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        error_handling("socket() error");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(atoi(argv[2]));

    if (connect(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1)
        error_handling("connect() error!");

    printf("Connected to server.\n");

    FD_ZERO(&reads);
    FD_SET(0, &reads);      
    FD_SET(sock, &reads); 

    fd_max = sock;      

    do {
        cpy_reads = reads;
        timeout.tv_sec = 5;
        timeout.tv_usec = 0;

        fd_num = select(fd_max + 1, &cpy_reads, NULL, NULL, &timeout);

        if (fd_num == -1)
            error_handling("select() error");

        if (FD_ISSET(0, &cpy_reads)) {
            if (fgets(message, sizeof(message), stdin) != NULL) {
                if (strcmp(message, "quit\n") == 0 || strcmp(message, "quit\r\n") == 0) {
                    break;
                }
				write(sock, message, strlen(message));
            }
        }

        if (FD_ISSET(sock, &cpy_reads)) {
            str_len = read(sock, message, sizeof(message) - 1);
            if (str_len <= 0) { 
                printf("Server disconnected.\n");
                break;
            }
            message[str_len] = '\0';
            printf("[server]: %s", message);
        }
    }while(1);

    close(sock);
    return 0;
}

void error_handling(char *message) {
    fputs(message, stderr);
    fputc('\n', stderr);
    exit(1);
}
