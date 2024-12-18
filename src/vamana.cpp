#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include "main.hpp"
#include <set>
#include <time.h>  // For time function
#include <stdio.h>
#include <limits>  // For std::numeric_limits
#include <thread>
#include <mutex>
#include <vector>
#include <algorithm>
#include <set>
#include <functional> // For bind
// // Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha,int s) {
    int num_nodes = graph.number_of_nodes;
    
    // Initialize with a given medoid (or compute if necessary)
    vector<int> perm = Ran_permutation(num_nodes);



    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];

        
        vector<float> query_vector; // Create an empty vector
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, node, 1, L, s,false,query_vector);
        // Prune the neighbor list of the current node
        RobustPrune(graph, node, visited_nodes, alpha, R);
        // Refine neighbors for each node in the pruned set
        for (int neighbor : graph.nodes_array[node].edges) {
            set<int> combined_neighbors = {node};
            combined_neighbors.insert(graph.nodes_array[neighbor].edges.begin(), graph.nodes_array[neighbor].edges.end());

            // Apply RobustPrune if the combined_neighbors size exceeds the threshold
            if (static_cast<int>(combined_neighbors.size()) > R) {
            RobustPrune(graph, neighbor, combined_neighbors, alpha, R);
            } else {
            // Add the current node if not already present in the neighbor's list
            if (find(graph.nodes_array[neighbor].edges.begin(),
                 graph.nodes_array[neighbor].edges.end(), node) == graph.nodes_array[neighbor].edges.end()) {
                graph.nodes_array[neighbor].edges.insert(node);
            }
            }
        }
    }
}

