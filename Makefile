#Pour compiler : make clean; make
#Pour executer : ./jeu

CC = clang

CFLAGS = -Wall -Wextra -DPLATFORM_DESKTOP $(shell pkg-config --cflags raylib)

LIBS = $(shell pkg-config --libs raylib)

SRC = main.c affichage.c artistes.c fft.c paroles.c

OBJ = $(SRC:.c=.o)

EXEC = jeu

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

re: clean all

.PHONY: all clean re
