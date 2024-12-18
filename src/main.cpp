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
#include <cmath>   // For log function
#include <unistd.h>
#include <limits.h>
#include <filesystem>
#include "json.hpp"
namespace fs = std::filesystem;

using namespace std;

fs::path getExecutableDir() {
    // Get the path of the running executable
    fs::path exePath = fs::current_path();
    return exePath;
}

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

// void testVamanaIndexing(int R, int L, float alpha, int k) {


//     /////////////////////////////       CHANGE THOSE FILE PATHS TO YOUR LIKING      //////////////////////////////////////////////////
//     fs::path base_dir = getExecutableDir() / "data/siftsmall"; // Adjust based on where you expect files

//     fs::path inputFile = base_dir / "siftsmall_base.fvecs";
//     fs::path queryFile = base_dir / "siftsmall_query.fvecs";
//     fs::path groundTruthFile = base_dir / "siftsmall_groundtruth.ivecs";

//     ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



//     // Read the vectors from the files
    
//     cout << "===== Starting Vamana Indexing Test =====" << endl;

//     // Step 1: Read vectors from files
//     cout << "[INFO] Reading vectors from base file: " << inputFile << endl;
//     vector<vector<float>> vectors = fvecs_read(inputFile);
//     cout << "[INFO] Number of base vectors: " << vectors.size() << endl;

//     cout << "[INFO] Reading vectors from query file: " << queryFile << endl;
//     vector<vector<float>> query_vectors = fvecs_read(queryFile);
//     cout << "[INFO] Number of query vectors: " << query_vectors.size() << endl;

//     cout << "[INFO] Reading ground truth from file: " << groundTruthFile << endl;
//     vector<vector<int>> ground_truth = ivecs_read(groundTruthFile);
//     cout << "[INFO] Number of ground truth entries: " << ground_truth.size() << endl;

//     // Create a random Vamana graph 

//     cout << "\n[INFO] Creating random Vamana graph with R = " << R << " ..." << endl;
    
//     Graph graph = random_vamana(vectors, R);
//     cout << "[INFO] Graph created with " << graph.number_of_nodes << " nodes." << endl;

 
//     cout << "\n[INFO] Starting VamanaIndexing with L = " << L << " ..." << endl;
//     clock_t start_time = clock();
//     int medoid = findMedoid(graph);
//     VamanaIndexing(graph, L, R, alpha,medoid);
//     clock_t end_time = clock();
//     double elapsed_time = double(end_time - start_time) / CLOCKS_PER_SEC;
//     cout << "[INFO] VamanaIndexing completed in " << elapsed_time << " seconds." << endl;

//     // Print the number of nodes and edges in the graph
//     int total_edges = 0;
//     for (const auto& node : graph.nodes_array) {
//         total_edges += node.edges.size();
//     }
//     double average_edges_per_node = static_cast<double>(total_edges) / graph.number_of_nodes;
//     cout << "\n[INFO] Graph has " << total_edges << " total edges." << endl;
//     cout << "[INFO] Average number of edges per node: " << average_edges_per_node << endl;
//     // Print the average number of edges per node
//     precomputeQueryDistances(graph, query_vectors);
//     // Test the graph with query vectors and compare with ground truth
//     int correct_count = 0;
//     int total_queries = query_vectors.size();

//     for (size_t i = 0; i < query_vectors.size(); ++i) {
//         auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, i, k, L,medoid,true);
//         cout << "\n[Query " << i + 1 << "] Finding " << k << " nearest neighbors..." << endl;

//         // Count how many of the nearest neighbors match the ground truth
//         int match_count = 0;
//         for (size_t j = 0; j < nearest_neighbors.size(); ++j) {
//             int neighbor = nearest_neighbors[j];
//             for (size_t k = 0; k < ground_truth[i].size(); ++k) {
//                 if (ground_truth[i][k] == neighbor) {
//                     match_count++;
//                     break;
//                 }
//             }
//         }

//         // Print the number of correct neighbors for this query
//         cout << "[Query " << i + 1 << "] Correct matches: " << match_count << " out of " << k << endl;

