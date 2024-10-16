#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include </home/users/sdi2100133/project1/include/main.hpp>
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

void printGraph(const Graph& graph) {
    cout << "Number of nodes: " << graph.number_of_nodes << endl;
    cout << "Out-degree: " << graph.R << endl;
    cout << "Dimension: " << graph.dimension << endl;

    for (int i = 0; i < graph.number_of_nodes; ++i) {
        cout << "Node " << i << ":\n";
        cout << "Point: ";
        for (float val : graph.nodes_array[i].point) {
            cout << val << " ";
        }
        cout << "\nEdges: ";
        for (int edge : graph.nodes_array[i].edges) {
            cout << edge << " ";
        }
        cout << endl;
    }
}
void random_vamana(vector<vector<float>> vectors, int R) {
    // Create a graph with the given number of nodes, out-degree, and dimension
    Graph graph(vectors.size(), R, vectors[0].size());

    // Populate the graph with the vectors
    for (size_t i = 0; i < vectors.size(); ++i) {
        graph.nodes_array[i].point = vectors[i];
    }

    // Populate the graph with edges
    for (size_t i = 0; i < vectors.size(); ++i) {
        // Create a vector of indices from 0 to vectors.size() - 1
        vector<int> indices(vectors.size());
        for (size_t j = 0; j < vectors.size(); ++j) {
            indices[j] = j; // Fill the vector with increasing integers starting from 0
        }

        // Remove the current index from the vector
        indices.erase(indices.begin() + i);

        // Shuffle the indices vector
        random_shuffle(indices.begin(), indices.end());

        // Keep only the first R indices
        indices.resize(R);

        // Assign the indices to the edges of the current node
        graph.nodes_array[i].edges = indices;
    }
    printGraph(graph);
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
    fvecs_read(inputFile);
    vector<vector<float>> vectors = fvecs_read(inputFile);
    random_vamana(vectors, 5);
    // Now, read the vectors from the generated text file


    return 0;
}

