#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
#include </home/users/sdi2100133/project1/include/main.hpp>
// #include </home/users/sdi2100172/pro/project1/include/main.hpp>
#include <set>
#include <time.h>  // For time function
#include <stdio.h>
#include <omp.h>  // OpenMP for parallelization
#include <limits>  // For std::numeric_limits


using namespace std;



// Function to read all vectors from the fvecs file
// Function to read all vectors from the fvecs file
vector<vector<float>> fvecs_read(const string& filename) {
    ifstream file(filename, ios::binary);

    if (!file.is_open()) {
        cerr << "I/O error: Unable to open the file " << filename << endl;
        return {};
    }

    // Read the vector size (the dimension 'd')
    int d;
    file.read(reinterpret_cast<char*>(&d), sizeof(int));
    int vecSizeInBytes = sizeof(int) + d * sizeof(float);

    // Get the number of vectors in the file
    file.seekg(0, ios::end);
    streampos fileSize = file.tellg();
    int totalVectors = fileSize / vecSizeInBytes;

    // Move the file pointer back to the beginning to start reading vectors
    file.seekg(0, ios::beg);

    // Prepare the output vector
    vector<vector<float>> vectors(totalVectors, vector<float>(d));

    // Read all vectors
    for (int i = 0; i < totalVectors; ++i) {
        // Skip the first int (the dimension of each vector)
        file.seekg(sizeof(int), ios::cur);

        // Read the vector of floats
        file.read(reinterpret_cast<char*>(vectors[i].data()), d * sizeof(float));
    }

    

    // Close the file and return the vectors
    file.close();
    
    return vectors;
}


vector<vector<int>> ivecs_read(const string& filename) {
    ifstream file(filename, ios::binary);

    if (!file.is_open()) {
        cerr << "I/O error: Unable to open the file " << filename << endl;
        return {};
    }

    // Read the vector size (the dimension 'd')
    int d;
    file.read(reinterpret_cast<char*>(&d), sizeof(int));
    int vecSizeInBytes = sizeof(int) + d * sizeof(int);

    // Get the number of vectors in the file
    file.seekg(0, ios::end);
    streampos fileSize = file.tellg();
    int totalVectors = fileSize / vecSizeInBytes;

    // Move the file pointer back to the beginning to start reading vectors
    file.seekg(0, ios::beg);

    // Prepare the output vector
    vector<vector<int>> vectors(totalVectors, vector<int>(d));

    // Read all vectors
    for (int i = 0; i < totalVectors; ++i) {
        // Skip the first int (the dimension of each vector)
        file.seekg(sizeof(int), ios::cur);

        // Read the vector of ints
        file.read(reinterpret_cast<char*>(vectors[i].data()), d * sizeof(int));
    }

    // Close the file and return the vectors
    file.close();
    
    return vectors;
}



Graph random_vamana(vector<vector<float>> vectors, int R) {
    // Create a graph with the given number of nodes, out-degree, and dimension
    Graph graph(vectors.size(), R, vectors[0].size());

    // Populate the graph with the vectors
    for (size_t i = 0; i < vectors.size(); ++i) {
        graph.nodes_array[i].point = vectors[i];
    }

    // Populate the graph with edges
    for (size_t i = 0; i < vectors.size(); ++i) {
        // Create a set to store unique indices
        set<int> unique_indices;

        // Add random unique indices to the set until it contains R elements
        while (static_cast<int>(unique_indices.size()) < R) {
            int random_index = rand() % vectors.size();
            if (random_index != static_cast<int>(i)) { // Ensure the index is not the current node
                unique_indices.insert(random_index);
            }
        }

        // Convert the set to a vector and assign it to the edges of the current node
        graph.nodes_array[i].edges = set<int>(unique_indices.begin(), unique_indices.end());
    }
    // printGraph(graph);
    return graph;
}

// // Function to calculate the medoid of the graph
// int findMedoid(const Graph& graph) {
//     int num_nodes = graph.number_of_nodes;
//     vector<float> distance_sums(num_nodes, 0.0);  // Store sum of distances for each node
//     int medoid_index = -1;                         // Index of the medoid
//     float min_distance_sum = numeric_limits<float>::max();  // Initialize to a very large number

