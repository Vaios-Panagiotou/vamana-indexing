#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include "main.hpp"
#include <set>
#include <time.h>  // For time function
#include <stdio.h>
#include <limits>  // For std::numeric_limits
#include <thread>
#include <mutex>

using namespace std;

mutex graph_mutex; // Mutex to protect shared resources

// Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha, int s) {
    int num_nodes = graph.number_of_nodes;

    // Initialize with a given medoid (or compute if necessary)
    vector<int> perm = Ran_permutation(num_nodes);

    // Function to process a range of nodes
    auto process_nodes = [&](int start, int end) {
        for (int i = start; i < end; ++i) {
            int node = perm[i];

            // Run GreedySearch for neighbors and capture the visited nodes
            auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, node, 100, L, s, false);

            // Lock and prune the neighbor list of the current node
            {
                lock_guard<mutex> lock(graph_mutex);
                RobustPrune(graph, node, visited_nodes, alpha, R);
            }

            // Refine neighbors for each node in the pruned set
            for (int neighbor : graph.nodes_array[node].edges) {
                set<int> combined_neighbors = {node};
                combined_neighbors.insert(graph.nodes_array[neighbor].edges.begin(), graph.nodes_array[neighbor].edges.end());

                // Lock and apply RobustPrune if the combined_neighbors size exceeds the threshold
                {
                    lock_guard<mutex> lock(graph_mutex);
                    if (static_cast<int>(combined_neighbors.size()) > R) {
                        RobustPrune(graph, neighbor, combined_neighbors, alpha, R);
                    } else {
                        // Add the current node if not already present in the neighbor's list
                        if (find(graph.nodes_array[neighbor].edges.begin(),
                                 graph.nodes_array[neighbor].edges.end(), node) == graph.nodes_array[neighbor].edges.end()) {
                            graph.nodes_array[neighbor].edges.insert(node);
                        }
                    }
                }
            }
        }
    };

    // Determine the number of threads to use
    int num_threads = thread::hardware_concurrency();
    vector<thread> threads;
    int nodes_per_thread = num_nodes / num_threads;

    // Launch threads to process nodes
    for (int t = 0; t < num_threads; ++t) {
        int start = t * nodes_per_thread;
        int end = (t == num_threads - 1) ? num_nodes : start + nodes_per_thread;
        threads.emplace_back(process_nodes, start, end);
    }

    // Join threads
    for (auto &t : threads) {
        t.join();
    }
}