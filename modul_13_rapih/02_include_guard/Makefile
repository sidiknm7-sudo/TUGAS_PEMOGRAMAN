CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o util.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp util.h
	$(CXX) $(CXXFLAGS) -c main.cpp

util.o: util.cpp util.h
	$(CXX) $(CXXFLAGS) -c util.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
