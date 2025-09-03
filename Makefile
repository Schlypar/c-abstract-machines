run: compile
	./build/main

compile: build_dir
	cc main.c arena.c list.c turing/tape.c -Wall -Wextra -g -o build/main

build_dir:
	mkdir -p build

clean:
	rm -r build/*
