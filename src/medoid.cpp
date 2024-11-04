#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include </home/users/sdi2100133/project1/include/main.hpp>

// Function to calculate the medoid of the graph
int findMedoid(Graph& graph) {
    int num_nodes = graph.number_of_nodes;
    vector<float> distance_sums(num_nodes, 0.0);  // Store sum of distances for each node
    int medoid_index = -1;                         // Index of the medoid
    float min_distance_sum = numeric_limits<float>::max();  // Initialize to a very large number

    // Calculate distances and populate the distance matrix
    for (int i = 0; i < num_nodes; ++i) {
        float sum = 0.0;
        for (int j = 0; j < num_nodes; ++j) {
            if (i == j) {  // Skip distance from node to itself
                continue;
            }
            if (graph.distance_matrix[i][j] == -1.0) {
                float dist = euclideanDistance(graph.nodes_array[i].point, graph.nodes_array[j].point);
                graph.distance_matrix[i][j] = dist;
                graph.distance_matrix[j][i] = dist;  // Symmetric matrix
            }
            sum += graph.distance_matrix[i][j];
        }
        distance_sums[i] = sum;
    }

    // Find the node with the smallest sum of distances (the medoid)
    for (int i = 0; i < num_nodes; ++i) {
        if (distance_sums[i] < min_distance_sum) {
            min_distance_sum = distance_sums[i];
            medoid_index = i;
        }
    }

    return medoid_index;
}
