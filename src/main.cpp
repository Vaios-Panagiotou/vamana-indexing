#include <iostream>
#include <fstream>
#include <vector>

//function to convert .fvecs file to .txt file
void convertFvecsToTxt(const std::string &inputFileName, const std::string &outputFileName) {
    //open the .fvecs file in binary mode
    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile) {
        std::cerr << "Error opening input file: " << inputFileName << std::endl;
        return;
    }

    //open the output file in text mode
    std::ofstream outputFile(outputFileName);
    if (!outputFile) {
        std::cerr << "Error opening output file: " << outputFileName << std::endl;
        return;
    }

    while (!inputFile.eof()) {
        int vectorSize = 0;

        //read the size of the vector (first 4 bytes, an integer)
        inputFile.read(reinterpret_cast<char*>(&vectorSize), sizeof(int));
        if (inputFile.eof()) break; // If end of file, exit loop

        //create a buffer to hold the floats of the vector
        std::vector<float> vec(vectorSize);

        //read the vector data (floats)
        inputFile.read(reinterpret_cast<char*>(vec.data()), vectorSize * sizeof(float));

        //write the vector to the text file
        outputFile << "Vector size: " << vectorSize << "\n";
        for (int i = 0; i < vectorSize; ++i) {
            outputFile << vec[i] << " ";
        }
        outputFile << "\n";
    }

    //close the files
    inputFile.close();
    outputFile.close();

    std::cout << "Data copied successfully from " << inputFileName 
              << " to " << outputFileName << std::endl;
}

int main() {
    std::string inputFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_base.fvecs";  // Path to the .fvecs file
    std::string outputFile = "output.txt"; 

    convertFvecsToTxt(inputFile, outputFile);

    return 0;
}
