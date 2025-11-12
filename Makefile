CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

TARGET = lab11
OBJS = main.o Matrix.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Matrix.o: Matrix.cpp Matrix.h
	$(CXX) $(CXXFLAGS) -c Matrix.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean