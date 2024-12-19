#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <cmath> // For std::sqrt, std::pow
#include "main.hpp"
using namespace std;



void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R, Graph& main_graph) {
    set<int> N_out_p = graph.nodes_array[p].edges; // Initialize N_out_p with the out-neighbors of p
    V.insert(N_out_p.begin(), N_out_p.end());     // Add neighbors of p to V
    V.erase(p);                                   // Remove p itself from V
    N_out_p.clear();

    // Cache for Euclidean distances
    unordered_map<string, float> distance_cache;

    while (!V.empty()) { // While V is not empty
        int p_star = -1;                       // Closest node to p
        float min_dis = numeric_limits<float>::max();

        // Step 1: Find the closest node (p_star)
        for (int candidate : V) {
            string key = generateKey(graph.nodes_array[candidate].prev_index, graph.nodes_array[p].prev_index);
            float dis;

            // Check if distance is cached
            if (distance_cache.count(key)) {
                dis = distance_cache[key];
            } else {
                dis = euclideanDistance(
                    main_graph.nodes_array[graph.nodes_array[candidate].prev_index].point,
                    main_graph.nodes_array[graph.nodes_array[p].prev_index].point
                );
                distance_cache[key] = dis; // Cache the computed distance
            }

            if (dis < min_dis) {
                min_dis = dis;
                p_star = candidate;
            }
        }

        N_out_p.insert(p_star); // Add closest node to N_out_p

        // Stop if out-neighbors of p reach limit R
        if (static_cast<int>(N_out_p.size()) == R) break;

        vector<int> nodes_to_erase;

        // Step 2: Check candidates for removal
        for (int candidate : V) {
            if (candidate != p_star) {
                string key_pc = generateKey(graph.nodes_array[candidate].prev_index, graph.nodes_array[p].prev_index);
                string key_psc = generateKey(graph.nodes_array[candidate].prev_index, graph.nodes_array[p_star].prev_index);

                float dis_p_candidate, dis_p_star_candidate;

                // Use cached distance or calculate and cache it
                if (distance_cache.count(key_pc)) {
                    dis_p_candidate = distance_cache[key_pc];
                } else {
                    dis_p_candidate = euclideanDistance(
                        main_graph.nodes_array[graph.nodes_array[candidate].prev_index].point,
                        main_graph.nodes_array[graph.nodes_array[p].prev_index].point
                    );
                    distance_cache[key_pc] = dis_p_candidate;
                }

                if (distance_cache.count(key_psc)) {
                    dis_p_star_candidate = distance_cache[key_psc];
                } else {
                    dis_p_star_candidate = euclideanDistance(
                        main_graph.nodes_array[graph.nodes_array[candidate].prev_index].point,
                        main_graph.nodes_array[graph.nodes_array[p_star].prev_index].point
                    );
                    distance_cache[key_psc] = dis_p_star_candidate;
                }

                // Alpha condition
                if (alpha * dis_p_star_candidate <= dis_p_candidate) {
                    nodes_to_erase.push_back(candidate);
                }
            }
        }

        // Remove nodes that fail the condition
        for (int node : nodes_to_erase) {
            V.erase(node);
        }

        // Remove p_star after processing
        V.erase(p_star);
    }

    // Update the graph with pruned neighbors
    graph.nodes_array[p].edges = N_out_p;
}
