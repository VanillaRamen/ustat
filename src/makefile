.default: ustat

ustat: main.c
	gcc -o ustat \
		main.c \
		-Wall -Wextra -Wconversion

run: ustat
	./ustat

clean:
	rm -i ustat
