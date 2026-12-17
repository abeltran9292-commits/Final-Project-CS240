CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

all: picoasm

picoasm: picoasm.cpp
	$(CXX) $(CXXFLAGS) picoasm.cpp -o picoasm

test: picoasm
	./picoasm --test

examples: picoasm
	printf "5\n" | ./picoasm factorial.pasm
	printf "10\n" | ./picoasm fibonacci.pasm

clean:
	rm -f picoasm
