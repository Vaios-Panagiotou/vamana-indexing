#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <algorithm>
#include <random>
#include <thread>
#include <mutex>
#include "main.hpp" // Assume this includes necessary classes like Graph
#include <unordered_set>

using namespace std;

pair<unordered_map<float, int>, Graph> StitchedVamanaIndexing(Graph& graph, float alpha, int L_small, int R_small, int R_stitched, vector<vector<float>> base_distances) {
    int num_nodes = graph.number_of_nodes;
    MultiGraph multiGraph(0, 0, 0, graph.dimension);

    // Step 1: Calculate medoids for each filter
    unordered_map<float, int> medoids = FindMedoid(graph, 1);
    unordered_map<float, vector<int>> label_sets = graph.filters_to_points;

    mutex mtx; // Mutex for thread safety
    mutex graph_mutex; // Mutex for graph modifications

    // Step 2: Create subgraphs and run Vamana Indexing
    vector<thread> threads;
    size_t max_threads = thread::hardware_concurrency();
    size_t active_threads = 0;

    for (const auto& [filter, nodes] : label_sets) {
        threads.emplace_back([&, filter, nodes]() {
            int new_r = R_small;

            Graph subgraph(nodes.size(), R_small, graph.dimension);
            for (size_t i = 0; i < nodes.size(); ++i) {
                int node = nodes[i];
                subgraph.nodes_array[i].point = graph.nodes_array[node].point;
                subgraph.nodes_array[i].filter = graph.nodes_array[node].filter;
                subgraph.nodes_array[i].prev_index = graph.nodes_array[node].prev_index;
            }

            if (subgraph.nodes_array.size() <= static_cast<size_t>(R_small)) {
                new_r = subgraph.nodes_array.size() - 1; // If only one node, do not modify the graph
            } else {
                new_r = R_small;
            }
            modifyGraphWithRandomEdges(subgraph, new_r); // Add random edges to the subgraph

            int medoid = findMedoid_old(subgraph);  // Get index of medoid for this filter;
            VamanaIndexing(subgraph, L_small, new_r, alpha, medoid, base_distances);

            // Add subgraph to MultiGraph
            {
                lock_guard<mutex> lock(mtx);
                multiGraph.addSubgraph(subgraph);
            }
        });

        // Limit the number of active threads
        if (++active_threads >= max_threads) {
            for (auto& t : threads) {
                t.join();
            }
            threads.clear();
            active_threads = 0;
        }
    }

    // Join all threads
    for (auto& t : threads) {
        t.join();
    }

    // Merge nodes from all subgraphs into the mergedGraph
    for (const auto& subgraph : multiGraph.subgraphs) {
        for (int i = 0; i < subgraph.number_of_nodes; ++i) {
            int node = subgraph.nodes_array[i].prev_index;
            for (int neighbor : subgraph.nodes_array[i].edges) {
                int neighbor_old_index = subgraph.nodes_array[neighbor].prev_index;
                {
                    lock_guard<mutex> lock(graph_mutex);
                    graph.nodes_array[node].edges.insert(neighbor_old_index);
                }
            }
        }
    }

    // Step 4: Prune the stitched graph
    for (int v = 0; v < graph.number_of_nodes; ++v) {
        set<int> neighbors = graph.nodes_array[v].edges;
        // Avoid excessive pruning during stitching
        {
            lock_guard<mutex> lock(graph_mutex);
            FilteredRobustPrune(graph, v, neighbors, alpha, R_stitched);
        }
    }

    return {medoids, graph};
}
