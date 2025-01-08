#include <algorithm>
#include <vector>
#include <iostream>
#include <cmath> // For sqrt function
#include <cstdlib> // For srand and rand
#include <ctime>   // For time
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include "main.hpp"
#include <stdexcept>
#include <thread>
#include <random>

#include <mutex>
using namespace std;

float euclideanDistance(const vector<float>& a, const vector<float>& b) {// Function to calculate the Euclidean distance between two vectors
    float sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += pow(a[i] - b[i], 2); // Sum of squared differences
    }
    return sqrt(sum); // Return the Euclidean distance
}



// Function to calculate the medoid of the graph using multithreading
int findMedoid_old(Graph& graph) {
    auto start = chrono::high_resolution_clock::now(); // Start timing

    int num_nodes = graph.number_of_nodes;
    vector<float> distance_sums(num_nodes, 0.0);  // Store sum of distances for each node
    int medoid_index = -1;                         // Index of the medoid
    float min_distance_sum = numeric_limits<float>::max();  // Initialize to a very large number
    mutex mtx;  // Mutex for thread-safe operations

    auto compute_distance_sums = [&](int start, int end) {
        for (int i = start; i < end; ++i) {
            float sum = 0.0;
            for (int j = 0; j < num_nodes; ++j) {
                float dist = euclideanDistance(graph.nodes_array[i].point, graph.nodes_array[j].point);
                sum += dist;
            }
            distance_sums[i] = sum;
        }
    };

    int num_threads = thread::hardware_concurrency();
    vector<thread> threads;
    int chunk_size = num_nodes / num_threads;

    for (int t = 0; t < num_threads; ++t) {
        int start = t * chunk_size;
        int end = (t == num_threads - 1) ? num_nodes : start + chunk_size;
        threads.emplace_back(compute_distance_sums, start, end);
    }

    for (auto& th : threads) {
        th.join();
    }

    // Find the node with the smallest sum of distances (the medoid)
    for (int i = 0; i < num_nodes; ++i) {
        if (distance_sums[i] < min_distance_sum) {
            min_distance_sum = distance_sums[i];
            medoid_index = i;
        }
    }

    auto end = chrono::high_resolution_clock::now(); // End timing
    chrono::duration<double> duration = end - start;
    // cout << "Medoid found in " << duration.count() << " seconds." << endl;

    return medoid_index;
}
// Function to calculate the medoid of the graph
#include <chrono>

// int findMedoid_old(Graph& graph) {
//     auto start = chrono::high_resolution_clock::now(); // Start timing

//     int num_nodes = graph.number_of_nodes;
//     vector<float> distance_sums(num_nodes, 0.0);  // Store sum of distances for each node
//     int medoid_index = -1;                         // Index of the medoid
//     float min_distance_sum = numeric_limits<float>::max();  // Initialize to a very large number

//     // Calculate distances and populate the distance matrix
//     for (int i = 0; i < num_nodes; ++i) {
//         float sum = 0.0;
//         for (int j = 0; j < num_nodes; ++j) {
//             float dist = graph.distance_matrix[i][j];
//             sum += dist;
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

//     auto end = chrono::high_resolution_clock::now(); // End timing
//     chrono::duration<double> duration = end - start;

//     return medoid_index;
// }

void modifyGraphWithRandomEdges(Graph& graph, int R) {
    // Check if the graph has more than one node
    if (graph.nodes_array.size() <= 1) {
        return; // If only one node, do not modify the graph
    }
    // Iterate over each node in the graph
    for (size_t i = 0; i < graph.nodes_array.size(); ++i) {
        // Create a set to store unique indices
        set<int> unique_indices;

        // Limit R to the number of nodes minus one


        
        while (static_cast<int>(unique_indices.size()) < R) {
                int random_index = rand() % graph.nodes_array.size();
                if (random_index != static_cast<int>(i)) { // Ensure the index is not the current node
                    unique_indices.insert(random_index);
                }
            }

        // Convert the set to a vector and assign it to the edges of the current node
        graph.nodes_array[i].edges = set<int>(unique_indices.begin(), unique_indices.end());
    }
}

void buildFiltersToPoints(Graph& graph) {
    // Clear the existing map to avoid appending to old data
    graph.filters_to_points.clear();

    // Iterate over each node in the graph
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        float filter = graph.nodes_array[i].filter;

        // Add the node to the filter's list in the map
        graph.filters_to_points[filter].push_back(i);
    }

}
// Function to precompute distances between graph nodes and query vectors

#include <thread>
#include <mutex>

#include <chrono>

// void precomputeQueryDistances(Graph& graph, const vector<vector<float>>& query_vectors) {
//     auto start = chrono::high_resolution_clock::now(); // Start timing

//     int num_nodes = graph.number_of_nodes;
//     int num_queries = query_vectors.size();

