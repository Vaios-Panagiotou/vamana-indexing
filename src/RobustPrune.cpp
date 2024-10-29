
#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
// #include </home/users/sdi2100172/pro/project1/include/main.hpp>
#include </home/users/sdi2100133/project1/include/main.hpp>
using namespace std;

// void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R){
//     set<int> N_out_p = graph.nodes_array[p].edges;// Initialize N_out_p with the out-neighbors of p
//     V.insert(N_out_p.begin(), N_out_p.end()); // Initialize V with the out-neighbors of p
//     V.erase(p); // Remove p from V

//     N_out_p.clear();

//     while(!V.empty()){// While V is not empty
//         int p_star = -1;  // Initialize p_star
//         float min_dis = numeric_limits<float>::max();

//         // Find the closest node (p_star) to the query xq that is not in V
//         for (int candidates : V) {
//             if (V.find(p) == V.end()) {  // Only consider unvisited nodes
//                 float dis = euclideanDistance(graph.nodes_array[p].point, graph.nodes_array[candidates].point);
//                 if (dis < min_dis) {
//                     min_dis = dis;
//                     p_star = candidates;
//                 }
//             }
//         }
//         N_out_p.insert(p_star);

//         if (static_cast<int>(N_out_p.size())==R){// If the number of out-neighbors of p is equal to R, stop
//             break;
//         }

//         for (auto it = V.begin(); it != V.end();) {// For each p_prime in V
//             int p_prime = *it;  
//             if (p_prime == p_star) {
//                 ++it;
//                 continue;
//             }
//             float dis_p_p_prime = euclideanDistance(graph.nodes_array[p].point, graph.nodes_array[p_prime].point);// Calculate the distance between p and p_prime
//             float dis_p_star_p_prime = euclideanDistance(graph.nodes_array[p_star].point, graph.nodes_array[p_prime].point);// Calculate the distance between p_star and p_prime

//             // If α * distance(p_star, p_prime) <= distance(p, p_prime), remove p_prime from V
//             if (alpha * dis_p_star_p_prime <= dis_p_p_prime) {
//                 it = V.erase(it);
//             } else {
//                 ++it;
//             }
//         }

//         // Remove p_star from V as it has been added to the out-neighbors of p
//         V.erase(p_star);
        
//     }
//     graph.nodes_array[p].edges = N_out_p;
// }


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

