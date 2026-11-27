#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include <sys/select.h>
#include <sys/time.h>


void error_handling(char* message);

int main(int argc, char * argv[])
{
	int serv_sock;
	int clnt_sock;
	int str_len;

	struct sockaddr_in serv_addr;
	struct sockaddr_in clnt_addr;
	socklen_t clnt_addr_size;

	char message[30]; 
	int str_mes;
	fd_set reads, cpy_reads;
	struct timeval timeout;
	int fd_max, fd_num;

	if (argc != 2) {
			printf("Usage: %s <port>\n", argv[0]);
			exit(1);
	}

	serv_sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (serv_sock < 0)
			error_handling("socket() error");

	memset(&serv_addr, 0, sizeof(serv_addr)); // 구조체 초기화

	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_addr.sin_port = htons(atoi(argv[1]));

	if(bind(serv_sock, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) == -1)
			error_handling("bind() error");

	if (listen(serv_sock, 5) < 0)
			error_handling("listen() error");

	clnt_addr_size = sizeof(clnt_addr);
	clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_size);

	if(clnt_sock < 0)
			error_handling("accept() error");
	
//	write(clnt_sock, message, sizeof(message));
//	write(clnt_sock, message, strlen(message));
//	str_mes = read(clnt_sock, message, strlen(message));

	printf("클라이언트 접속(%s)\n", inet_ntoa(clnt_addr.sin_addr));

	FD_ZERO(&reads);
	FD_SET(0, &reads);
	FD_SET(clnt_sock, &reads);
	fd_max = clnt_sock;


	while (1) {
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
				write(clnt_sock, message, strlen(message));
			}
		}

		if (FD_ISSET(clnt_sock, &cpy_reads)) {
			str_len = read(clnt_sock, message, sizeof(message) - 1);
			if (str_len <= 0) { 
				perror("클라이언트 연결 종료\n");
				break;
			}
			message[str_len] = '\0';
			printf("[Client]: %s", message);
		}
	}	
	close(clnt_sock);
	printf("클라이언트 종료(%s)\n", inet_ntoa(clnt_addr.sin_addr));

//	fputs("클라이언트 종료", stdout);
	fputc('\n', stdout);

	
	close(serv_sock);

	return 0;

}

void error_handling(char *message) {
		fputs(message, stderr);
		fputc('\n', stderr);
		exit(2);
}


