# Practice-EmbeddedLinux

임베디드 리눅스 과정을 들으면서 실습한 코드 모음입니다.
gcc/gdb/make 같은 개발 도구부터 시작해서 프로세스, IPC, 소켓 네트워크 프로그래밍,
그리고 MariaDB(LAMP) 연동.

> 개발 환경: Ubuntu (x86_64) + ARM 보드 (`arm-linux-gnueabihf-gcc` 크로스 컴파일)

## 디렉터리 구성

| 디렉터리 | 내용 | 주요 키워드 |
|---|---|---|
| [`01_gcc`](01_gcc) | 컴파일 과정, 파일 복사 프로그램 | `gcc -E/-S/-c`, `open/read/write`, `fopen/fread/fwrite` |
| [`02_gdb`](02_gdb) | 디버깅 실습 | `break`, `step`, `print`, `bt`, 코어 덤프 |
| [`03_make`](03_make) | 분할 컴파일과 Makefile | 패턴 규칙, 자동 변수 `$@ $<` |
| [`04_library`](04_library) | 정적/공유 라이브러리 만들기 | `ar`, `-fPIC`, `-shared`, `soname`, `LD_LIBRARY_PATH` |
| [`05_process`](05_process) | 프로세스 생성 | `fork`, `exec*`, `wait`, `envp` |
| [`06_ipc`](06_ipc) | 프로세스 간 통신 | `pipe`, `signal`, 메시지 큐, 공유 메모리 |
| [`07_tcpip`](07_tcpip) | TCP/IP 소켓 프로그래밍 | `socket/bind/listen/accept`, `select` |
| [`08_mariadb`](08_mariadb) | MariaDB + Apache + PHP 연동 | `mysqli`, 센서 데이터 표/그래프, Google Charts |

---

## 01_gcc — 컴파일 과정

```bash
gcc -E hello.c -o hello.i   # 전처리
gcc -S hello.i -o hello.s   # 컴파일 (어셈블리 생성)
gcc -c hello.s -o hello.o   # 어셈블 (오브젝트 파일)
gcc hello.o -o hello        # 링크

# ARM 보드용 크로스 컴파일
arm-linux-gnueabihf-gcc hello.c -o hello_arm
file hello_arm              # ELF 32-bit LSB ... ARM 확인
```

- `copy.c` : 시스템 콜(`open/read/write`) 버전 파일 복사. `read()` 반환값(양수/0/음수)에 따라 분기
- `fcopy.c` : 표준 입출력(`fopen/fread/fwrite`) 버전 파일 복사
- `hello_loop.c` : 무한루프를 돌려 `ps`, `kill`로 프로세스 확인

## 02_gdb — 디버깅

```bash
gcc -g bugprg.c -o bugprg
gdb ./bugprg
(gdb) break func
(gdb) run
(gdb) print *str
(gdb) bt

ulimit -c unlimited          # 코어 덤프 생성 허용
gdb ./bugprg core            # 죽은 위치 확인
```

## 03_make — Makefile

`hi.c` 한 파일을 `main.c / input.c / output.c`로 나누고 Makefile로 빌드합니다.

```bash
make        # input.o output.o main.o -> hi
make clean
```

## 04_library — 정적/공유 라이브러리

```bash
# 정적 라이브러리 (04_library/static)
gcc -c input.c output.c
ar rcs libmy.a input.o output.o
gcc main.c -L. -lmy -o hi

# 공유 라이브러리 (04_library/dynamic)
gcc -fPIC -c input.c output.c
gcc -shared -Wl,-soname,libmy.so.0 -o libmy.so.0.0.0 input.o output.o
ln -s libmy.so.0.0.0 libmy.so.0
ln -s libmy.so.0 libmy.so
gcc main.c -L. -lmy -o hi
export LD_LIBRARY_PATH=.
ldd ./hi                     # libmy.so.0 => ./libmy.so.0
```

## 05_process — 프로세스

- `fork_exec.c` : `fork()` 후 자식은 `execl("/bin/ls", ...)`, 부모는 `wait()`로 종료 상태 확인
- `env_arg.c` : `main(int argc, char *argv[], char *envp[])` 로 환경 변수 출력

## 06_ipc — 프로세스 간 통신

| 파일 | 방식 | 설명 |
|---|---|---|
| `pipe.c` | 익명 파이프 | 부모가 `fd[1]`에 쓰고 자식이 `fd[0]`에서 읽음 |
| `sigloop.c` | 시그널 | `SIGINT` 무시, `alarm(2)`로 주기적 `SIGALRM` |
| `messagequeue.c` / `msqrcv.c` | System V 메시지 큐 | key `1234`로 송신/수신, `ipcs -q`로 확인 |
| `sharedmemory.c` | System V 공유 메모리 | 자식이 쓴 문자열을 부모가 읽음 |

## 07_tcpip — 소켓 프로그래밍

### 직접 작성한 실습

| 디렉터리 | 내용 |
|---|---|
| `hello_socket` | 서버가 접속한 클라이언트에 문자열 한 번 전송 |
| `fgets_socket` | 키보드 입력을 서버/클라이언트가 주고받음 → `select()`로 stdin과 소켓을 동시에 감시하도록 개선 |
| `file_socket` | 파일을 읽어 소켓으로 전송, 서버는 받은 내용을 파일로 저장 |

```bash
cd 07_tcpip/fgets_socket
make
./hello_server 5000              # 터미널 1
./hello_client 127.0.0.1 5000    # 터미널 2
```

## 08_mariadb — MariaDB 연동

MariaDB `iotdb.sensor` 테이블에 쌓인 센서 데이터를 Apache + PHP 웹 페이지로 보여줍니다.

```bash
sudo apt-get install mariadb-server apache2 php libapache2-mod-php php-mysql
sudo cp 08_mariadb/html/* /var/www/html/
```

- `phpinfo.php` : Apache + PHP 설치 확인용
- `sensorTable.php` : sensor 테이블을 HTML 표로 출력 (30초마다 새로고침)
- `sensorGraph.php` : Google Charts LineChart로 조도/온도/습도 그래프 출력
- `index.html` : frameset으로 표와 그래프를 한 화면에 배치

> DB 계정과 IP 주소는 실습 환경 기준이므로 자신의 환경에 맞게 바꿔서 사용하세요.
