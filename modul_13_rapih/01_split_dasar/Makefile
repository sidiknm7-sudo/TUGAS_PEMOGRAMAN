CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o matematika.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp matematika.h
	$(CXX) $(CXXFLAGS) -c main.cpp

matematika.o: matematika.cpp matematika.h
	$(CXX) $(CXXFLAGS) -c matematika.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
