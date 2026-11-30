CXX      = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -g

assemble: assemble.cpp
	$(CXX) $(CXXFLAGS) assemble.cpp -o assemble

run: assemble
	./assemble

clean:
	rm -f assemble