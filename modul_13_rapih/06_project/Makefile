CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o stats.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp stats.h
	$(CXX) $(CXXFLAGS) -c main.cpp

stats.o: stats.cpp stats.h
	$(CXX) $(CXXFLAGS) -c stats.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
