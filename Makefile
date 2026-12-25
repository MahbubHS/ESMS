CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -Iinclude
TARGET := esms
SOURCES := $(wildcard src/*.cpp)

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all run clean