//         // If more than 90% of the neighbors match, consider it correct
//         if (match_count >= 0.9 * k) {
//             correct_count++;
//         }
//     }

//     // Print the overall accuracy
//     double accurac2y = (static_cast<double>(correct_count) / total_queries) * 100.0;
//     cout << "Accuracy of Vamana Indexing: " << accurac2y << "%" << endl;
//     // Final accuracy report
//     double accuracy = (static_cast<double>(correct_count) / query_vectors.size()) * 100.0;
//     cout << "\n===== Vamana Indexing Test Summary =====" << endl;
//     cout << "Total Queries: " << query_vectors.size() << endl;
//     cout << "Accuracy: " << accuracy << "%" << endl;
//     cout << "===== End of Test =====" << endl;
// }
std::pair<Graph, int> runVamanaIndexing(const std::vector<std::vector<float>>& base_vectors, int R, int L, float alpha) {
    std::cout << "[INFO] Starting Vamana Indexing..." << std::endl;

    // Step 1: Create a random Vamana graph
    std::cout << "[INFO] Creating random Vamana graph with R = " << R << " ..." << std::endl;
    Graph graph = random_vamana(base_vectors, R);
    std::cout << "[INFO] Graph created with " << graph.number_of_nodes << " nodes." << std::endl;

    // Step 2: Perform Vamana Indexing
    auto start = std::chrono::high_resolution_clock::now();
    int medoid = findMedoid(graph);
    VamanaIndexing(graph, L, R, alpha, medoid);
    auto end = std::chrono::high_resolution_clock::now();

    // Execution time
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "[INFO] Vamana Indexing completed in " << elapsed.count() << " seconds." << std::endl;

    // Graph statistics
    int total_edges = 0;
    for (const auto& node : graph.nodes_array) {
        total_edges += node.edges.size();
    }
    double avg_edges = static_cast<double>(total_edges) / graph.number_of_nodes;

    std::cout << "[INFO] Graph has " << total_edges << " total edges." << std::endl;
    std::cout << "[INFO] Average number of edges per node: " << avg_edges << std::endl;

    return {graph, medoid};
}

void evaluateGroundTruth(Graph& graph, const std::vector<std::vector<float>>& query_vectors, 
                         const std::vector<std::vector<int>>& ground_truth, int L, int k, int medoid) {
    std::cout << "[INFO] Starting Ground Truth Evaluation..." << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    int correct_count = 0;
    int total_queries = query_vectors.size();
    // precomputeQueryDistances(graph, query_vectors);
    for (size_t i = 0; i < query_vectors.size(); ++i) {
        if (i % (total_queries / 10) == 0 && i != 0) {
            std::cout << "[INFO] " << (i * 100) / total_queries << "% of queries processed." << std::endl;
        }

        // Perform Greedy Search
        vector<float> distances = precomputeSingularQueryDistances(graph, query_vectors[i]);
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, i, k, L, medoid, true,distances);

        // Check accuracy
        std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
        std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

        std::vector<int> intersection;
        std::set_intersection(ground_truth_set.begin(), ground_truth_set.end(),
                              nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
                              std::back_inserter(intersection));

        if (intersection.size() >= 0.9 * ground_truth_set.size()) {
            correct_count++;
        }
    }

    float accuracy = (static_cast<float>(correct_count) / total_queries) * 100.0;
    std::cout << "[INFO] Ground Truth Evaluation Complete." << std::endl;

    if (accuracy >= 90.0) {
        std::cout << "\033[32m[INFO] Accuracy: " << accuracy << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Accuracy: " << accuracy << "%\033[0m" << std::endl; // Red text
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;
}


void SaveGraph(const Graph& graph, const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error opening file for saving." << std::endl;
        return;
    }

    // Save graph size
    outFile.write(reinterpret_cast<const char*>(&graph.number_of_nodes), sizeof(graph.number_of_nodes));

    // Save nodes
    for (const Node& node : graph.nodes_array) {
        int point_size = node.point.size();
        outFile.write(reinterpret_cast<const char*>(&point_size), sizeof(point_size));
        outFile.write(reinterpret_cast<const char*>(node.point.data()), sizeof(float) * point_size);

        int edges_size = node.edges.size();
        outFile.write(reinterpret_cast<const char*>(&edges_size), sizeof(edges_size));
        for (int edge : node.edges) {
            outFile.write(reinterpret_cast<const char*>(&edge), sizeof(edge));
        }
    }



    outFile.close();
}





Graph LoadGraph(const std::string& filename, int graphSize, int dimension) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error opening file for loading." << std::endl;
        return Graph(0, 0, 0);
    }

    Graph graph(graphSize, 0, dimension);

    // Load graph size
    int num_nodes;
    inFile.read(reinterpret_cast<char*>(&num_nodes), sizeof(num_nodes));

    for (int i = 0; i < num_nodes; ++i) {
        Node node;
        int point_size, edges_size;

        inFile.read(reinterpret_cast<char*>(&point_size), sizeof(point_size));
        node.point.resize(point_size);
        inFile.read(reinterpret_cast<char*>(node.point.data()), sizeof(float) * point_size);

        inFile.read(reinterpret_cast<char*>(&edges_size), sizeof(edges_size));
        for (int j = 0; j < edges_size; ++j) {
            int edge;
            inFile.read(reinterpret_cast<char*>(&edge), sizeof(edge));
            node.edges.insert(edge);
        }

        graph.nodes_array[i] = node;
    }

    inFile.close();
    return graph;
}


int main() {
    // Read configuration from JSON file
    fs::path configFilePath = getExecutableDir() / "config.json";
    ifstream configFile(configFilePath);
    if (!configFile.is_open()) {
        cerr << "I/O error: Unable to open the configuration file " << configFilePath << endl;
        return 1;
    }

    nlohmann::json config;
    configFile >> config;
    configFile.close();

    int R = config["R"];
    int L = config["L"];
    float alpha = config["alpha"];
    int K = config["K"];

    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        cout << "[INFO] Current working directory: " << cwd << endl;
    } else {
        perror("getcwd() error");
    }

    if (L < K){//L should be greater than K
        cout << "L should be greater than K" << endl;
        return 1;
    }
    if (alpha < 1){//Alpha should be greater than 1
        cout << "Alpha should be greater than 1" << endl;
        return 1;
    }
    if (R < 13){//13 is the log(n) where n is the number of nodes(10000)
        cout << "R should be greater than log(n)" << endl;
        return 1;
    }

    fs::path base_dir = getExecutableDir() / "data/siftsmall";
    fs::path inputFile = base_dir / "siftsmall_base.fvecs";
    fs::path queryFile = base_dir / "siftsmall_query.fvecs";
    fs::path groundTruthFile = base_dir / "siftsmall_groundtruth.ivecs";
    ///////////////////////////////////////////////////////////////////////////////////////////////

    // Step 1: Read input data
    std::vector<std::vector<float>> base_vectors = fvecs_read(inputFile);
    std::vector<std::vector<float>> query_vectors = fvecs_read(queryFile);
    std::vector<std::vector<int>> ground_truth = ivecs_read(groundTruthFile);

    // Step 2: Run Vamana Indexing
    auto [graph, medoid] = runVamanaIndexing(base_vectors, R, L, alpha);
    std::string filename = "saved_graph.bin";
    // Step 3: Save Graph
    SaveGraph(graph, filename);
    cout << "[INFO] Graph saved to file." << endl;
    // Step 3.5: Load Graph (for testing purposes)
    Graph loadedGraph = LoadGraph(filename, base_vectors.size(), base_vectors[0].size());
    std::cout << "[INFO] Graph loaded from file with " << loadedGraph.number_of_nodes << " nodes." << std::endl;
    // Step 4: Evaluate Ground Truth
    evaluateGroundTruth(loadedGraph, query_vectors, ground_truth, L, K, medoid);

    return 0;

    // testVamanaIndexing(R,L,alpha,K);//Test the Vamana Indexing
    // return 0;
}