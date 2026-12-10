CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

all: picoasm

picoasm: picoasm.cpp
	$(CXX) $(CXXFLAGS) picoasm.cpp -o picoasm

test: picoasm
	./picoasm --test

examples: picoasm
	./picoasm add.pasm
	./picoasm sum_loop.pasm
	./picoasm memory_or.pasm

clean:
	rm -f picoasm
