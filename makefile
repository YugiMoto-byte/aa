CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iinclude $(shell pkg-config --cflags sdl3 sdl3-ttf)
LDFLAGS = $(shell pkg-config --libs sdl3 sdl3-ttf sdl3-mixer)

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)
TARGET = game

all: build $(TARGET)

build:
	mkdir -p build

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

build/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)

.PHONY: all clean