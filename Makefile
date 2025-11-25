# Makefile for Lab13

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = Lab13
SRC = AliviaHanes_Lab13.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
