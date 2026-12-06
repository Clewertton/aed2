CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -pedantic -O2
SRC     = src/data.c src/fila.c src/entrada.c tests/testes.c src/main.c

all: fila

fila: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o fila

teste: fila
	./fila --teste

clean:
	rm -f fila fila.exe

.PHONY: all teste clean
