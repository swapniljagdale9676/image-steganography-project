OBJ:= $(patsubst %.c, %.o, $(wildcard *.c))
Stegano.exe:$(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe