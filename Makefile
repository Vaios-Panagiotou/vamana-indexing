#CPP compiler we use
CXX = g++

CXXFLAGS = -Wall -std=c++17 -O3 -march=native -fopenmp -Iinclude 

# Output filename after compilation 
TARGET = main

# Source files
SRC = src/main.cpp \
	src/Functions.cpp \
	src/medoid.cpp\
	src/FilteredVamana.cpp\
	src/GreedySearch.cpp\
	src/FilteredRobust.cpp\
	src/vamana.cpp\
	src/RobustPrune.cpp\
	src/GreedySearch_old.cpp\
	src/StichedVamana.cpp
 

# Test file
TEST_SRC = src/tests.cpp

# Main target
all: $(TARGET)

# Build main executable
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Run main executable
run: $(TARGET)
	./$(TARGET)

# Build test executable, including all necessary source files
test: $(TEST_SRC) $(filter-out src/main.cpp, $(SRC))
	$(CXX) $(CXXFLAGS) -o test $(TEST_SRC) $(filter-out src/main.cpp, $(SRC))
	valgrind --leak-check=full ./test

# Clean up executables
clean:
	rm -f $(TARGET) test
