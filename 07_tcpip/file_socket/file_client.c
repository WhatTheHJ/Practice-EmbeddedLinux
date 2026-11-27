#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#include <unistd.h> 
#include <fcntl.h>


void error_handling(char *message);

int main(int argc, char* argv[])
{
	int sock;
	struct sockaddr_in serv_addr;
	char message[100];

	int str_len, in, n;
	
	if(argc!=4){
		printf("Usage : %s <IP> <port> <send_file>\n", argv[0]);
		exit(1);
	}

//-------------------파일

	printf("읽을 파일: %s\n", argv[3]);

	if ((in = open(argv[3], O_RDONLY)) < 0) {
		perror(argv[3]);
		error_handling("-------file read error!");
	}
	
	sock = socket(PF_INET, SOCK_STREAM, 0);
	
	if(sock == -1)
		error_handling("socket() error");
		
	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family=AF_INET;
	serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
	serv_addr.sin_port=htons(atoi(argv[2]));
			
	if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))==-1) 
		error_handling("connect() error!");
	
	do {
		str_len = read(in, message, sizeof(message));
	//  printf("%d", str_len);
	//	printf("읽은 내용: %.*s\n", str_len, message);
	//	printf("%ld\n",sizeof(message));
	
		if(str_len > 0)
			 write(sock, message, str_len);
		else if(str_len ==0){
			fputs("Done.~~.\n",stdout);
			break;
		} else {
			perror("read()");
			break;
		}

//	read(socket, n, sizeof(n)-1);
//	write(socket, n, sizeof(n)-1);

//	printf("read : %s \n", str_len);  
	
	}while (1);
    
	close(sock);
	close(in);

	return 0;
}

void error_handling(char *message)
{
	fputs(message, stderr);
	fputc('\n', stderr);
	exit(1);
}
