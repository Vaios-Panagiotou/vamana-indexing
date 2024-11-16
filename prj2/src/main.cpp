#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>
#include "main.hpp"
#include <algorithm>
#include <filesystem>
namespace fs = std::filesystem;

using namespace std;

fs::path getExecutableDir() {
    // Get the path of the running executable
    fs::path exePath = fs::current_path();
    return exePath;
}

void convertGroundTruthBinaryToText(const std::string& binaryFilename, const std::string& textFilename) {
    std::ifstream binaryFile(binaryFilename, std::ios::binary);
    std::ofstream textFile(textFilename);

    if (!binaryFile.is_open()) {
        std::cerr << "Failed to open binary file: " << binaryFilename << std::endl;
        return;
    }

    if (!textFile.is_open()) {
        std::cerr << "Failed to open text file: " << textFilename << std::endl;
        return;
    }

    // Read the number of queries and k
    uint32_t num_queries, k;
    binaryFile.read(reinterpret_cast<char*>(&num_queries), sizeof(uint32_t));
    binaryFile.read(reinterpret_cast<char*>(&k), sizeof(uint32_t));

    textFile << "Number of Queries: " << num_queries << std::endl;
    textFile << "Number of Neighbors (k): " << k << std::endl;

    // Read each query's k nearest neighbors
    for (uint32_t i = 0; i < num_queries; ++i) {
        textFile << "Query " << i + 1 << " Nearest Neighbors: ";
        for (uint32_t j = 0; j < k; ++j) {
            uint32_t neighbor_index;
            binaryFile.read(reinterpret_cast<char*>(&neighbor_index), sizeof(uint32_t));
            textFile << neighbor_index << " ";
        }
        textFile << std::endl;
    }

    binaryFile.close();
    textFile.close();

    std::cout << "Ground truth conversion complete. Output written to " << textFilename << std::endl;
}

void convertBinaryToText(const string& binaryFilename, const string& textFilename, int vector_num_dimension = 100) {
    ifstream binaryFile(binaryFilename, ios::binary);
    ofstream textFile(textFilename);

    if (!binaryFile.is_open()) {
        cerr << "Failed to open binary file: " << binaryFilename << endl;
        return;
    }

    if (!textFile.is_open()) {
        cerr << "Failed to open text file: " << textFilename << endl;
        return;
    }

    uint32_t num_vectors;
    binaryFile.read(reinterpret_cast<char*>(&num_vectors), sizeof(uint32_t));

    textFile << "Number of vectors: " << num_vectors << endl;

    for (uint32_t i = 0; i < num_vectors; ++i) {
        float C, T;
        vector<float> features(vector_num_dimension);

        // Read the categorical label (C) and timestamp (T)
        binaryFile.read(reinterpret_cast<char*>(&C), sizeof(float));
        binaryFile.read(reinterpret_cast<char*>(&T), sizeof(float));

        // Read the 100-dimensional feature vector
        for (int j = 0; j < vector_num_dimension; ++j) {
            binaryFile.read(reinterpret_cast<char*>(&features[j]), sizeof(float));
        }

        // Write to text file in a readable format
        textFile << "Vector " << i + 1 << ":" << endl;
        textFile << "Label (C): " << C << endl;
        textFile << "Timestamp (T): " << T << endl;
        textFile << "Features: ";
        for (float feature : features) {
            textFile << fixed << setprecision(6) << feature << " ";
        }
        textFile << endl << endl;
    }

    binaryFile.close();
    textFile.close();

    cout << "Conversion complete. Output written to " << textFilename << endl;
}


void printDummyData(const std::string& filename, const std::vector<std::vector<float>>& data, int vector_num_dimension = 100) {
    std::ofstream textFile(filename);
    
    if (!textFile.is_open()) {
        std::cerr << "Failed to open text file: " << filename << std::endl;
        return;
    }

    textFile << "Number of filtered queries (type 0 and 1): " << data.size() << std::endl;

    for (size_t i = 0; i < data.size(); ++i) {
        const auto& query = data[i];

        cout << endl;

        // Extract the query details
        float query_type = query[0];
        float v = query[1];
        float l = query[2];
        float r = query[3];
        
        // Write query details to file
        textFile << "Query " << i + 1 << ":" << std::endl;
        textFile << "Query Type: " << query_type << std::endl;
        textFile << "Categorical Attribute (v): " << v << std::endl;
        textFile << "Timestamp Attribute (l): " << l << std::endl;
        textFile << "Timestamp Attribute (r): " << r << std::endl;
        textFile << "Query Vector: ";

        // Print the query vector
        for (int j = 0; j < vector_num_dimension; ++j) {
            textFile << std::fixed << std::setprecision(6) << query[4 + j] << " ";
        }
        
        textFile << std::endl << std::endl;
    }

    textFile.close();
    std::cout << "Filtered queries written to " << filename << std::endl;
}


void GetGroundTruth(const vector<vector<float>>& nodes, const vector<vector<float>>& queries, vector<vector<uint32_t>>& gt, int k = 100) {
    gt.resize(queries.size());
    cout << "queries  size: " << queries.size() << endl;
    for (size_t i = 0; i < queries.size(); i++) {
        vector<pair<float, uint32_t>> distances;

        // Compute distance from the query to every data point
        for (size_t j = 0; j < nodes.size(); j++) {
            float distance = euclideanDistance(queries[i], nodes[j]);
            distances.push_back({distance, j});
        }

        // Sort distances and select the top k nearest neighbors
        sort(distances.begin(), distances.end());
        gt[i].resize(k);

        for (int n = 0; n < k; n++) {
            gt[i][n] = distances[n].second;
        }
    }
}


void GetGroundTruthWithFilters(const vector<vector<float>>& nodes, const vector<vector<float>>& queries, vector<vector<uint32_t>>& gt, int k = 100) {
    gt.resize(queries.size());
    cout << "queries size: " << queries.size() << endl;

    for (size_t i = 0; i < queries.size(); i++) {
        vector<pair<float, uint32_t>> distances;
        // Compute distance from the query to every data point
        for (size_t j = 0; j < nodes.size(); j++) {
            // Check if the filter matches

            if (static_cast<int>(queries[i][1]) == static_cast<int>(nodes[j][0])) {
            float distance = euclideanDistance(queries[i], nodes[j]);
            distances.push_back({distance, j});
            }
        }

        // Sort distances and select the top k nearest neighbors
        sort(distances.begin(), distances.end());
        
        // Resize the ground truth for the query to hold exactly k entries
        gt[i].resize(k, UINT32_MAX); // Use UINT32_MAX as a sentinel value if fewer than k neighbors are found

        for (int n = 0; n < min(k, static_cast<int>(distances.size())); n++) {
            gt[i][n] = distances[n].second;
        }
    }

    // Saving the results to a .bin file
    ofstream outFile("ground_truth.bin", ios::binary);
    if (!outFile) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    // Write the number of queries
    size_t numQueries = gt.size();
    outFile.write(reinterpret_cast<const char*>(&numQueries), sizeof(numQueries));

    // Write each ground truth vector (containing the indices)
    for (const auto& queryGT : gt) {
        size_t size = queryGT.size();
        outFile.write(reinterpret_cast<const char*>(&size), sizeof(size)); // Write size of the ground truth vector
        outFile.write(reinterpret_cast<const char*>(queryGT.data()), size * sizeof(uint32_t)); // Write the actual indices
    }

    outFile.close();
    cout << "Ground truth saved to ground_truth.bin" << endl;

    // Saving the results to a .txt file
    ofstream txtFile("ground_truth.txt");
    if (!txtFile) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    // Write the ground truth results to the text file
    txtFile << "Ground truth results:" << endl;
    for (size_t i = 0; i < gt.size(); ++i) {
        txtFile << "Query " << i + 1 << ": ";
        for (size_t j = 0; j < gt[i].size(); ++j) {
            if (gt[i][j] != UINT32_MAX) {
                txtFile << gt[i][j] << " ";
            }
        }
        txtFile << endl;
    }

    txtFile.close();
    cout << "Ground truth saved to ground_truth.txt" << endl;

    // Print the results
    cout << "Ground truth results:" << endl;
    for (size_t i = 0; i < gt.size(); ++i) {
        cout << "Query " << i + 1 << ": ";
        for (size_t j = 0; j < gt[i].size(); ++j) {
            if (gt[i][j] != UINT32_MAX) {
                cout << gt[i][j] << " ";
            }
        }
        cout << endl;
    }
}



