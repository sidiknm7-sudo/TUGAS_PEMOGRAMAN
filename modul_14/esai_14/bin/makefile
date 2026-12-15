CXX := g++

CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude

TARGET := bin/perpustakaan

OBJS := src/main.o src/buku.o src/fileio.o

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $^ -o $@

src/%.o: src/%.cpp include/buku.h include/fileio.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean