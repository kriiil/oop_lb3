CXX = g++
CXXFLAGS = -std=c++17 -Wall


SRCS = $(wildcard *.cpp)
OBJS = $(SRCS:.cpp=.o)
TARGET = game.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q *.o *.exe