void SaveGroundTruth(const std::vector<std::vector<uint32_t>>& gt, const std::string& filename) {
    std::ofstream outfile(filename, std::ios::binary);
    if (!outfile) {
        throw std::runtime_error("Could not open file for writing.");
    }

    uint32_t num_queries = gt.size();
    uint32_t k = gt[0].size(); // Assumes all query results have k neighbors

    // Write number of queries and k to the file
    outfile.write(reinterpret_cast<const char*>(&num_queries), sizeof(num_queries));
    outfile.write(reinterpret_cast<const char*>(&k), sizeof(k));

    // Write each ground truth list
    for (const auto& neighbors : gt) {
        outfile.write(reinterpret_cast<const char*>(neighbors.data()), k * sizeof(uint32_t));
    }

    outfile.close();
}

void testVamanaIndexing(int R, int L, float alpha, int k) {
    /////////////////////////////       CHANGE FILE PATHS AS NEEDED       //////////////////////////////////////////////////

    // const std::string inputFile = "/home/users/sdi2100133/project1/prj2/data/dummy-data.bin";
    // const std::string queryFile = "/home/users/sdi2100133/project1/prj2/data/dummy-queries.bin";
    // const std::string groundTruthFile = "/home/users/sdi2100133/project1/prj2/ground_truth.bin";

    fs::path base_dir = getExecutableDir() / "data"; // Adjust based on where you expect files

    fs::path inputFile = base_dir / "dummy-data.bin";
    fs::path queryFile = base_dir / "dummy-queries.bin";
    fs::path groundTruthFile = base_dir / "ground_truth.bin";
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Initialize graph for Vamana indexing
    std::cout << "===== Starting Vamana Indexing Test =====" << std::endl;

    // Step 1: Read vectors from files
    std::cout << "[INFO] Reading vectors from base file: " << inputFile << std::endl;
    std::vector<std::vector<float>> vectors;
    ReadBin(inputFile, 100, vectors); // Assume vectors have 100 dimensions
    std::cout << "[INFO] Number of base vectors: " << vectors.size() << std::endl;

    std::cout << "[INFO] Reading vectors from query file: " << queryFile << std::endl;
    std::vector<std::vector<float>> query_vectors;
    ReadQueryBin(queryFile, 104, query_vectors); // Assume queries have 104 dimensions
    std::cout << "[INFO] Number of query vectors: " << query_vectors.size() << std::endl;

    std::cout << "[INFO] Reading ground truth from file: " << groundTruthFile << std::endl;
    std::vector<std::vector<int>> ground_truth;
    ReadGroundTruthBin(groundTruthFile, ground_truth);
    std::cout << "[INFO] Number of ground truth entries: " << ground_truth.size() << std::endl;

    // Step 2: Build the graph for Vamana Indexing
    int num_nodes = vectors.size();
    int dimension = vectors[0].size(); // Assuming all vectors have the same dimension
    Graph graph(num_nodes, R, dimension);

    // Step 3: Populate graph nodes with vectors
    for (size_t i = 0; i < vectors.size(); ++i) {
        graph.nodes_array[i].point = std::vector<float>(vectors[i].begin() + 4, vectors[i].end());
        graph.nodes_array[i].filter = static_cast<int>(vectors[i][1]); // Assuming the first element is the filter
    }

    // Step 4: Perform filtered Vamana indexing
    std::cout << "[INFO] Starting Filtered Vamana Indexing..." << std::endl;
    FilteredVamanaIndexing(graph, alpha, L, R);

    // Step 5: Perform query and evaluate results
    int num_queries = query_vectors.size();
    int correct_count = 0;

    for (int i = 0; i < num_queries; ++i) {
        // Step 5a: Find the k nearest neighbors for the query vector
        int query_id = i;
        int query_filter = query_vectors[i][1]; // Set query filter as needed
        unordered_map<int, int> medoids = FindMedoid(graph,100);  // Sample size is set to 100, adjust as necessary
        std::cout << "[INFO] Processing query " << query_id << std::endl;
        cout << "Filter " << query_filter << endl;


        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter);

        // Step 5b: Check if the returned nearest neighbors match the ground truth
        std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
        std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

        if (ground_truth_set == nearest_neighbors_set) {
            correct_count++;
        }
    }

    // Step 6: Output the result of the test
    float accuracy = static_cast<float>(correct_count) / num_queries;
    std::cout << "[INFO] Vamana Indexing Test Accuracy: " << accuracy * 100.0f << "%" << std::endl;


    
}

