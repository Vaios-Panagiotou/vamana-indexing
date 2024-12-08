#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include "main.hpp"

using namespace std;

pair<vector<int>, set<int>> GreedySearch(const Graph& graph, int xq, int k, int L, int medoid, bool isQuery, const vector<vector<float>>& base_distances) {
    int xq_old_index = graph.nodes_array[xq].prev_index;
    int medoid_old_index = graph.nodes_array[medoid].prev_index;
    set<int> L_set = {medoid};   // Start with the initial node
    set<int> V;                  // Set to store visited nodes
    vector<int> result;          // To store the k nearest neighbors
    set<pair<int, float>> L_set_euclidean;
    if (!isQuery) {
        L_set_euclidean.insert({medoid, base_distances[medoid_old_index][xq_old_index]});
    } else {
        L_set_euclidean.insert({medoid, graph.query_distance_matrix[medoid_old_index][xq_old_index]});
    }
    set<int> L_V = {medoid};     // Stores nodes in L_set not yet in V

    // Start the search loop
    while (!L_V.empty()) {
        float dis;
        float min_distance = numeric_limits<float>::max();
        int p_star = -1;

        // Find the closest node in L_V to the query point  
        for (int p : L_V) {
            int p_old_index = graph.nodes_array[p].prev_index;
            if (!isQuery) {
                dis = base_distances[p_old_index][xq_old_index];
            } else {
                dis = graph.query_distance_matrix[p_old_index][xq_old_index];
            }
            if (dis < min_distance) {
                min_distance = dis;
                p_star = p;
            }
        }
        // Mark p_star as visited and add it to V
        V.insert(p_star);

        // Add neighbors of p_star to L_set and to L_set_euclidean
        for (int neighbor : graph.nodes_array[p_star].edges) {
            int neighbor_old_index = graph.nodes_array[neighbor].prev_index;
            if (V.find(neighbor) == V.end()) {
                L_set.insert(neighbor);
                if (!isQuery) {
                    L_set_euclidean.insert({neighbor, base_distances[neighbor_old_index][xq_old_index]});
                } else {
                    L_set_euclidean.insert({neighbor, graph.query_distance_matrix[neighbor_old_index][xq_old_index]});
                }
            }
        }
        // Prune L_set to the closest L nodes if it exceeds L
        while (static_cast<int>(L_set.size()) > L) {
            auto max_distance = max_element(L_set_euclidean.begin(), L_set_euclidean.end(),
                                            [](const pair<int, float>& a, const pair<int, float>& b) {
                                                return a.second < b.second;
                                            });
            L_set.erase(max_distance->first);
            L_set_euclidean.erase(max_distance);
        }

        // Update L_V with nodes in L_set that are not in V
        L_V.clear();
        for (int node : L_set) {
            if (V.find(node) == V.end()) {
                L_V.insert(node);
            }
        }
    }

    // Gather the k nearest neighbors from the closest nodes in L_set
    vector<pair<int, float>> distances(L_set_euclidean.begin(), L_set_euclidean.end());
    sort(distances.begin(), distances.end(), [](const pair<int, float>& a, const pair<int, float>& b) {
        return a.second < b.second;
    });

    for (int i = 0; i < k && i < static_cast<int>(distances.size()); ++i) {
        result.push_back(distances[i].first);
    }

    return {result, V};
}
