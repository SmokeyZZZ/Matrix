CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = progetto_matrici

all: $(TARGET)

$(TARGET): matrix.o main.o
	$(CC) $(CFLAGS) -o $(TARGET) matrix.o main.o


main.o: matrix.h main.c
	$(CC) $(CFLAGS) -c main.c


matrix.o: matrix.c matrix.h
	$(CC) $(CFLAGS) -c matrix.c

clean:
	rm -f *.o $(TARGET)