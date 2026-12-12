CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o geometri.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp geometri.h
	$(CXX) $(CXXFLAGS) -c main.cpp

geometri.o: geometri.cpp geometri.h
	$(CXX) $(CXXFLAGS) -c geometri.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
