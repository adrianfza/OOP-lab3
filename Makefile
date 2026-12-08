CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Isrc
SRCS = $(wildcard src/*.cpp)
TARGET = station.exe

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.log
