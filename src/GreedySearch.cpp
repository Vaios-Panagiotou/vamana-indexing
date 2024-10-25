#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include </home/users/sdi2100133/project1/include/main.hpp>
using namespace std;
#include <queue>
pair<vector<int>, set<int>> GreedySearch(const Graph& graph, const vector<float>& xq, int k, int L,int medoid) {
    set<int> L_set = {medoid};  // Start with the initial node (e.g., node 0)
    set<int> V;            // Set to store visited nodes
    vector<int> result;    // To store the k nearest neighbors
    vector<pair<int, float>> distances;  // To store distances of visited nodes

    // Start the search loop
    while (!includes(V.begin(), V.end(), L_set.begin(), L_set.end())) {
        // Find the closest unvisited node from L_set
        int p_star = -1;  // Initialize p_star
        float min_dis = numeric_limits<float>::max();

        // Find the closest node (p_star) to the query xq that is not in V
        for (int p : L_set) {
            if (V.find(p) == V.end()) {  // Only consider unvisited nodes
                float dis = euclideanDistance(graph.nodes_array[p].point, xq);
                if (dis < min_dis) {
                    min_dis = dis;
                    p_star = p;
                }
            }
        }

        // If p_star is -1, it means there are no unvisited nodes left in L_set, so we break the loop
        if (p_star == -1) {
            break;
        }

        // Mark p_star as visited and add to V
        V.insert(p_star);

        // Expand search by adding p_star's neighbors to L_set if they are not already in V
        for (int neighbor : graph.nodes_array[p_star].edges) {
            if (V.find(neighbor) == V.end()) {  // Only add unvisited neighbors
                L_set.insert(neighbor);
            }
        }

        // Prune L_set to retain only the closest L points if it exceeds L
        if (static_cast<int>(L_set.size()) > L) {
            // Clear distances and recalculate for all nodes in L_set
            distances.clear();
            for (int node : L_set) {
                float dis = euclideanDistance(graph.nodes_array[node].point, xq);
                distances.push_back({node, dis});
            }

            // Sort distances and keep the closest L nodes in L_set
            sort(distances.begin(), distances.end(), [](const pair<int, float>& a, const pair<int, float>& b) {
                return a.second < b.second;
            });

            // Clear L_set and retain only the closest L nodes
            L_set.clear();
            for (int i = 0; i < L && i < static_cast<int>(distances.size()); ++i) {
                L_set.insert(distances[i].first);
            }
        }
    }

    // After the search loop, clear distances for k-nearest from L_set
    distances.clear();
    for (int node : L_set) {
        float dis = euclideanDistance(graph.nodes_array[node].point, xq);
        distances.push_back({node, dis});
    }

    // Sort distances and select the k closest nodes from L_set
    sort(distances.begin(), distances.end(), [](const pair<int, float>& a, const pair<int, float>& b) {
        return a.second < b.second;
    });

    // Fill the result with the k closest nodes from L_set
    for (int i = 0; i < k && i < static_cast<int>(distances.size()); ++i) {
        result.push_back(distances[i].first);
    }

    // Return the k nearest neighbors and the set of visited nodes
    return {result, V};
}


        




















// pair<vector<int>, set<int>> GreedySearch(const Graph& graph, const vector<float>& xq, int k, int L) {
//     set<int> L_set = {0}; // Start from node s
//     set<int> V;
//     vector<int> result;
//     priority_queue<pair<float, int>, vector<pair<float, int>>, greater<pair<float, int>>> distances;

//     while (!L_set.empty()) {
//         int p_star = *L_set.begin(); // Start with the first node in L_set
//         float min_dis = euclideanDistance(graph.nodes_array[p_star].point, xq);

//         for (int p : L_set) {
//             if (V.find(p) == V.end()) { // Only consider unvisited nodes
//                 float dis = euclideanDistance(graph.nodes_array[p].point, xq);
//                 if (dis < min_dis) {
//                     min_dis = dis;
//                     p_star = p;
//                 }
//             }
//         }

//         L_set.erase(p_star);
//         V.insert(p_star);

//         // Add p_star to the result set if we haven't reached k nearest neighbors
//         if (static_cast<int>(result.size()) < k) {
//             result.push_back(p_star);
//         }

//         // Expand search by adding p_star's neighbors to L_set
//         for (int neighbor : graph.nodes_array[p_star].edges) {
//             if (V.find(neighbor) == V.end()) { // Only add unvisited neighbors
//                 L_set.insert(neighbor);
//                 distances.push({euclideanDistance(graph.nodes_array[neighbor].point, xq), neighbor});
//             }
//         }

//         // Prune L_set to retain only the closest L points
//         while (static_cast<int>(distances.size()) > L) {
//             distances.pop();
//         }

//         // Update L_set with the remaining nodes from the priority queue
//         L_set.clear();
//         while (!distances.empty()) {
//             L_set.insert(distances.top().second);
//             distances.pop();
//         }
//     }

//     return {result, V};
// }