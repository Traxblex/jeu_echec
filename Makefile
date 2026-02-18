CC = gcc
CFLAGS = -std=c11 -O2
OBJ = main.o game.o ai.o save.o

all: jeu_echec

jeu_echec: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

main.o: main.c game.h
	$(CC) $(CFLAGS) -c main.c

game.o: game.c game.h
	$(CC) $(CFLAGS) -c game.c

ai.o: ai.c game.h
	$(CC) $(CFLAGS) -c ai.c

save.o: save.c game.h
	$(CC) $(CFLAGS) -c save.c

clean:
	rm -f $(OBJ) jeu_echec