//     // // Parallelize the computation of distance sums using OpenMP
//     // #pragma omp parallel for reduction(+:sum)
//     for (int i = 0; i < num_nodes; ++i) {
//         float sum = 0.0;
//         for (int j = 0; j < num_nodes; ++j) {
//             if (i == j) {  // Skip distance from node to itself
//                 continue;
//             }
//             sum += euclideanDistance(graph.nodes_array[i].point, graph.nodes_array[j].point);
//         }
//         distance_sums[i] = sum;
//     }

//     // Find the node with the smallest sum of distances (the medoid)
//     for (int i = 0; i < num_nodes; ++i) {
//         if (distance_sums[i] < min_distance_sum) {
//             min_distance_sum = distance_sums[i];
//             medoid_index = i;
//         }
//     }

//     return medoid_index;
// }




// Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha) {
    int num_nodes = graph.number_of_nodes;

    // Initialize with a given medoid (or compute if necessary)
    int s = findMedoid(graph); // 8736;
    vector<int> perm = Ran_permutation(num_nodes);

    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        cout << i << endl;
        cout << endl;        // Run GreedySearch for neighbors and capture the visited nodes
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, graph.nodes_array[node].point, 100, L, s);

        // Prune the neighbor list of the current node
        RobustPrune(graph, node, visited_nodes, alpha, R);

        // Refine neighbors for each node in the pruned set
        for (int neighbor : graph.nodes_array[node].edges) {
            set<int> combo = {node};
            combo.insert(graph.nodes_array[neighbor].edges.begin(), graph.nodes_array[neighbor].edges.end());

            // Apply RobustPrune if the combo size exceeds the threshold
            if (static_cast<int>(combo.size()) > R) {
                RobustPrune(graph, neighbor, combo, alpha, R);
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

void testVamanaIndexing() {
    string inputFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_base.fvecs";  // Path to the .fvecs file
    string queryFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_query.fvecs";  // Path to the .fvecs file
    string groundTruthFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_groundtruth.ivecs";  // Path to the .ivecs file
    // Read the vectors from the files
    vector<vector<float>> vectors = fvecs_read(inputFile);
    vector<vector<float>> query_vectors = fvecs_read(queryFile);
    vector<vector<int>> ground_truth = ivecs_read(groundTruthFile);

    // Create a random Vamana graph with R = 20
    Graph graph = random_vamana(vectors, 15);

    // Perform Vamana Indexing
    int L = 150;
    // Start measuring time
    clock_t start_time = clock();

    VamanaIndexing(graph, L, 15, 1.2);

    // Stop measuring time
    clock_t end_time = clock();

    // Calculate the elapsed time in seconds
    double elapsed_time = double(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the elapsed time
    cout << "VamanaIndexing took " << elapsed_time << " seconds." << endl;

    // Test the graph with query vectors and compare with ground truth
    int correct_count = 0;
    int total_queries = query_vectors.size();
    int k = 100;  // Number of nearest neighbors to find

    for (size_t i = 0; i < query_vectors.size(); ++i) {
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, query_vectors[i], k, L, 8736);

        // Count how many of the nearest neighbors match the ground truth
        int match_count = 0;
        for (size_t j = 0; j < nearest_neighbors.size(); ++j) {
            int neighbor = nearest_neighbors[j];
            for (size_t k = 0; k < ground_truth[i].size(); ++k) {
                if (ground_truth[i][k] == neighbor) {
                    match_count++;
                    break;
                }
            }
        }

        // Print the number of correct neighbors for this query
        cout << "Query " << i << ": " << match_count << " out of " << k << " are correct." << endl;

        // If more than 90% of the neighbors match, consider it correct
        if (match_count >= 0.9 * k) {
            correct_count++;
        }
    }

    // Print the overall accuracy
    double accuracy = (static_cast<double>(correct_count) / total_queries) * 100.0;
    cout << "Accuracy of Vamana Indexing: " << accuracy << "%" << endl;
}

int main() {
    testVamanaIndexing();
    return 0;
}