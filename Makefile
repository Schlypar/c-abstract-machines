valgrind: compile
	valgrind --leak-check=full ./build/main

run: compile
	./build/main

compile: build_dir
	cc main.c arena.c list.c turing/rule.c turing/tape.c turing/machine.c -Wall -Wextra -g -o build/main

build_dir:
	mkdir -p build

clean:
	rm -r build/*
