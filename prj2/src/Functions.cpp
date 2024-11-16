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
#include <stdexcept>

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
// Function to precompute distances between graph nodes and query vectors
void precomputeQueryDistances(Graph& graph, const vector<vector<float>>& query_vectors) {
    int num_nodes = graph.number_of_nodes;
    int num_queries = query_vectors.size();

    // Resize query_distance_matrix to match the number of queries
    graph.query_distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));

    for (int i = 0; i < num_nodes; ++i) {
        for (int j = 0; j < num_queries; ++j) {
            // Only compute if the distance hasn't been calculated yet
            if (graph.query_distance_matrix[i][j] == -1.0) {
                float dist = euclideanDistance(graph.nodes_array[i].point, query_vectors[j]);
                graph.query_distance_matrix[i][j] = dist;
            }
        }
    }
    cout << "Query distances precomputed successfully." << endl;
}
// Function to precompute distances between graph nodes and query vectors
void precomputebaseDistances(Graph& graph, const vector<vector<float>>& base_vectors) {
    int num_nodes = graph.number_of_nodes;
    int num_queries = base_vectors.size();

    // Resize query_distance_matrix to match the number of queries
    graph.distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));

    for (int i = 0; i < num_nodes; ++i) {
        for (int j = 0; j < num_queries; ++j) {
            // Only compute if the distance hasn't been calculated yet
            if (graph.distance_matrix[i][j] == -1.0) {
                float dist = euclideanDistance(graph.nodes_array[i].point, base_vectors[j]);
                graph.distance_matrix[i][j] = dist;
            }
        }
    }
    cout << "Query distances precomputed successfully." << endl;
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



void ReadQueryBin(const std::string& filepath, uint32_t num_dimensions, std::vector<std::vector<float>>& data) {
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    // Read the number of queries
    uint32_t num_queries;
    infile.read(reinterpret_cast<char*>(&num_queries), sizeof(num_queries));

    // Define the size of each query in bytes (104 floats)
    const uint32_t query_size = 104 * sizeof(float);

    // Temporary buffer for a single query
    std::vector<float> query_buffer(104);

    // Iterate over each query
    for (uint32_t i = 0; i < num_queries; ++i) {
        // Read the query into the buffer
        infile.read(reinterpret_cast<char*>(query_buffer.data()), query_size);

        // Check the query type (first element in the buffer)
        float query_type = query_buffer[0];
        if (query_type == 0 || query_type == 1) {
            // Store the full query vector if query_type is 0 or 1
            data.push_back(query_buffer);

            // Optional: Print the first 2 queries that match the type
            if (data.size() <= 2) {
                std::cout << "All values of Query " << i + 1 << ": ";
                for (const auto& value : query_buffer) {
                    std::cout << value << " ";
                }
                std::cout << std::endl;
            }
        }
        // If query_type is not 0 or 1, skip storing this query
    }

    infile.close();
}

void ReadGroundTruthBin(const std::string& filepath, std::vector<std::vector<int>>& ground_truth) {
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Could not open ground truth file: " + filepath);
    }

    // Read the number of queries
    uint32_t num_queries;
    infile.read(reinterpret_cast<char*>(&num_queries), sizeof(num_queries));

    // Resize the ground truth container to hold all query results
    ground_truth.resize(num_queries);

    // Temporary buffer to hold the indices of nearest neighbors
    uint32_t num_neighbors;

    for (uint32_t i = 0; i < num_queries; ++i) {
        infile.read(reinterpret_cast<char*>(&num_neighbors), sizeof(num_neighbors));

        // Resize the vector to hold the indices for the current query
        ground_truth[i].resize(num_neighbors);

        // Read each index into the vector
        infile.read(reinterpret_cast<char*>(ground_truth[i].data()), num_neighbors * sizeof(int));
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