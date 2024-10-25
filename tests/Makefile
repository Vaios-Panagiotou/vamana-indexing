#CPP compiler we use
CXX = g++


CXXFLAGS = -Wall -std=c++11

#Output filename after compilation 
TARGET = main


SRC = /home/users/sdi2100133/project1/src/main.cpp  #path to our source file
# SRC = /home/users/sdi2100172/pro/project1/src/main.cpp #path to our source file
# TEST_SRC = /home/users/sdi2100172/pro/project1/src/tests.cpp
TEST_SRC = /home/users/sdi2100133/project1/tests/tests.cpp
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_SRC)
	$(CXX) $(CXXFLAGS) -o test $(TEST_SRC)
	./test

clean:
	rm -f $(TARGET) test