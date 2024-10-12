#CPP compiler we use
CXX = g++


CXXFLAGS = -Wall -std=c++11

#Output filename after compilation 
TARGET = fvecs_to_txt_function


SRC = /home/users/sdi2100133/project1/src/main.cpp  #path to our source file
SRC = /home/sdi2100172/project/project1/src/main.cpp #path to our source file

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
