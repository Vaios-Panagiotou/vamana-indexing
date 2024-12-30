#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <unordered_set>
#include <random>
#include "main.hpp" // Assume this includes necessary classes like Graph

using namespace std;

// FilteredVamanaIndexing implementation
unordered_map<float, int> FilteredVamanaIndexing(Graph& graph, float alpha, int L, int R) {
    int num_nodes = graph.number_of_nodes;

    // Step 2: Calculate medoids for each filter
    unordered_map<float, int> medoids = FindMedoid(graph, 1);  // Sample size is set to 100, adjust as necessary
    // Step 3: Create a map from filters to points
    unordered_map<float, vector<int>> filters_to_points;
    filters_to_points = graph.filters_to_points;

    // Output the size of the filters_to_points map
    cout << "Size of filters_to_points: " << filters_to_points.size() << endl;

    set<int> medoidSet;
    for (const auto& pair : medoids) {
        medoidSet.insert(pair.second);
    }

    // Step 4: Generate random permutation
    vector<int> perm = Ran_permutation(num_nodes);

    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        float filter = graph.nodes_array[node].filter; // Access the filter directly

        // Perform filtered greedy search using the filter's medoid
        vector<float> distances = precomputeSingularQueryDistances(graph, graph.nodes_array[node].point);
        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, node, 0, L, medoids, filter, true, medoidSet, distances);

        // Run FilteredRobustPrune on node
        FilteredRobustPrune(graph, node, visited_nodes, alpha, R);

        // Update neighbors for node's out-neighbors
        for (int j : graph.nodes_array[node].edges) {
            graph.nodes_array[j].edges.insert(node);
        }
    }

    return medoids;
}
