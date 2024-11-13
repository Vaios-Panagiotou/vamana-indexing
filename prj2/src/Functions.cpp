#include <algorithm>
#include <vector>
#include <iostream>
#include <cmath> // For sqrt function
#include <cstdlib> // For srand and rand
#include <ctime>   // For time
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include "main.hpp"
using namespace std;

float euclideanDistance(const vector<float>& a, const vector<float>& b) {// Function to calculate the Euclidean distance between two vectors
    float sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += pow(a[i] - b[i], 2); // Sum of squared differences
    }
    return sqrt(sum); // Return the Euclidean distance
}


void buildFiltersToPoints(Graph& graph) {
    // Clear the existing map to avoid appending to old data
    graph.filters_to_points.clear();

    // Iterate over each node in the graph
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        const Node& node = graph.nodes_array[i];
        int filter = node.filter;

        // Add the node to the filter's list in the map
        graph.filters_to_points[filter].push_back(i);
    }
}

void ReadBin(const std::string& filepath, uint32_t num_dimensions, std::vector<std::vector<float>>& data) {
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    // Read the number of vectors
    uint32_t num_vectors;
    infile.read(reinterpret_cast<char*>(&num_vectors), sizeof(num_vectors));
    
    // Resize the data container to hold all vectors
    data.resize(num_vectors, std::vector<float>(num_dimensions));

    // Read each vector
    for (uint32_t i = 0; i < num_vectors; ++i) {
        infile.read(reinterpret_cast<char*>(data[i].data()), num_dimensions * sizeof(float));
    }

    infile.close();
}

vector<int> Ran_permutation(int n) {// Function to generate a random permutation of numbers from 0 to n-1
    vector<int> Nums;
    
    // Populating the vector with in-order numbers 
    for (int i = 0; i < n; i++) { 
        Nums.push_back(i);
    }

    // Seed the random number generator with the current time
    srand(static_cast<unsigned int>(time(nullptr)));

    // Shuffle the vector into a random order
    random_shuffle(Nums.begin(), Nums.end());

    return Nums; // Return the vector with the random order numbers
}