#include <algorithm>
#include <vector>
#include <iostream>
#include <cmath> // For sqrt function
#include <cstdlib> // For srand and rand
#include <ctime>   // For time
#include "main.hpp"
using namespace std;

float euclideanDistance(const vector<float>& a, const vector<float>& b) {// Function to calculate the Euclidean distance between two vectors
    float sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += pow(a[i] - b[i], 2); // Sum of squared differences
    }
    return sqrt(sum); // Return the Euclidean distance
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

vector<float> precomputeSingularQueryDistances(Graph& graph, const vector<float>& query_vector) {

    int num_nodes = graph.number_of_nodes;
    vector<float> distances(num_nodes, -1.0);

    for (int i = 0; i < num_nodes; ++i) {
        // Only compute if the distance hasn't been calculated yet
        if (distances[i] == -1.0) {
            float dist = euclideanDistance(graph.nodes_array[i].point, query_vector);
            distances[i] = dist;
        }
    }


    return distances;
}