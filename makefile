OBJ:=$(patsubst %.c,%.o, $(wildcard *.c))
STEGANOGRAPHY.exe: $(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe