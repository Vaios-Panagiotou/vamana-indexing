#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include <cmath>     // for std::sqrt, std::pow
#include "main.hpp"
using namespace std;



void FilteredRobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R) {
    set<int> N_out_p = graph.nodes_array[p].edges; // Initialize N_out_p with the out-neighbors of p
    V.insert(N_out_p.begin(), N_out_p.end()); // Initialize V with the out-neighbors of p
    V.erase(p); // Remove p from V

    N_out_p.clear();

    // Distance map to cache Euclidean distances
    unordered_map<string, float> distance_cache;

    while (!V.empty()) { // While V is not empty
        int p_star = -1;  // Initialize p_star
        float min_dis = numeric_limits<float>::max();

        // Step 3: Find the closest node (p_star) to the query node p
        for (int candidate : V) {
            string key = generateKey(candidate, p);
            float dis;

            // Check if distance is cached
            if (distance_cache.find(key) != distance_cache.end()) {
                dis = distance_cache[key];
            } else {
                dis = euclideanDistance(graph.nodes_array[candidate].point, graph.nodes_array[p].point);
                distance_cache[key] = dis; // Cache the computed distance
            }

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
                if (graph.nodes_array[p].filter != graph.nodes_array[candidate].filter) continue;

                // Compute distances with caching
                float dis_p_candidate;
                string key_pc = generateKey(candidate, p);
                if (distance_cache.find(key_pc) != distance_cache.end()) {
                    dis_p_candidate = distance_cache[key_pc];
                } else {
                    dis_p_candidate = euclideanDistance(graph.nodes_array[candidate].point, graph.nodes_array[p].point);
                    distance_cache[key_pc] = dis_p_candidate;
                }

                float dis_p_star_candidate;
                string key_psc = generateKey(candidate, p_star);
                if (distance_cache.find(key_psc) != distance_cache.end()) {
                    dis_p_star_candidate = distance_cache[key_psc];
                } else {
                    dis_p_star_candidate = euclideanDistance(graph.nodes_array[candidate].point, graph.nodes_array[p_star].point);
                    distance_cache[key_psc] = dis_p_star_candidate;
                }

                // Alpha distance condition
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
