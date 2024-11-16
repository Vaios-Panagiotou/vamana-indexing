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
    
    // Step 1: Initialize an empty MultiGraph
    MultiGraph multiGraph(0, 0, 0, graph.dimension);  // Start with no subgraphs
    unordered_map<int, int> medoids = FindMedoid(graph,100); 
    // Step 2: Get label sets and partition points by filter labels
    // Print the medoids map

    unordered_map<int, vector<int>> label_sets = graph.filters_to_points; // Use the precomputed map from filters to points
    // Step 3: For each filter label f, create a Vamana subgraph
    for (const auto& [filter, nodes] : label_sets) {
        int medoid = distance(nodes.begin(), find(nodes.begin(), nodes.end(), medoids[filter])); // Get index of medoid for this filter

        // Create a filtered subgraph for the nodes in this label set
        Graph subgraph(nodes.size(), R_small, graph.dimension);
        for (int i = 0; i < nodes.size(); ++i) {
            cout<<"i is"<<i<<endl;
            int node = nodes[i];
            subgraph.nodes_array[i] = graph.nodes_array[node]; // Copy nodes into subgraph
        }
        // Run Vamana on the subset (with smaller L and R)
        VamanaIndexing(subgraph, L_small, R_small, alpha,medoid); // Define `Vamana` to build the subgraph
        // Add the subgraph to the MultiGraph
        multiGraph.addSubgraph(nodes.size(), R_small, graph.dimension);
        multiGraph.subgraphs.back() = subgraph; // Assign the created subgraph to the last element
    }
    cout<<"Finished subgraph conmstruction"<<endl;
    // Step 4: Stitch subgraphs together with FilteredRobustPrune for each node in V
    for (int v = 0; v < num_nodes; ++v) {
        // Collect neighbors from all subgraphs
        set<int> neighbors;
        for (const auto& subgraph : multiGraph.subgraphs) {
            int node = v; // Assuming node indices are consistent across subgraphs
            if (node < subgraph.number_of_nodes) {
                neighbors.insert(subgraph.nodes_array[node].edges.begin(), subgraph.nodes_array[node].edges.end());
            }
        }

        // Run FilteredRobustPrune with the stitched R_stitched parameter
        FilteredRobustPrune(graph, v, neighbors, alpha, R_stitched);

        // Update the pruned neighbors in the graph
        graph.nodes_array[v].edges = neighbors;
    }
}


    // // Step 4: Merge subgraphs back into the main graph `graph`
    // for (const auto& subgraph : multiGraph.subgraphs) {
    //     for (int i = 0; i < subgraph.number_of_nodes; ++i) {
    //         int node = subgraph.nodes_array[i].filter; // Assuming filter is used as an identifier
    //         for (int neighbor : subgraph.nodes_array[i].edges) {
    //             graph.nodes_array[node].edges.insert(neighbor); // Add edges from subgraph
    //         }
    //     }
    // }