#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include "main.hpp"

using namespace std;

pair<vector<int>, set<int>> FilteredGreedySearch(const Graph& graph, int xq, int k, int L, int medoid, int filter , int bla ) {
    set<int> L_set = {medoid};  // Start with the initial node
    set<int> V;                  // Set to store visited nodes
    vector<int> result;          // To store the k nearest neighbors
    set<pair<int, float>> L_set_euclidean = {{medoid, 0.0}};  // To store the distances of nodes in L_set
    set<int> L_V = {medoid};     // Stores nodes in L_set not yet in V
    
    for (size_t i = 0; i < graph.nodes_array.size(); ++i) {
        const auto& node = graph.nodes_array[i];
        if (node.filter == filter) {
            L_set.insert(i);
            float distance = euclideanDistance(graph.nodes_array[i].point, graph.nodes_array[xq].point);
            L_set_euclidean.insert({i, distance});
        }
    }

   

    // Start the search loop
    while (!L_V.empty() && bla == 1) {
        float dis;
        float min_distance = numeric_limits<float>::max();
        int p_star = -1;

        // Find the closest node in L_V to the query point
        for (int p : L_V) {
            dis = euclideanDistance(graph.nodes_array[p].point, graph.nodes_array[xq].point);
            if (dis < min_distance) {
                min_distance = dis;
                p_star = p;
            }
        }

        // Mark p_star as visited and add it to V
        V.insert(p_star);

        // Check if p_star has any neighbors
        if (graph.nodes_array[p_star].edges.empty()) {
            cout << "No edges" << endl;
            continue;
        }
        cout << "Got out of the loop" << endl;


        // Add neighbors of p_star to L_set and to L_set_euclidean
        for (int neighbor : graph.nodes_array[p_star].edges) {
            if (V.find(neighbor) == V.end() && graph.nodes_array[neighbor].filter == filter) {
                L_set.insert(neighbor);
                float distance = euclideanDistance(graph.nodes_array[neighbor].point, graph.nodes_array[xq].point);
                L_set_euclidean.insert({neighbor, distance});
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

    if (bla == 0) {
        return {result, L_set};
    }
    cout << "Returning result" << endl;
    return {result, V};
}
