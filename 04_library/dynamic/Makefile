CC:= gcc

OBJECT = input.o output.o main.o
TARGET = hi
$(TARGET): $(OBJECT)
#hi: input.o output.o hi.o
	$(CC) -o $@ $(OBJECT)

%.o: %.c
#input.o:input.c
	$(CC) -c -o $@ $<
#gcc -c -o input.o input.c

clean:
	rm -f *.o $(TARGET)
