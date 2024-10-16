#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include "main.h"
using namespace std;


// Function to read all vectors from the fvecs file
vector<vector<float>> fvecs_read(const string& filename) {
    ifstream file(filename, ios::binary);

    if (!file.is_open()) {
        cerr << "I/O error: Unable to open the file " << filename << endl;
        return {};
    }

    // Read the vector size (the dimension 'd')
    int d;
    file.read(reinterpret_cast<char*>(&d), sizeof(int));
    int vecSizeInBytes = sizeof(int) + d * sizeof(float);

    // Get the number of vectors in the file
    file.seekg(0, ios::end);
    streampos fileSize = file.tellg();
    int totalVectors = fileSize / vecSizeInBytes;

    // Move the file pointer back to the beginning to start reading vectors
    file.seekg(0, ios::beg);

    // Prepare the output vector
    vector<vector<float>> vectors(totalVectors, vector<float>(d));

    // Read all vectors
    for (int i = 0; i < totalVectors; ++i) {
        // Skip the first int (the dimension of each vector)
        file.seekg(sizeof(int), ios::cur);

        // Read the vector of floats
        file.read(reinterpret_cast<char*>(vectors[i].data()), d * sizeof(float));
    }

    // Close the file and return the vectors
    file.close();
    
    return vectors;
}

// Function to print vectors
void printVectors(const vector<vector<float>>& vectors) {
    for (const auto& vec : vectors) {
        for (float val : vec) {
            cout << val << " ";
        }
        cout << endl;
    }
}




int main() {
    string inputFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_base.fvecs";  // Path to the .fvecs file
    string outputFile = "output.txt";  // Path to the output text file

    // First, convert the .fvecs file to a .txt file
    convertFvecsToTxt(inputFile, outputFile);
    printf("Converted fvecs to txt\n");
    fvecs_read(inputFile);
    printVectors(fvecs_read(inputFile));
    // Now, read the vectors from the generated text file


    return 0;
}

