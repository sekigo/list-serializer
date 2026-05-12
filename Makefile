CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

all: list_serializer

list_serializer: main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f list_serializer outlet.out

.PHONY: all clean
