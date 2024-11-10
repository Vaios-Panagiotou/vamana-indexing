#CPP compiler we use
CXX = g++

CXXFLAGS = -Wall -std=c++17 -O3 -march=native -fopenmp -Iinclude

# Output filename after compilation 
TARGET = main

# Source files
SRC = src/main.cpp \
	src/GreedySearch.cpp \
	src/Functions.cpp \
	src/RobustPrune.cpp \
	src/medoid.cpp \
	src/vamana.cpp 

# Test file
TEST_SRC = src/test.cpp

# Main target
all: $(TARGET)

# Build main executable
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Run main executable
run: $(TARGET)
	./$(TARGET)
	
valgrind: $(TARGET)
	valgrind ./$(TARGET)

# Build test executable, including all necessary source files
test: $(TEST_SRC) $(filter-out src/main.cpp, $(SRC))
	$(CXX) $(CXXFLAGS) -o test $(TEST_SRC) $(filter-out src/main.cpp, $(SRC))
	valgrind ./test

# Clean up executables
clean:
	rm -f $(TARGET) test
