CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
TARGET   := app
OBJS     := main.o mahasiswa.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

main.o: main.cpp mahasiswa.h
	$(CXX) $(CXXFLAGS) -c main.cpp

mahasiswa.o: mahasiswa.cpp mahasiswa.h
	$(CXX) $(CXXFLAGS) -c mahasiswa.cpp

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

.PHONY: all clean
