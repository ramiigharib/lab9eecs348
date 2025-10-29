# EECS 348 Lab 9 Makefile
# Compiles MatrixLab.cpp using g++

CXX = g++
CXXFLAGS = -Wall -std=c++11
TARGET = MatrixLab
SRC = MatrixLab.cpp
all: $(TARGET)
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
