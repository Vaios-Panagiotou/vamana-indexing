#include <unordered_map>
#include <vector>
#include <cstdlib>  // For rand()
#include "main.hpp"
#include <iostream>
using namespace std;

// Function to find the medoid for each filter
unordered_map<float, int> FindMedoid(Graph& graph, int sample_size) {
    unordered_map<float, int> M; // Map to store medoid for each filter
    unordered_map<float, int> T; // Counter map for each point

    // Initialize T to zero for each node in the graph
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        T[i] = 0;
    }

    // Build the filters_to_points map
    buildFiltersToPoints(graph);

    // Loop over each filter
    for (const auto& filter_entry : graph.filters_to_points) {        
        float filter = filter_entry.first;
        const vector<int>& points = filter_entry.second;

        // Skip filters with no associated points
        if (points.empty()) continue;

        // Step 3: Randomly sample 'sample_size' points from points associated with this filter
        vector<int> R_f;
        for (size_t i = 0; i < static_cast<size_t>(sample_size) && i < points.size(); ++i) {
            int random_index = rand() % points.size();
            R_f.push_back(points[random_index]);
        }

        // Step 4: Find the point p* in R_f with minimum T[p]
        int p_star = R_f[0];
        int min_count = T[p_star];

        for (int p : R_f) { 
            if (T[p] < min_count) {
                min_count = T[p];
                p_star = p;
            }
        }

        // Step 5: Update M[filter] to p* and increment T[p*]
        M[filter] = p_star;
        T[p_star] += 1;
    }


    return M;
}