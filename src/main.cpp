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


void testVamanaIndexing() {
    string inputFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_base.fvecs";  // Path to the .fvecs file
    string queryFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_query.fvecs";  // Path to the .fvecs file
    string groundTruthFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_groundtruth.ivecs";  // Path to the .ivecs file
    // Read the vectors from the files
    cout << "===== Starting Vamana Indexing Test =====" << endl;

    // Step 1: Read vectors from files
    cout << "[INFO] Reading vectors from base file: " << inputFile << endl;
    vector<vector<float>> vectors = fvecs_read(inputFile);
    cout << "[INFO] Number of base vectors: " << vectors.size() << endl;

    cout << "[INFO] Reading vectors from query file: " << queryFile << endl;
    vector<vector<float>> query_vectors = fvecs_read(queryFile);
    cout << "[INFO] Number of query vectors: " << query_vectors.size() << endl;

    cout << "[INFO] Reading ground truth from file: " << groundTruthFile << endl;
    vector<vector<int>> ground_truth = ivecs_read(groundTruthFile);
    cout << "[INFO] Number of ground truth entries: " << ground_truth.size() << endl;

    // Create a random Vamana graph with R = 20
    int R = 16;
    cout << "\n[INFO] Creating random Vamana graph with R = " << R << " ..." << endl;
    Graph graph = random_vamana(vectors, R);
    cout << "[INFO] Graph created with " << graph.number_of_nodes << " nodes." << endl;

    int L = 150;
    cout << "\n[INFO] Starting VamanaIndexing with L = " << L << " ..." << endl;
    clock_t start_time = clock();
    VamanaIndexing(graph, L, R, 1.2);
    clock_t end_time = clock();
    double elapsed_time = double(end_time - start_time) / CLOCKS_PER_SEC;
    cout << "[INFO] VamanaIndexing completed in " << elapsed_time << " seconds." << endl;

    // Print the number of nodes and edges in the graph
    int total_edges = 0;
    for (const auto& node : graph.nodes_array) {
        total_edges += node.edges.size();
    }
    double average_edges_per_node = static_cast<double>(total_edges) / graph.number_of_nodes;
    cout << "\n[INFO] Graph has " << total_edges << " total edges." << endl;
    cout << "[INFO] Average number of edges per node: " << average_edges_per_node << endl;
    // Print the average number of edges per node

    // Test the graph with query vectors and compare with ground truth
    int correct_count = 0;
    int total_queries = query_vectors.size();
    int k = 100;  // Number of nearest neighbors to find

    for (size_t i = 0; i < query_vectors.size(); ++i) {
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, query_vectors[i], k, L, 8736);
        cout << "\n[Query " << i + 1 << "] Finding " << k << " nearest neighbors..." << endl;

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
        cout << "[Query " << i + 1 << "] Correct matches: " << match_count << " out of " << k << endl;

        // If more than 90% of the neighbors match, consider it correct
        if (match_count >= 0.9 * k) {
            correct_count++;
        }
    }

    // Print the overall accuracy
    double accurac2y = (static_cast<double>(correct_count) / total_queries) * 100.0;
    cout << "Accuracy of Vamana Indexing: " << accurac2y << "%" << endl;
    // Final accuracy report
    double accuracy = (static_cast<double>(correct_count) / query_vectors.size()) * 100.0;
    cout << "\n===== Vamana Indexing Test Summary =====" << endl;
    cout << "Total Queries: " << query_vectors.size() << endl;
    cout << "Accuracy: " << accuracy << "%" << endl;
    cout << "===== End of Test =====" << endl;
}

int main() {
    testVamanaIndexing();
    return 0;
}