void testStichedVamanaIndexing(int R, int L, float alpha, int k) {
    /////////////////////////////       CHANGE FILE PATHS AS NEEDED       //////////////////////////////////////////////////

    // const std::string inputFile = "/home/users/sdi2100133/project1/prj2/data/dummy-data.bin";
    // const std::string queryFile = "/home/users/sdi2100133/project1/prj2/data/dummy-queries.bin";
    // const std::string groundTruthFile = "/home/users/sdi2100133/project1/prj2/ground_truth.bin";

    fs::path base_dir = getExecutableDir() / "data"; // Adjust based on where you expect files

    fs::path inputFile = base_dir / "dummy-data.bin";
    fs::path queryFile = base_dir / "dummy-queries.bin";
    fs::path groundTruthFile = base_dir / "ground_truth.bin";
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Initialize graph for Vamana indexing
    std::cout << "===== Starting Vamana Indexing Test =====" << std::endl;

    // Step 1: Read vectors from files
    std::cout << "[INFO] Reading vectors from base file: " << inputFile << std::endl;
    std::vector<std::vector<float>> vectors;
    ReadBin(inputFile, 100, vectors); // Assume vectors have 100 dimensions
    std::cout << "[INFO] Number of base vectors: " << vectors.size() << std::endl;

    std::cout << "[INFO] Reading vectors from query file: " << queryFile << std::endl;
    std::vector<std::vector<float>> query_vectors;
    ReadQueryBin(queryFile, 104, query_vectors); // Assume queries have 104 dimensions
    std::cout << "[INFO] Number of query vectors: " << query_vectors.size() << std::endl;

    std::cout << "[INFO] Reading ground truth from file: " << groundTruthFile << std::endl;
    std::vector<std::vector<int>> ground_truth;
    ReadGroundTruthBin(groundTruthFile, ground_truth);
    std::cout << "[INFO] Number of ground truth entries: " << ground_truth.size() << std::endl;

    // Step 2: Build the graph for Vamana Indexing
    int num_nodes = vectors.size();
    int dimension = vectors[0].size(); // Assuming all vectors have the same dimension
    Graph graph(num_nodes, R, dimension);

    // Step 3: Populate graph nodes with vectors
    for (size_t i = 0; i < vectors.size(); ++i) {
        graph.nodes_array[i].point = std::vector<float>(vectors[i].begin() + 4, vectors[i].end());
        graph.nodes_array[i].filter = static_cast<int>(vectors[i][1]); // Assuming the first element is the filter
    }

    precomputeQueryDistances(graph, query_vectors);
    precomputebaseDistances(graph, vectors);
    // Step 4: Perform filtered Vamana indexing
    std::cout << "[INFO] Starting Stiched Vamana Indexing..." << std::endl;
    StitchedVamanaIndexing(graph, alpha, L, R,5);

    // Step 5: Perform query and evaluate results
    int num_queries = query_vectors.size();
    int correct_count = 0;

    for (int i = 0; i < num_queries; ++i) {
        // Step 5a: Find the k nearest neighbors for the query vector
        int query_id = i;
        int query_filter = query_vectors[i][1]; // Set query filter as needed
        unordered_map<int, int> medoids = FindMedoid(graph,100);  // Sample size is set to 100, adjust as necessary
        std::cout << "[INFO] Processing query " << query_id << std::endl;
        cout << "Filter " << query_filter << endl;


        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter);

        // Step 5b: Check if the returned nearest neighbors match the ground truth
        std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
        std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

        if (ground_truth_set == nearest_neighbors_set) {
            correct_count++;
        }
    }

    // Step 6: Output the result of the test
    float accuracy = static_cast<float>(correct_count) / num_queries;
    std::cout << "[INFO] Vamana Indexing Test Accuracy: " << accuracy * 100.0f << "%" << std::endl;

    
    
}

