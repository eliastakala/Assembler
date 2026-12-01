clean:
	rm -f assemble

compile:
	g++ -std=c++20 -Wall -Wextra -g assemble.cpp -o assemble

run:
	./assemble Prog.asm

e2e: compile run