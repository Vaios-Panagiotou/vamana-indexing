#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <cmath>
#include "main.hpp"
#include <algorithm>
#include <filesystem>
#include <thread>
#include "json.hpp"
#include <mutex>
#include <atomic>
#include <utility>
#include <limits>
#include <set>

using namespace std;
namespace fs = std::filesystem;

using namespace std;

fs::path getExecutableDir() {
    // Get the path of the running executable
    fs::path exePath = fs::current_path();
    return exePath;
}
void errExit(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;  // Print the error message
    exit(EXIT_FAILURE);  // Terminate the program with failure status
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
        if (queries[i][0] == 1) {
            // Query has a filter, compare only with nodes that match the filter
            for (size_t j = 0; j < nodes.size(); j++) {
                // cout << "Query " << i << " matches filter with node " << j << ": ";
                // for (const auto& val : queries[i]) {
                //     cout << val << " ";
                // }
                // cout << endl;

                if (static_cast<int>(queries[i][1]) == static_cast<int>(nodes[j][0])) {
                    vector<float> query_vector(queries[i].begin() + 4, queries[i].end());
                    vector<float> node_vector(nodes[j].begin() + 2, nodes[j].end());
                    float distance = euclideanDistance(query_vector, node_vector);
                    distances.push_back({distance, j});
                }
            }
        } else {
            // Query has no filter, compare with all nodes
            for (size_t j = 0; j < nodes.size(); j++) {
                vector<float> query_vector(queries[i].begin() + 4, queries[i].end());
                vector<float> node_vector(nodes[j].begin() + 2, nodes[j].end());
                float distance = euclideanDistance(query_vector, node_vector);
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
    // for (size_t i = 0; i < gt.size(); ++i) {
    //     cout << "i is " << i << endl;
    // }

    // Write each ground truth vector (containing the indices)
    // Write each ground truth vector, filtering out UINT32_MAX values
    for (const auto& queryGT : gt) {
        // Filter out the UINT32_MAX placeholder values
        vector<uint32_t> filteredGT;
        for (const auto& index : queryGT) {
            if (index != UINT32_MAX) { // Add only valid indices
                filteredGT.push_back(index);
            }
        }

        // Write the size of the filtered vector
        size_t size = filteredGT.size();
        outFile.write(reinterpret_cast<const char*>(&size), sizeof(size));
        // Write the actual indices
        outFile.write(reinterpret_cast<const char*>(filteredGT.data()), size * sizeof(uint32_t));
        
        cout << "Query GT data: ";
        for (const auto& index : queryGT) {
            cout << index << " ";
        }
        cout << endl;
    }

    outFile.close();
    cout << "Ground truth saved to ground_truth.bin" << endl;

    // Saving the results to a .txt file with filters and sorted in ascending order
    ofstream txtFile("ground_truth.txt");
    if (!txtFile) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    // Write the ground truth results to the text file
    txtFile << "Ground truth results:" << endl;
    for (size_t i = 0; i < gt.size(); i++) {
        int filter = static_cast<int>(queries[i][0] == 1 ? queries[i][1] : -1); // Get the filter, or -1 if no filter
        txtFile << "Query " << i + 1 << " (Filter: " << filter << "): ";

        // Sort the ground truth results for the current query in ascending order
        vector<uint32_t> sorted_gt = gt[i];
        sort(sorted_gt.begin(), sorted_gt.end());

        for (const auto& index : sorted_gt) {
            if (index != UINT32_MAX) {
                txtFile << index << " ";
            }
        }
        txtFile << endl;
    }

    txtFile.close();
    cout << "Ground truth saved to ground_truth.txt" << endl;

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

void testVamanaIndexing(Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, const std::vector<std::vector<float>>& original_vectors, const std::vector<std::vector<uint32_t>>& ground_truth, int R, int L, float alpha, int k, const std::vector<std::vector<float>>& base_distances) {
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<float>> query_vectors = original_query_vectors;
    std::vector<std::vector<float>> vectors = original_vectors;
    std::cout << "[INFO] Starting Filtered Vamana Indexing..." << std::endl;
    unordered_map<float, int> medoids = FilteredVamanaIndexing(graph, alpha, L, R);
    set<int> medoidSet;
    for (const auto& pair : medoids) {
        medoidSet.insert(pair.second);
    }

    int num_queries = query_vectors.size();
    int correct_count = 0;
    int counter_filter = 0;
    int query_percentage=0;
    for (int i = 0; i < num_queries; i++) {
        
        if (i % (num_queries / 10) == 0 && i != 0) {
            query_percentage++;
            std::cout << "[INFO] " << (query_percentage * 10) << "% of queries processed." << std::endl;
        }
        

        int query_id = i;
        int query_filter = original_query_vectors[i][1];
        if (query_filter == -1) {
            counter_filter++;
        }

        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter, true, medoidSet);

        std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
        std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());
        std::vector<int> nearest_neighbors_vec(nearest_neighbors_set.begin(), nearest_neighbors_set.end());

        std::vector<int> intersection;
        std::set_intersection(
            nearest_neighbors_vec.begin(), nearest_neighbors_vec.end(),
            nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
            std::back_inserter(intersection)
        );

        if (intersection.size() >= 0.9 * ground_truth_set.size()) {
            correct_count++;
        }
    }

    float correct_percentage = (correct_count * 100.0) / num_queries;
    if (correct_percentage >= 90.0) {
        std::cout << "\033[32m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Red text
    }


    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;
}
void testStichedVamanaIndexing(Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, const std::vector<std::vector<float>>& original_vectors, const std::vector<std::vector<uint32_t>>& ground_truth, int R, int L, float alpha, int k, const std::vector<std::vector<float>>& base_distances) {
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<float>> query_vectors = original_query_vectors;
    std::vector<std::vector<float>> vectors = original_vectors;


    std::cout << "[INFO] Starting Stiched Vamana Indexing..." << std::endl;
    auto [medoids, updatedGraph] = StitchedVamanaIndexing(graph, alpha, L, R, 30, base_distances);
    unordered_map<float, int> medoids2 = FindMedoid(updatedGraph, 10);

    int num_queries = query_vectors.size();
    int correct_count = 0;
    set<int> medoidSet;
    for (const auto& pair : medoids2) {
        medoidSet.insert(pair.second);
    }
    int query_percentage=0;

    for (int i = 0; i < num_queries; ++i) {
        if (i % (num_queries / 10) == 0 && i != 0) {
            query_percentage++;
            std::cout << "[INFO] " << (query_percentage * 10) << "% of queries processed." << std::endl;
        }

        int query_id = i;
        int query_filter = original_query_vectors[i][1];

        auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(updatedGraph, query_id, k, L, medoids2, query_filter, true, medoidSet);

        std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
        std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

        std::vector<int> intersection;
        std::set_intersection(
            ground_truth_set.begin(), ground_truth_set.end(),
            nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
            std::back_inserter(intersection)
        );

        if (intersection.size() >= 0.9 * ground_truth_set.size()) {
            correct_count++;
        }
    }
    std::cout << "[INFO] 100% of queries processed." << std::endl;
    float correct_percentage = (correct_count * 100.0) / num_queries;
    if (correct_percentage >= 90.0) {
        std::cout << "\033[32m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Red text
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;
}


void testVamanaIndexing_threading(Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, const std::vector<std::vector<float>>& original_vectors, const std::vector<std::vector<uint32_t>>& ground_truth, int R, int L, float alpha, int k, const std::vector<std::vector<float>>& base_distances) {
    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<float>> query_vectors = original_query_vectors;
    std::vector<std::vector<float>> vectors = original_vectors;
    std::cout << "[INFO] Starting Filtered Vamana Indexing..." << std::endl;
    unordered_map<float, int> medoids = FilteredVamanaIndexing(graph, alpha, L, R);
    set<int> medoidSet;
    for (const auto& pair : medoids) {
        medoidSet.insert(pair.second);
    }

    int num_queries = query_vectors.size();
    std::vector<std::thread> threads;
    std::mutex mtx;
    int num_threads = std::thread::hardware_concurrency();
    std::atomic<int> correct_count(0);
    std::atomic<int> counter_filter(0);
    std::atomic<int> query_percentage(0);

    auto process_queries = [&](int start, int end) {
        for (int i = start; i < end; ++i) {
            if (i % (num_queries / 10) == 0 && i != 0) {
                query_percentage++;
                std::lock_guard<std::mutex> lock(mtx);
                std::cout << "[INFO] " << (query_percentage * 10) << "% of queries processed." << std::endl;
            }

            int query_id = i;
            int query_filter = original_query_vectors[i][1];
            if (query_filter == -1) {
                counter_filter++;
            }

            auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter, true, medoidSet);

            std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
            std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

            std::vector<int> intersection;
            std::set_intersection(
                ground_truth_set.begin(), ground_truth_set.end(),
                nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
                std::back_inserter(intersection)
            );

            if (intersection.size() >= 0.9 * ground_truth_set.size()) {
                correct_count++;
            }
        }
    };

    int queries_per_thread = num_queries / num_threads;
    for (int t = 0; t < num_threads; ++t) {
        int start = t * queries_per_thread;
        int end = (t == num_threads - 1) ? num_queries : start + queries_per_thread;
        threads.emplace_back(process_queries, start, end);
    }

    for (auto& thread : threads) {
        thread.join();
    }

    float correct_percentage = (correct_count * 100.0) / num_queries;
    if (correct_percentage >= 90.0) {
        std::cout << "\033[32m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Red text
    }


    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;
}

std::pair<set<int>, unordered_map<float, int>> runFilteredVamanaIndexing(Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, int R, int L, float alpha) {
    std::cout << "[INFO] Starting Filtered Vamana Indexing..." << std::endl;
    unordered_map<float, int> medoids = FilteredVamanaIndexing(graph, alpha, L, R);
    set<int> medoidSet;
    for (const auto& pair : medoids) {
        medoidSet.insert(pair.second);
    }
    return {medoidSet, medoids};
}

void evaluateGroundTruth(const Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, const std::vector<std::vector<uint32_t>>& ground_truth, int L, int k, const set<int>& medoidSet,unordered_map<float, int>& medoids) {
    auto start = std::chrono::high_resolution_clock::now();

    int num_queries = original_query_vectors.size();
    std::vector<std::thread> threads;
    std::mutex mtx;
    int num_threads = std::thread::hardware_concurrency();
    std::atomic<int> correct_count(0);
    std::atomic<int> counter_filter(0);
    std::atomic<int> query_percentage(0);

    auto process_queries = [&](int start, int end) {
        for (int i = start; i < end; ++i) {
            if (i % (num_queries / 10) == 0 && i != 0) {
                query_percentage++;
                std::lock_guard<std::mutex> lock(mtx);
                std::cout << "[INFO] " << (query_percentage * 10) << "% of queries processed." << std::endl;
            }

            int query_id = i;
            int query_filter = original_query_vectors[i][1];
            if (query_filter == -1) {
                counter_filter++;
            }

            auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter, true, medoidSet);

            std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
            std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

            std::vector<int> intersection;
            std::set_intersection(
                ground_truth_set.begin(), ground_truth_set.end(),
                nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
                std::back_inserter(intersection)
            );

            if (intersection.size() >= 0.9 * ground_truth_set.size()) {
                correct_count++;
            }
        }
    };

    int queries_per_thread = num_queries / num_threads;
    for (int t = 0; t < num_threads; ++t) {
        int start = t * queries_per_thread;
        int end = (t == num_threads - 1) ? num_queries : start + queries_per_thread;
        threads.emplace_back(process_queries, start, end);
    }

    for (auto& thread : threads) {
        thread.join();
    }

    float correct_percentage = (correct_count * 100.0) / num_queries;
    if (correct_percentage >= 90.0) {
        std::cout << "\033[32m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Red text
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;
}

std::pair<set<int>, unordered_map<float, int>> runStitchedVamanaIndexing(Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, int R, int L, float alpha, const std::vector<std::vector<float>>& base_distances) {
    std::cout << "[INFO] Starting Stitched Vamana Indexing..." << std::endl;
    auto [medoids, updatedGraph] = StitchedVamanaIndexing(graph, alpha, L, R, 30, base_distances);
    unordered_map<float, int> medoids2 = FindMedoid(updatedGraph, 10);
    set<int> medoidSet;
    for (const auto& pair : medoids2) {
        medoidSet.insert(pair.second);
    }
    return {medoidSet, medoids2};
}

void evaluateStitchedGroundTruth(const Graph& graph, const std::vector<std::vector<float>>& original_query_vectors, const std::vector<std::vector<uint32_t>>& ground_truth, int L, int k, const set<int>& medoidSet, unordered_map<float, int>& medoids) {
    auto start = std::chrono::high_resolution_clock::now();

    int num_queries = original_query_vectors.size();
    std::vector<std::thread> threads;
    std::mutex mtx;
    int num_threads = std::thread::hardware_concurrency();
    std::atomic<int> correct_count(0);
    std::atomic<int> query_percentage(0);

    auto process_queries = [&](int start, int end) {
        for (int i = start; i < end; ++i) {
            if (i % (num_queries / 10) == 0 && i != 0) {
                query_percentage++;
                std::lock_guard<std::mutex> lock(mtx);
                std::cout << "[INFO] " << (query_percentage * 10) << "% of queries processed." << std::endl;
            }

            int query_id = i;
            int query_filter = original_query_vectors[i][1];

            auto [nearest_neighbors, visited_nodes] = FilteredGreedySearch(graph, query_id, k, L, medoids, query_filter, true, medoidSet);

            std::set<int> ground_truth_set(ground_truth[i].begin(), ground_truth[i].end());
            std::set<int> nearest_neighbors_set(nearest_neighbors.begin(), nearest_neighbors.end());

            std::vector<int> intersection;
            std::set_intersection(
                ground_truth_set.begin(), ground_truth_set.end(),
                nearest_neighbors_set.begin(), nearest_neighbors_set.end(),
                std::back_inserter(intersection)
            );

            if (intersection.size() >= 0.9 * ground_truth_set.size()) {
                correct_count++;
            }
        }
    };

    int queries_per_thread = num_queries / num_threads;
    for (int t = 0; t < num_threads; ++t) {
        int start = t * queries_per_thread;
        int end = (t == num_threads - 1) ? num_queries : start + queries_per_thread;
        threads.emplace_back(process_queries, start, end);
    }

    for (auto& thread : threads) {
        thread.join();
    }
    std::cout << "[INFO] 100% of queries processed." << std::endl;
    float correct_percentage = (correct_count * 100.0) / num_queries;
    if (correct_percentage >= 90.0) {
        std::cout << "\033[32m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Green text
    } else {
        std::cout << "\033[31m[INFO] Percentage of correct nodes: " << correct_percentage << "%\033[0m" << std::endl; // Red text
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
        outFile.write(reinterpret_cast<const char*>(&node.prev_index), sizeof(node.prev_index));
        outFile.write(reinterpret_cast<const char*>(&node.filter), sizeof(node.filter));
        outFile.write(reinterpret_cast<const char*>(&point_size), sizeof(point_size));
        outFile.write(reinterpret_cast<const char*>(node.point.data()), sizeof(float) * point_size);

        int edges_size = node.edges.size();
        outFile.write(reinterpret_cast<const char*>(&edges_size), sizeof(edges_size));
        for (int edge : node.edges) {
            outFile.write(reinterpret_cast<const char*>(&edge), sizeof(edge));
        }
    }

    // Save query_distance_matrix
    int num_nodes = graph.query_distance_matrix.size();
    int num_queries = num_nodes ? graph.query_distance_matrix[0].size() : 0;
    outFile.write(reinterpret_cast<const char*>(&num_nodes), sizeof(num_nodes));
    outFile.write(reinterpret_cast<const char*>(&num_queries), sizeof(num_queries));

    for (const auto& row : graph.query_distance_matrix) {
        outFile.write(reinterpret_cast<const char*>(row.data()), sizeof(float) * num_queries);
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

        inFile.read(reinterpret_cast<char*>(&node.prev_index), sizeof(node.prev_index));
        inFile.read(reinterpret_cast<char*>(&node.filter), sizeof(node.filter));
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

    // Load query_distance_matrix
    int num_queries;
    inFile.read(reinterpret_cast<char*>(&num_nodes), sizeof(num_nodes));
    inFile.read(reinterpret_cast<char*>(&num_queries), sizeof(num_queries));

    graph.query_distance_matrix.resize(num_nodes, vector<float>(num_queries));
    for (auto& row : graph.query_distance_matrix) {
        inFile.read(reinterpret_cast<char*>(row.data()), sizeof(float) * num_queries);
    }

    inFile.close();
    return graph;
}


void PrintGraphStats(const Graph& graph, const std::string& graph_name) {
    std::cout << "[DEBUG] " << graph_name << " Stats:" << std::endl;
    std::cout << "  - Number of Nodes: " << graph.nodes_array.size() << std::endl;
    for (int i = 0; i < std::min(5, static_cast<int>(graph.nodes_array.size())); ++i) {
        std::cout << "  - Node " << i << ": Edges = ";
        for (int neighbor : graph.nodes_array[i].edges) {
            std::cout << neighbor << " ";
        }
        std::cout << ", Filter = " << graph.nodes_array[i].filter << std::endl;
    }
    std::cout << "----------------------------------" << std::endl;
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

    fs::path base_dir = getExecutableDir() / "data";

    // fs::path source_path = base_dir / "dummy-data.bin";
    // fs::path query_path = base_dir / "dummy-queries.bin";
    // fs::path gt_path = base_dir / "ground_truth.bin";

    fs::path source_path = base_dir / config["source_file"];
    fs::path query_path = base_dir / config["query_file"];
    fs::path gt_path = base_dir / config["gt_file"];
    // uint32_t num_data_dimensions = 102;
    uint32_t num_query_dimensions = 104;


    std::vector<std::vector<float>> nodes;
    ReadBin(source_path, nodes);
    std::cout << "Loaded " << nodes.size() << " data vectors from " << source_path << "\n";

    std::vector<std::vector<float>> queries;
    ReadQueryBin(query_path, num_query_dimensions, queries);
    std::cout << "Loaded " << queries.size() << " query vectors from " << query_path << "\n";

    std::vector<std::vector<uint32_t>> ground_truth;
    ReadGroundTruthBinaryFile(gt_path, ground_truth);
    std::cout << "Loaded " << ground_truth.size() << " ground truth entries from " << gt_path << "\n";

    int num_nodes = nodes.size();
    int dimension = 102;
    Graph graph(num_nodes, 20, dimension);

    for (size_t i = 0; i < nodes.size(); ++i) {
        graph.nodes_array[i].point = std::vector<float>(nodes[i].begin() + 2, nodes[i].end());
        graph.nodes_array[i].filter = float(nodes[i][0]);
        graph.nodes_array[i].prev_index = i;
    }

    std::vector<std::vector<float>> query_vectors = queries;
    std::vector<std::vector<float>> vectors = nodes;

    for (auto& query_vec : query_vectors) {
        query_vec = std::vector<float>(query_vec.begin() + 4, query_vec.end());
    }

    for (auto& base_vec : vectors) {
        base_vec = std::vector<float>(base_vec.begin() + 2, base_vec.end());
    }
    int graphSize = graph.number_of_nodes;
    
    precomputeQueryDistances(graph, query_vectors);
    auto base_distances = precomputebaseDistances(graph, vectors);


    auto [medoidSet, medoids] = runFilteredVamanaIndexing(graph, queries, R, L, alpha);
    std::string filename = "saved_graph.bin";
    SaveGraph(graph, filename); 
    Graph loadedGraph = LoadGraph(filename, graphSize, dimension);

    evaluateGroundTruth(loadedGraph, queries, ground_truth, L, K, medoidSet,medoids);
    

    auto [stitchedMedoidSet, stitchedMedoids] = runStitchedVamanaIndexing(loadedGraph, queries, R, L, alpha, base_distances);


    std::string filename_stiched = "saved_stiched_graph.bin";
    SaveGraph(graph, filename_stiched); 
    Graph loaded_stiched_Graph = LoadGraph(filename, graphSize, dimension);
    evaluateStitchedGroundTruth(loaded_stiched_Graph, queries, ground_truth, L, K, stitchedMedoidSet, stitchedMedoids);
}








    // modifyGraphWithRandomEdges(graph, R); // Add random edges to the subgraph

    // std::cout << "\b " << std::endl;
    // auto start_vamana = std::chrono::high_resolution_clock::now();
    // testVamanaIndexing_threading(graph, queries, nodes, ground_truth, R, L, alpha, K, base_distances);
    // auto end_vamana = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> duration_vamana = end_vamana - start_vamana;
    // std::cout << "Vamana Indexing Execution time: " << duration_vamana.count() << " seconds" << std::endl;

    // auto start_stitched = std::chrono::high_resolution_clock::now();
    // testStichedVamanaIndexing_threading(graph, queries, nodes, ground_truth, R, L, alpha, K, base_distances);
    // auto end_stitched = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> duration_stitched = end_stitched - start_stitched;
    // std::cout << "Stitched Vamana Indexing Execution time: " << duration_stitched.count() << " seconds" << std::endl;


    // auto start_vamana_non_threaded = std::chrono::high_resolution_clock::now();
    // testVamanaIndexing(graph, queries, nodes, ground_truth, R, L, alpha, K, base_distances);
    // auto end_vamana_non_threaded = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> duration_vamana_non_threaded = end_vamana_non_threaded - start_vamana_non_threaded;
    // std::cout << "Vamana Indexing (Non-threaded) Execution time: " << duration_vamana_non_threaded.count() << " seconds" << std::endl;

    // auto start_stitched_non_threaded = std::chrono::high_resolution_clock::now();
    // testStichedVamanaIndexing(graph, queries, nodes, ground_truth, R, L, alpha, K, base_distances);
    // auto end_stitched_non_threaded = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> duration_stitched_non_threaded = end_stitched_non_threaded - start_stitched_non_threaded;
    // std::cout << "Stitched Vamana Indexing (Non-threaded) Execution time: " << duration_stitched_non_threaded.count() << " seconds" << std::endl;


    // // Save the results to a file for plotting
    // std::ofstream resultFile("execution_times.txt");
    // if (resultFile.is_open()) {
    //     resultFile << "Vamana Indexing: " << duration_vamana.count() << " seconds" << std::endl;
    //     resultFile << "Stitched Vamana Indexing: " << duration_stitched.count() << " seconds" << std::endl;
    //     resultFile << "Vamana Indexing (Non-threaded): " << duration_vamana.count() << " seconds" << std::endl;
    //     resultFile << "Stitched Vamana Indexing (Non-threaded): " << duration_stitched.count() << " seconds" << std::endl;
    //     resultFile.close();
    // } else {
    //     std::cerr << "Failed to open result file for writing." << std::endl;
    // }

    // // Visualize the results using a simple bar graph
    // std::ofstream plotFile("plot_data.txt");
    // if (plotFile.is_open()) {
    //     plotFile << "Algorithm Execution Time (seconds)" << std::endl;
    //     plotFile << "Vamana_Indexing " << duration_vamana.count() << std::endl;
    //     plotFile << "Stitched_Vamana_Indexing " << duration_stitched.count() << std::endl;
    //     plotFile << "Vamana_Indexing_Non_threaded " << duration_vamana_non_threaded.count() << std::endl;
    //     plotFile << "Stitched_Vamana_Indexing_Non_threaded " << duration_stitched_non_threaded.count() << std::endl;
    //     plotFile.close();
    // } else {
    //     std::cerr << "Failed to open plot data file for writing." << std::endl;
    // }

    // // Generate a plot using gnuplot
    // std::ofstream gnuplotScript("plot_script.gnuplot");
    // if (gnuplotScript.is_open()) {
    //     gnuplotScript << "set terminal png size 800,600\n";
    //     gnuplotScript << "set output 'execution_times.png'\n";
    //     gnuplotScript << "set title 'Algorithm Execution Times'\n";
    //     gnuplotScript << "set xlabel 'Algorithm'\n";
    //     gnuplotScript << "set ylabel 'Time (seconds)'\n";
    //     gnuplotScript << "set style data histograms\n";
    //     gnuplotScript << "set style fill solid 1.00 border -1\n";
    //     gnuplotScript << "plot 'plot_data.txt' using 2:xtic(1) title columnheader\n";
    //     gnuplotScript.close();

    //     // Execute the gnuplot script
    //     int ret = system("gnuplot plot_script.gnuplot");
    //     if (ret != 0) {
    //         std::cerr << "Failed to execute gnuplot script." << std::endl;
    