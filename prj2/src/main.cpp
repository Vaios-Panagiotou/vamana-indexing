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

using namespace std;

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


void printDummyData(const std::string& filename, int num_vectors, int vector_num_dimension = 100) {
    std::ofstream textFile(filename);

    if (!textFile.is_open()) {
        std::cerr << "Failed to open text file: " << filename << std::endl;
        return;
    }

    std::srand(std::time(0)); // Seed for random number generation

    textFile << "Number of vectors: " << num_vectors << std::endl;

    for (int i = 0; i < num_vectors; ++i) {
        // Generate random values for C and T
        float C = std::rand() % 10;                      // Random integer value for category C
        float T = static_cast<float>(std::rand()) / RAND_MAX; // Random float value for timestamp T

        // Generate a random feature vector
        std::vector<float> features(vector_num_dimension);
        for (int j = 0; j < vector_num_dimension; ++j) {
            features[j] = static_cast<float>(std::rand()) / RAND_MAX * 2 - 1; // Random float between -1 and 1
        }

        // Write the generated vector to the text file
        textFile << "Vector " << i + 1 << ":" << std::endl;
        textFile << "Label (C): " << C << std::endl;
        textFile << "Timestamp (T): " << T << std::endl;
        textFile << "Features: ";
        for (float feature : features) {
            textFile << std::fixed << std::setprecision(6) << feature << " ";
        }
        textFile << std::endl << std::endl;
    }

    textFile.close();
    std::cout << "Dummy data generation complete. Output written to " << filename << std::endl;
}

float EuclideanDistance(const vector<float>& a, const vector<float>& b) {
    float sum = 0.0;
    for (size_t i = 0; i < a.size(); i++) {
        float diff = a[i] - b[i];
        sum += diff * diff;
    }
    return sqrt(sum);
}

void GetGroundTruth(const vector<vector<float>>& nodes, const vector<vector<float>>& queries, vector<vector<uint32_t>>& gt, int k = 100) {
    gt.resize(queries.size());
    cout << "queries  size: " << queries.size() << endl;
    for (size_t i = 0; i < queries.size(); i++) {
        vector<pair<float, uint32_t>> distances;

        // Compute distance from the query to every data point
        for (size_t j = 0; j < nodes.size(); j++) {
            float distance = EuclideanDistance(queries[i], nodes[j]);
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
int main() {
    const std::string source_path = "/home/users/sdi2100133/project1/prj2/data/dummy-data.bin";  // Update with actual dataset path
    const std::string query_path = "/home/users/sdi2100133/project1/prj2/data/dummy-queries.bin";  // Update with actual query path
    const std::string gt_path = "/home/users/sdi2100133/project1/prj2/data/gt-data.bin";  // Output path for ground truth

    uint32_t num_data_dimensions = 102;  // Number of dimensions in each data vector (for dataset D)
    uint32_t num_query_dimensions = 104; // Number of dimensions in each query vector (for dataset Q)
    const int K = 100;                   // Number of nearest neighbors to find

    // Step 1: Read data vectors from binary file
    std::vector<std::vector<float>> nodes;
    ReadBin(source_path, num_data_dimensions, nodes);
    std::cout << "Loaded " << nodes.size() << " data vectors from " << source_path << "\n";

    // Step 2: Read query vectors from binary file
    std::vector<std::vector<float>> queries;
    ReadBin(query_path, num_query_dimensions, queries);
    std::cout << "Loaded " << queries.size() << " query vectors from " << query_path << "\n";

    // Step 3: Compute the ground truth nearest neighbors
    std::vector<std::vector<uint32_t>> gt;
    GetGroundTruth(nodes, queries, gt, K);
    std::cout << "Computed ground truth for " << queries.size() << " queries.\n";

    // Step 4: Save the ground truth to a binary file
    SaveGroundTruth(gt, gt_path);
    std::cout << "Ground truth saved to " << gt_path << "\n";

    convertBinaryToText("gt-data.bin", "/home/users/sdi2100133/project1/prj2/data/dummy-data.txt", num_data_dimensions);
    convertGroundTruthBinaryToText("/home/users/sdi2100133/project1/prj2/data/gt-data.bin", "/home/users/sdi2100133/project1/prj2/src/gt.txt");
    printDummyData("/home/users/sdi2100133/project1/prj2/data/dummy-data.txt", 100);


    Graph graph(10000,10,100);
    // Populate the graph with the values from the binary file
    for (int i = 0; i < nodes.size(); ++i) {
        graph.nodes_array[i].point = nodes[i];
        graph.nodes_array[i].filter = static_cast<int>(nodes[i][0]); // Assuming the first element is the filter
    }
    // Build the filters_to_points map
    int sample_size = 1; // Example sample size
    unordered_map<int, int> medoids = FindMedoid(graph, sample_size);

    for (auto &element:graph.filters_to_points) {
        cout << "Filter: " << element.first << ", Points: ";
        for (auto &point:element.second) {
            cout << point << " ";
        }
        cout << endl;
    }

    return 0;
}