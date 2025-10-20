CC = gcc
CRFLAGS = -Wall -Wextra -Iinclude
SRC = src/main.c src/ilhaDeLixo.c 
OBJ = main.o ilhaDeLixo.o 
EXEC = IlhaDeLixo

$(EXEC): $(OBJ)
	$(CC) $(CRFLAGS) -o $(EXEC) $(OBJ)

main.o: src/main.c include/ilhaDeLixo.h
	$(CC) $(CRFLAGS) -c src/main.c -o main.o 

ilhaDeLixo.o: src/ilhaDeLixo.c include/ilhaDeLixo.h
	$(CC) $(CRFLAGS) -c src/ilhaDeLixo.c -o ilhaDeLixo.o 

clean:
	rm -f $(OBJ) $(EXEC)