#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <unordered_map>
#include <random>
#include "main.hpp" // Assume this includes necessary classes like Graph

using namespace std;

// FilteredVamanaIndexing implementation
void FilteredVamanaIndexing(Graph& graph, float alpha, int L, int R) {
    int num_nodes = graph.number_of_nodes;
    
    // Step 2: Calculate medoids for each filter
    unordered_map<int, int> medoids = FindMedoid(graph,100);  // Sample size is set to 100, adjust as necessary

    // Step 4: Generate random permutation
    vector<int> perm = Ran_permutation(num_nodes);

    // Main loop
    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        int filter = graph.nodes_array[node].filter; // Access the filter directly
        int medoid = medoids[filter];  // Get the medoid for the filter of this node

        // Define S_Fx as the set containing the medoid of this node's filter
        int S_Fx = medoid ;

        // Perform filtered greedy search using the filter's medoid
        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, node, 0, L, S_Fx, filter , 0);
        cout << "Filtered Greedy Search for node " << i << " completed." << endl;
        // Create a set of visited nodes V
        set<int> V = visited_nodes;

        // Run FilteredRobustPrune on node
        FilteredRobustPrune(graph, node, V, alpha, R);

        // Update neighbors for node's out-neighbors
        for (int j : graph.nodes_array[node].edges) {
            // Add a bidirectional edge from j to node
            graph.nodes_array[j].edges.insert(node);

            // Check if the out-degree of j exceeds R, and prune if necessary
            if (graph.nodes_array[j].edges.size() > static_cast<size_t>(R)) {
                set<int> neighborsOfJ = graph.nodes_array[j].edges;

                // Prune neighbors of j to maintain degree constraint
                FilteredRobustPrune(graph, j, neighborsOfJ, alpha, R);

                // Update j's neighbors in the graph after pruning
                graph.nodes_array[j].edges = neighborsOfJ;
            }
        }
    }
}
