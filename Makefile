CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra

all: tp3

tp3: tp3.cpp
	$(CXX) $(CXXFLAGS) tp3.cpp -o tp3

clean:
	rm -f tp3 tp3.exe
