#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <random>
#include "main.hpp" // Assume this includes necessary classes like Graph

using namespace std;

// StitchedVamanaIndexing implementation
void StitchedVamanaIndexing(Graph& graph, float alpha, int L_small, int R_small, int R_stitched) {
    int num_nodes = graph.number_of_nodes;
    
    // Step 1: Initialize an empty graph G
    Graph G;    

    // Step 2: Get label sets and partition points by filter labels
    unordered_map<int, vector<int>> label_sets; // Map filter label to nodes
    for (int i = 0; i < num_nodes; ++i) {
        int filter = graph.nodes_array[i].filters; // Assume each node has a `filters` attribute
        label_sets[filter].push_back(i);
    }

    // Step 3: For each filter label f, create a Vamana subgraph
    for (const auto& [filter, nodes] : label_sets) {
        // Create a filtered subgraph for the nodes in this label set
        Graph subgraph;
        for (int node : nodes) {
            subgraph.add_node(graph.nodes_array[node]); // Copy nodes into subgraph
        }

        // Run Vamana on the subset (with smaller L and R)
        Vamana(subgraph, alpha, R_small, L_small); // Define `Vamana` to build the subgraph

        // Merge subgraph back into the main graph `graph`
        for (int node : nodes) {
            for (int neighbor : subgraph.nodes_array[node].edges) {
                graph.nodes_array[node].edges.insert(neighbor); // Add edges from subgraph
            }
        }
    }

    // Step 4: Stitch subgraphs together with FilteredRobustPrune for each node in V
    for (int v = 0; v < num_nodes; ++v) {
        // Run FilteredRobustPrune with the stitched R_stitched parameter
        set<int> neighbors = graph.nodes_array[v].edges;
        FilteredRobustPrune(graph, v, neighbors, alpha, R_stitched);

        // Update the pruned neighbors in the graph
        graph.nodes_array[v].edges = neighbors;
    }
}
