#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <random>
#include "main.hpp" // Assume this includes necessary classes like Graph
#include <unordered_set>
using namespace std;
pair<unordered_map<float, int>, Graph>StitchedVamanaIndexing(Graph& graph, float alpha, int L_small, int R_small, int R_stitched, vector<vector<float>> base_distances) {
    int num_nodes = graph.number_of_nodes;
    MultiGraph multiGraph(0, 0, 0, graph.dimension);

    // Step 1: Calculate medoids for each filter
    unordered_map<float, int> medoids = FindMedoid(graph, 1);
    unordered_map<float, vector<int>> label_sets = graph.filters_to_points;

    // DEBUG: Print medoids and label sets


    // Step 2: Create subgraphs and run Vamana Indexing
    for (const auto& [filter, nodes] : label_sets) {
        int new_r= R_small;


        Graph subgraph(nodes.size(), R_small, graph.dimension);
        for (size_t i = 0; i < nodes.size(); ++i) {
            int node = nodes[i];
            subgraph.nodes_array[i].point = graph.nodes_array[node].point;
            subgraph.nodes_array[i].filter = graph.nodes_array[node].filter;
            subgraph.nodes_array[i].old_index = graph.nodes_array[node].old_index;
        }


        if (subgraph.nodes_array.size() <= static_cast<size_t>(R_small)) {
            new_r=subgraph.nodes_array.size()-1; // If only one node, do not modify the graph
        }
        else{
            new_r=R_small;
        }
        modifyGraphWithRandomEdges(subgraph, new_r); // Add random edges to the subgraph
        // DEBUG: Validate subgraph structure

        int medoid = findMedoid_old(subgraph);  // Get index of medoid for this filter;
        VamanaIndexing(subgraph, L_small, new_r, alpha, medoid,base_distances);



        // Add subgraph to MultiGraph
        multiGraph.addSubgraph(subgraph);


    }
    
    // Merge nodes from all subgraphs into the mergedGraph
    
    for (const auto& subgraph : multiGraph.subgraphs) {
        for (int i = 0; i < subgraph.number_of_nodes; ++i) {
            int node = subgraph.nodes_array[i].old_index;
            for (int neighbor : subgraph.nodes_array[i].edges) {
                int neighbor_old_index = subgraph.nodes_array[neighbor].old_index;
                graph.nodes_array[node].edges.insert(neighbor_old_index);
            }
        }
    }

    // Step 4: Prune the stitched graph
    
    for (int v = 0; v < num_nodes; ++v) {
        set<int> neighbors = graph.nodes_array[v].edges;
        // Avoid excessive pruning during stitching
        FilteredRobustPrune(graph, v, neighbors, alpha, R_stitched);
    }

// Print neighbors and filters for each node


return {medoids, graph};
}

