CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o counter.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp counter.h
	$(CXX) $(CXXFLAGS) -c main.cpp

counter.o: counter.cpp counter.h
	$(CXX) $(CXXFLAGS) -c counter.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