//     graph.query_distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));

//     auto compute_distances = [&](int start, int end) {
//         for (int i = start; i < end; ++i) {
//             for (int j = 0; j < num_queries; ++j) {
//                 if (graph.query_distance_matrix[i][j] == -1.0) {
//                     float dist = euclideanDistance(graph.nodes_array[i].point, query_vectors[j]);
//                     graph.query_distance_matrix[i][j] = dist;
//                 }
//             }
//         }
//     };

//     int num_threads = thread::hardware_concurrency();
//     vector<thread> threads;
//     int chunk_size = num_nodes / num_threads;

//     for (int t = 0; t < num_threads; ++t) {
//         int start = t * chunk_size;
//         int end = (t == num_threads - 1) ? num_nodes : start + chunk_size;
//         threads.emplace_back(compute_distances, start, end);
//     }

//     for (auto& th : threads) {
//         th.join();
//     }

//     auto end = chrono::high_resolution_clock::now(); // End timing
//     chrono::duration<double> duration = end - start;
//     cout << "Query distances precomputed successfully in " << duration.count() << " seconds." << endl;
// }

// vector<vector<float>> precomputebaseDistances(Graph& graph, const vector<vector<float>>& base_vectors) {
//     auto start = chrono::high_resolution_clock::now(); // Start timing

//     int num_nodes = graph.number_of_nodes;
//     int num_queries = base_vectors.size();

//     vector<vector<float>> distance_matrix(num_nodes, vector<float>(num_queries, -1.0));
//     graph.distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));

//     auto compute_distances = [&](int start, int end) {
//         for (int i = start; i < end; ++i) {
//             for (int j = 0; j < num_queries; ++j) {
//                 if (distance_matrix[i][j] == -1.0) {
//                     float dist = euclideanDistance(graph.nodes_array[i].point, base_vectors[j]);
//                     distance_matrix[i][j] = dist;
//                 }
//                 if (graph.distance_matrix[i][j] == -1.0) {
//                     float dist = euclideanDistance(graph.nodes_array[i].point, base_vectors[j]);
//                     graph.distance_matrix[i][j] = dist;
//                 }
//             }
//         }
//     };

//     int num_threads = thread::hardware_concurrency();
//     vector<thread> threads;
//     int chunk_size = num_nodes / num_threads;

//     for (int t = 0; t < num_threads; ++t) {
//         int start = t * chunk_size;
//         int end = (t == num_threads - 1) ? num_nodes : start + chunk_size;
//         threads.emplace_back(compute_distances, start, end);
//     }

//     for (auto& th : threads) {
//         th.join();
//     }

//     auto end = chrono::high_resolution_clock::now(); // End timing
//     chrono::duration<double> duration = end - start;
//     cout << "Starting the programm"<< endl;

//     return distance_matrix;
// }
vector<float> precomputeSingularQueryDistances(Graph& graph, const vector<float>& query_vector) {

    int num_nodes = graph.number_of_nodes;
    vector<float> distances(num_nodes, -1.0);

    for (int i = 0; i < num_nodes; ++i) {
        // Only compute if the distance hasn't been calculated yet
        if (distances[i] == -1.0) {
            float dist = euclideanDistance(graph.nodes_array[i].point, query_vector);
            distances[i] = dist;
        }
    }


    return distances;
}
// #include <chrono>

// void precomputeQueryDistances(Graph& graph, const vector<vector<float>>& query_vectors) {
//     auto start = chrono::high_resolution_clock::now(); // Start timing

//     int num_nodes = graph.number_of_nodes;
//     int num_queries = query_vectors.size();

//     graph.query_distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));

//     for (int i = 0; i < num_nodes; ++i) {
//         for (int j = 0; j < num_queries; ++j) {
//             // Only compute if the distance hasn't been calculated yet
//             if (graph.query_distance_matrix[i][j] == -1.0) {
//                 float dist = euclideanDistance(graph.nodes_array[i].point, query_vectors[j]);
//                 graph.query_distance_matrix[i][j] = dist;
//             }
//         }
//     }

//     auto end = chrono::high_resolution_clock::now(); // End timing
//     chrono::duration<double> duration = end - start;
//     cout << "Query distances precomputed successfully in " << duration.count() << " seconds." << endl;
// }

// // Function to precompute distances between graph nodes and base vectors
// vector<vector<float>> precomputebaseDistances(Graph& graph, const vector<vector<float>>& base_vectors) {
//     auto start = chrono::high_resolution_clock::now(); // Start timing

//     int num_nodes = graph.number_of_nodes;
//     int num_queries = base_vectors.size();

