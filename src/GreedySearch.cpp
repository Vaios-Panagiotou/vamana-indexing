#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <limits>
#include <chrono>
#include "main.hpp"

using namespace std;



pair<vector<int>, set<int>> FilteredGreedySearch(Graph& graph, int xq, int k, int L, const unordered_map<float, int>& medoids, float filter, bool isQuery, const set<int>& medoid_set, const vector<float>& query_vector) 
{
    set<int> L_set = {}; // Nodes to evaluate
    set<int> V; // Nodes already visited
    vector<int> result; // Final nearest neighbors
    set<pair<int, float>> L_set_euclidean = {}; // Distances in L_set
    set<int> L_V = {}; // Nodes in L_set not visited
    set<pair<float, int>> sorted_candidates; // For pruning

    vector<float> precomputed_distances=query_vector;


    for (const auto& medoid : medoids) {
        if (medoid.first == filter || filter == -1) {
            L_set.insert(medoid.second);
            float dist;
            if (isQuery) {
                dist = precomputed_distances[medoid.second];
            } else {
                dist = graph.distance_matrix[medoid.second][xq];
            }
            L_set_euclidean.insert({medoid.second, dist});
            sorted_candidates.insert({dist, medoid.second});
            L_V.insert(medoid.second);
        }
    }

    // Main search loop
    while (!L_V.empty()) {
        float closest_distance = numeric_limits<float>::max();
        int p_star = -1;

        // Find the closest node in L_V
        for (int candidate : L_V) {
            float dist;
            if (isQuery) {
                dist = precomputed_distances[candidate];
            } else {
                dist = graph.distance_matrix[candidate][xq];
            }
            sorted_candidates.insert({dist, candidate});
            if (dist < closest_distance) {
                closest_distance = dist;
                p_star = candidate;
            }
        }

        // Mark best_node as visited
        V.insert(p_star);

        // Add neighbors of the selected node to L_set
        for (int neighbor : graph.nodes_array[p_star].edges) {
            if (V.find(neighbor) == V.end() && (filter == -1 || graph.nodes_array[neighbor].filter == filter)) {
                L_set.insert(neighbor);
                float neighbor_dist;
                if (isQuery) {
                    neighbor_dist = precomputed_distances[neighbor];
                } else {
                    neighbor_dist = graph.distance_matrix[neighbor][xq];
                }
                L_set_euclidean.insert({neighbor, neighbor_dist});
                sorted_candidates.insert({neighbor_dist, neighbor});
            }
        }

        // Prune if L_set size exceeds L
        while (static_cast<int>(L_set.size()) > L) {
            auto farthest_node = prev(sorted_candidates.end());
            bool found_protected = false;
            set<pair<float, int>> temp_storage;

            // Check if the farthest node is a protected medoid
            do {
                found_protected = false;
                if (medoid_set.find(farthest_node->second) != medoid_set.end() && V.find(farthest_node->second) == V.end()) {
                    temp_storage.insert(*farthest_node);
                    sorted_candidates.erase(farthest_node);
                    found_protected = true;
                    farthest_node = prev(sorted_candidates.end());
                }
            } while (found_protected);

            // Reinsert protected nodes
            for (const auto& temp : temp_storage) {
                sorted_candidates.insert(temp);
            }

            // Remove the farthest node from L_set
            L_set.erase(farthest_node->second);
            L_set_euclidean.erase({farthest_node->second, farthest_node->first});
            sorted_candidates.erase(farthest_node);
        }

        // Update L_V with nodes in L_set that are not yet visited
        L_V.clear();
        for (int node : L_set) {
            if (V.find(node) == V.end()) {
                L_V.insert(node);
            }
        }
    }

    // Sort and select the top k nearest neighbors
    vector<pair<int, float>> sorted_results(L_set_euclidean.begin(), L_set_euclidean.end());
    sort(sorted_results.begin(), sorted_results.end(), [](const pair<int, float>& a, const pair<int, float>& b) {
        return a.second < b.second;
    });

    for (int i = 0; i < k && i < static_cast<int>(sorted_results.size()); ++i) {
        result.push_back(sorted_results[i].first);
    }

    return {result, V};
}