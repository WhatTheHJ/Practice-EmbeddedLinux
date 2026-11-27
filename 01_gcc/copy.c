#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

int main(int argc, char *argv[])
{
		int n, in, out;
		char buf[1024];

#if 0
		for(int i =0; i<argc; i++)
		{
			printf("argv[%d]: %s(%p)\n", i, argv[i], argv[i]);
			for(int j=0;j<strlen(argv[i]); j++)
					printf("argv[%d][%d]: %c(%p)\n", i, j, argv[i][j],&argv[i][j]);
		}
#endif

		if (argc <3) {
			//	write(2, "Usage : copy file1 file2\n", 25);
			//	fputs("Usage : copy file1 file2\n", stderr);
				printf("Usage : %s file1 file2\n", argv[0]);
				return 1;
		}

		if ((in = open(argv[1], O_RDONLY)) < 0) {
				perror(argv[1]);
				return 2;
		}

		if ((out = open(argv[2], O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP)) < 0) {
				perror(argv[2]);
				return 3;
		}

//		while ((n = read(in, buf, sizeof(buf))) > 0)
//				write(out, buf, n);

		do {
			n = read(in, buf, sizeof(buf));
			printf("n: %d\n", n); // 읽은 바이트 수
			if(n > 0) 
				write(out, buf, n);
		
			else if(n == 0)
			{
				fputs("Done", stdout);
				break;
			}
			else	// n < 0 일때
			{
				perror("read()");
				break;
			}
		} while(1);

		close(out);
		close(in);

		return 0;

}
