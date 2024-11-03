#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include </home/users/sdi2100133/project1/include/main.hpp>

// #include </home/users/sdi2100172/pro/project1/include/main.hpp>
#include <set>
#include <time.h>  // For time function
#include <stdio.h>
#include <omp.h>  // OpenMP for parallelization
#include <limits>  // For std::numeric_limits
// Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha) {
    int num_nodes = graph.number_of_nodes;
    
    // Initialize with a given medoid (or compute if necessary)
    int s = 8736;//findMedoid(graph); 
    vector<int> perm = Ran_permutation(num_nodes);

    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        // cout << i << endl;
        // cout << endl;        // Run GreedySearch for neighbors and capture the visited nodes
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, graph.nodes_array[node].point, 100, L, s);

        // Prune the neighbor list of the current node
        RobustPrune(graph, node, visited_nodes, alpha, R);

        // Refine neighbors for each node in the pruned set
        for (int neighbor : graph.nodes_array[node].edges) {
            set<int> combo = {node};
            combo.insert(graph.nodes_array[neighbor].edges.begin(), graph.nodes_array[neighbor].edges.end());

            // Apply RobustPrune if the combo size exceeds the threshold
            if (static_cast<int>(combo.size()) > R) {
                RobustPrune(graph, neighbor, combo, alpha, R);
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