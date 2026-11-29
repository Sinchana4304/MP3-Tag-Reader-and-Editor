CC = gcc
CFLAGS = -Wall -Wextra
OBJ = main.o help.o common.o viewmp3.o editmp3.o

a.out: $(OBJ)
	$(CC) $(CFLAGS) -o a.out $(OBJ)

%.o: %.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) a.out