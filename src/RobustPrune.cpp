
#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
// #include </home/users/sdi2100172/pro/project1/include/main.hpp>
#include </home/users/sdi2100133/project1/include/main.hpp>
using namespace std;

void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R) {
    set<int> N_out_p = graph.nodes_array[p].edges; // Initialize N_out_p with the out-neighbors of p
    V.insert(N_out_p.begin(), N_out_p.end()); // Initialize V with the out-neighbors of p
    V.erase(p); // Remove p from V

    N_out_p.clear();

    while (!V.empty()) { // While V is not empty
        int p_star = -1;  // Initialize p_star
        float min_dis = numeric_limits<float>::max();

        // Find the closest node (p_star) to the query node p
        for (int candidate : V) {
            float dis = euclideanDistance(graph.nodes_array[p].point, graph.nodes_array[candidate].point);
            if (dis < min_dis) {
                min_dis = dis;
                p_star = candidate;
            }
        }

        N_out_p.insert(p_star); // Add closest node to N_out_p

        // Stop if out-neighbors of p reach limit R
        if (static_cast<int>(N_out_p.size()) == R) break;

        vector<int> nodes_to_erase;

        // For each candidate in V, check alpha distance condition for removal
        for (int candidate : V) {
            if (candidate != p_star) {
                float dis_p_candidate = euclideanDistance(graph.nodes_array[p].point, graph.nodes_array[candidate].point);
                float dis_p_star_candidate = euclideanDistance(graph.nodes_array[p_star].point, graph.nodes_array[candidate].point);

                if (alpha * dis_p_star_candidate <= dis_p_candidate) {
                    nodes_to_erase.push_back(candidate);
                }
            }
        }

        // Batch remove nodes from V based on condition
        for (int node : nodes_to_erase) {
            V.erase(node);
        }

        // Remove p_star from V after processing
        V.erase(p_star);
    }

    graph.nodes_array[p].edges = N_out_p; // Update graph with pruned neighbors
}

