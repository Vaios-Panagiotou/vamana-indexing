#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include "main.hpp"
using namespace std;

void FilteredRobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R) {
    set<int> N_out_p = graph.nodes_array[p].edges; // Initialize N_out_p with the out-neighbors of p
    V.insert(N_out_p.begin(), N_out_p.end()); // Initialize V with the out-neighbors of p
    V.erase(p); // Remove p from V

    N_out_p.clear();

    while (!V.empty()) { // While V is not empty
        int p_star = -1;  // Initialize p_star
        float min_dis = numeric_limits<float>::max();

        // Step 3: Find the closest node (p_star) to the query node p
        for (int candidate : V) {
            float dis = graph.distance_matrix[p][candidate];
            if (dis < min_dis) {
                min_dis = dis;
                p_star = candidate;
            }
        }

        N_out_p.insert(p_star); // Add closest node to N_out_p

        // Step 4: Stop if out-neighbors of p reach limit R
        if (static_cast<int>(N_out_p.size()) == R) break;

        vector<int> nodes_to_erase;

        // Step 5: For each candidate in V, check filter condition and alpha distance condition
        for (int candidate : V) {
            if (candidate != p_star) {
                // Check filter condition (Fp ∩ Fp* ≠ ∅)
                if (graph.filters[p].empty() || graph.filters[candidate].empty()) continue;
                
                bool filter_match = false;
                for (int filter : graph.filters[p]) {
                    if (graph.filters[candidate].count(filter) > 0) {
                        filter_match = true;
                        break;
                    }
                }
                if (!filter_match) continue;

                // Check alpha distance condition for removal
                float dis_p_candidate = graph.distance_matrix[p][candidate];
                float dis_p_star_candidate = graph.distance_matrix[p_star][candidate];

                if (alpha * dis_p_star_candidate <= dis_p_candidate) {
                    nodes_to_erase.push_back(candidate);
                }
            }
        }

        // Step 6: Batch remove nodes from V based on condition
        for (int node : nodes_to_erase) {
            V.erase(node);
        }

        // Step 7: Remove p_star from V after processing
        V.erase(p_star);
    }

    graph.nodes_array[p].edges = N_out_p; // Update graph with pruned neighbors
}
