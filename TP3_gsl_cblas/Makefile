# ----------------------------------------------------
# ---            SECTION MODIFIABLE                ---
# ----------------------------------------------------
# ajouter ici les fichiers de la compilation separee:
SRC = main.c alloc.c disp.c myblas.c

# choisir le nom du fichier executable:
EXE = a.out

# choisir le compilateur et les options de compilation:
CC = gcc
#CFLAGS = -Wall -ansi -pedantic            # :configuration 1
#CFLAGS = -Wall -ansi -pedantic -D_CBLAS_  # :configuration 2
CFLAGS = -Wall -ansi -pedantic -O3        # :configuration 3

LFLAGS = -lm
REP_LIBGSL = /usr/local/lib

# ----------------------------------------------------
# ---     SECTION QU'IL NE FAUT PAS MODIFIER       ---
# ----------------------------------------------------
OBJ = $(SRC:.c=.o)
HEA = $(wildcard *.h)

all: $(OBJ)
	$(CC) $(OBJ) $(REP_LIBGSL)/libgslcblas.a -o $(EXE) $(LFLAGS)

%.o: %.c $(HEA)
	$(CC) -c $< -o $@ $(CFLAGS)

clean:
	rm -f ./*.o ./$(EXE)