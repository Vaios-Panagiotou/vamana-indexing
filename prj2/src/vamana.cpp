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
// Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha,int s) {
    int num_nodes = graph.number_of_nodes;
    
    // Initialize with a given medoid (or compute if necessary)
    vector<int> perm = Ran_permutation(num_nodes);


    cout<<"number of nodes: "<<num_nodes<<endl;
    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        
        cout << "Node: " << node << endl;
        // cout << i << endl;
        // cout << endl;        // Run GreedySearch for neighbors and capture the visited nodes
        cout << "passed perm"<<endl;
        cout<<"number of nodes: "<<num_nodes<<endl;
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, node, 100, L, s,false);
        cout << "passed Greedy"<<endl;
        // Prune the neighbor list of the current node
        RobustPrune(graph, node, visited_nodes, alpha, R);
        cout << "passed Robust"<<endl;
        // Refine neighbors for each node in the pruned set
        cout << "Size of edges for node " << node << ": " << graph.nodes_array[node].edges.size() << endl;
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