int main() {
    // const std::string source_path = "/home/users/sdi2100133/project1/prj2/data/dummy-data.bin";  // Update with actual dataset path
    // const std::string query_path = "/home/users/sdi2100133/project1/prj2/data/dummy-queries.bin";  // Update with actual query path
    // const std::string gt_path = "/home/users/sdi2100133/project1/prj2/data/gt-data.bin";  // Output path for ground truth


    fs::path base_dir = getExecutableDir() / "data"; // Adjust based on where you expect files

    fs::path source_path = base_dir / "dummy-data.bin";
    fs::path query_path = base_dir / "dummy-queries.bin";
    fs::path gt_path = base_dir / "ground_truth.bin";
    uint32_t num_data_dimensions = 102;  // Number of dimensions in each data vector (for dataset D)
    uint32_t num_query_dimensions = 104; // Number of dimensions in each query vector (for dataset Q)
    // const int K = 100;                   // Number of nearest neighbors to find

    // Step 1: Read data vectors from binary file
    std::vector<std::vector<float>> nodes;
    ReadBin(source_path, num_data_dimensions, nodes);
    std::cout << "Loaded " << nodes.size() << " data vectors from " << source_path << "\n";

    // Step 2: Read query vectors from binary file
    std::vector<std::vector<float>> queries;
    ReadQueryBin(query_path, num_query_dimensions, queries);
    std::cout << "Loaded " << queries.size() << " query vectors from " << query_path << "\n";

    // Step 3: Compute the ground truth nearest neighbors
    // std::vector<std::vector<uint32_t>> gt;
    // GetGroundTruth(nodes, queries, gt, K);
    // std::cout << "Computed ground truth for " << queries.size() << " queries.\n";
    // // Step 4: Save the ground truth to a binary file
    std::vector<std::vector<uint32_t>> gt_filters;
    // GetGroundTruthWithFilters(nodes, queries, gt_filters, K);
    // std::cout << "Computed ground truth with filters for " << queries.size() << " queries.\n";
    // Step 4: Save the ground truth to a binary file
    // SaveGroundTruth(gt, gt_path);
    GetGroundTruthWithFilters(nodes, queries, gt_filters,100);

    // convertGroundTruthWithFiltersBinaryToText("/home/users/sdi2100133/project1/prj2/data/gt-data-filters.bin", "/home/users/sdi2100133/project1/prj2/src/gt-filters.txt");
    // convertBinaryToText("gt-data.bin", "/home/users/sdi2100133/project1/prj2/data/dummy-data.txt", num_data_dimensions);
    // convertGroundTruthWithFiltersBinaryToText("/home/users/sdi2100133/project1/prj2/ground_truth.bin", "/home/users/sdi2100133/project1/prj2/src/gt.txt");
    // printDummyData("output_data.txt",nodes,100);
    // printDummyData("output_queries.txt",queries,100);
    
    // Graph graph(10000,10,100);
    // // Populate the graph with the values from the binary file
    // for (size_t i = 0; i < nodes.size(); ++i) {
    //     graph.nodes_array[i].point = std::vector<float>(nodes[i].begin() + 4, nodes[i].end());
    //     graph.nodes_array[i].filter = static_cast<int>(nodes[i][0]); // Assuming the first element is the filter
    // }

    // FilteredVamanaIndexing(graph,1.2,200,25);
    // testVamanaIndexing(50, 200, 2, 100);
    // testStichedVamanaIndexing(10, 100, 1.2, 100);
}