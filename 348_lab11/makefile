CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC = src/main.cpp src/matrix.cpp
TARGET = lab11

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -Iinclude $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
