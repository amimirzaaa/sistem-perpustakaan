CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Ilib
SRC      = $(wildcard src/*.cpp)
OBJ      = $(SRC:src/%.cpp=build/%.o)

.PHONY: all deps run clean

all: server

# Unduh library header-only ke folder lib/ (sekali saja)
deps:
	mkdir -p lib
	curl -L -o lib/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
	curl -L -o lib/json.hpp https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp

server: $(OBJ)
	$(CXX) $(OBJ) -o server -pthread

build/%.o: src/%.cpp src/model.h src/handlers.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: server
	./server

clean:
	rm -rf build server