//     // Resize distance_matrix to match the number of queries
//     vector<vector<float>> distance_matrix(num_nodes, vector<float>(num_queries, -1.0));
//     graph.distance_matrix.resize(num_nodes, vector<float>(num_queries, -1.0));
//     for (int i = 0; i < num_nodes; ++i) {
//         for (int j = 0; j < num_queries; ++j) {
//             // Only compute if the distance hasn't been calculated yet
//             if (distance_matrix[i][j] == -1.0) {
//                 float dist = euclideanDistance(graph.nodes_array[i].point, base_vectors[j]);
//                 distance_matrix[i][j] = dist;
//             }
//             if (graph.distance_matrix[i][j] == -1.0) {
//                 float dist = euclideanDistance(graph.nodes_array[i].point, base_vectors[j]);
//                 graph.distance_matrix[i][j] = dist;
//             }
//         }
//     }

//     auto end = chrono::high_resolution_clock::now(); // End timing
//     chrono::duration<double> duration = end - start;
//     cout << "Base distances precomputed successfully in " << duration.count() << " seconds." << endl;

//     return distance_matrix;
// }

void ReadBin(const std::string& filepath, std::vector<std::vector<float>>& data) {
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    // Read the number of vectors (4-byte integer, uint32_t)
    uint32_t num_vectors;
    infile.read(reinterpret_cast<char*>(&num_vectors), sizeof(num_vectors));

    // Constants
    const int num_dimensions = 102; // Total dimensions (2 meta attributes + 100 vector values)

    // Resize the data container to hold all vectors
    data.resize(num_vectors, std::vector<float>(num_dimensions));

    // Read each vector
    for (uint32_t i = 0; i < num_vectors; ++i) {
        // Read 102 floats for each vector
        infile.read(reinterpret_cast<char*>(data[i].data()), num_dimensions * sizeof(float));

    }
    
    infile.close();
}


void ReadQueryBin(const std::string& filepath, uint32_t num_dimensions, std::vector<std::vector<float>>& data) {
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Could not open file: " + filepath);
    }

    // Read the number of queries
    uint32_t num_queries;
    infile.read(reinterpret_cast<char*>(&num_queries), sizeof(num_queries));

    // Define the size of each query in bytes (104 floats)
    const uint32_t query_size = 104 * sizeof(float);

    // Temporary buffer for a single query
    std::vector<float> query_buffer(104);

    // Iterate over each query
    for (uint32_t i = 0; i < num_queries; ++i) {
        // Read the query into the buffer
        infile.read(reinterpret_cast<char*>(query_buffer.data()), query_size);

        // Check the query type (first element in the buffer)
        float query_type = query_buffer[0];
        if (query_type == 0 || query_type == 1) {
            // Store the full query vector if query_type is 0 or 1
            data.push_back(query_buffer);


        }
        // If query_type is not 0 or 1, skip storing this query
    }

    infile.close();
}

void ReadGroundTruthBinaryFile(const std::string& filepath, std::vector<std::vector<uint32_t>>& ground_truth) {
    // Open the binary file in read mode
    std::ifstream infile(filepath, std::ios::binary);
    if (!infile) {
        throw std::runtime_error("Error: Could not open file " + filepath);
    }

    // Read the number of queries
    size_t num_queries;
    if (!infile.read(reinterpret_cast<char*>(&num_queries), sizeof(num_queries))) {
        throw std::runtime_error("Error: Failed to read the number of queries from file.");
    }

    // Resize the ground truth container
    ground_truth.resize(num_queries);

    // Read each query's ground truth data
    for (size_t i = 0; i < num_queries; i++) {
        size_t num_neighbors;

        // Read the number of neighbors for this query
        if (!infile.read(reinterpret_cast<char*>(&num_neighbors), sizeof(num_neighbors))) {
            throw std::runtime_error("Error: Failed to read the number of neighbors for query " + std::to_string(i));
        }

        // Resize the vector for the query's ground truth
        ground_truth[i].resize(num_neighbors);

        // Read the indices into the vector
        if (!infile.read(reinterpret_cast<char*>(ground_truth[i].data()), num_neighbors * sizeof(float))) {
            throw std::runtime_error("Error: Failed to read neighbors for query " + std::to_string(i));
        }
    }

    infile.close();
    std::cout << "Ground truth successfully loaded from " << filepath << std::endl;
}


vector<int> Ran_permutation(int n) {// Function to generate a random permutation of numbers from 0 to n-1
    vector<int> Nums;
    
    // Populating the vector with in-order numbers 
    for (int i = 0; i < n; i++) { 
        Nums.push_back(i);
    }

    // Seed the random number generator with the current time
    srand(static_cast<unsigned int>(time(nullptr)));

    // Shuffle the vector into a random order
    random_shuffle(Nums.begin(), Nums.end());

    return Nums; // Return the vector with the random order numbers
}

string generateKey(int a, int b) {
    if (a > b) swap(a, b); // Ensure consistent order
    return to_string(a) + "_" + to_string(b);
}