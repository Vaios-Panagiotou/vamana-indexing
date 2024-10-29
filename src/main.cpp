#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> // for std::max_element, etc.
#include <numeric>   // for std::iota
//#include </home/users/sdi2100133/project1/include/main.hpp>
#include </home/users/sdi2100172/pro/project1/include/main.hpp>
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


void printGraph(const Graph& graph) {
    cout << "Number of nodes: " << graph.number_of_nodes << endl;
    cout << "Out-degree: " << graph.R << endl;
    cout << "Dimension: " << graph.dimension << endl;

    for (int i = 0; i < graph.number_of_nodes; ++i) {
        cout << "Node " << i << ":\n";
        cout << "Point: ";
        for (float val : graph.nodes_array[i].point) {
            cout << val << " ";
        }
        cout << "\nEdges: ";
        for (int edge : graph.nodes_array[i].edges) {
            cout << edge << " ";
        }
        cout << endl;
    }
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

// Function to calculate the medoid of the graph
int findMedoid(const Graph& graph) {
    int num_nodes = graph.number_of_nodes;
    vector<float> distance_sums(num_nodes, 0.0);  // Store sum of distances for each node
    int medoid_index = -1;                         // Index of the medoid
    float min_distance_sum = numeric_limits<float>::max();  // Initialize to a very large number

    // // Parallelize the computation of distance sums using OpenMP
    // #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < num_nodes; ++i) {
        float sum = 0.0;
        for (int j = 0; j < num_nodes; ++j) {
            if (i == j) {  // Skip distance from node to itself
                continue;
            }
            sum += euclideanDistance(graph.nodes_array[i].point, graph.nodes_array[j].point);
        }
        distance_sums[i] = sum;
    }

    // Find the node with the smallest sum of distances (the medoid)
    for (int i = 0; i < num_nodes; ++i) {
        if (distance_sums[i] < min_distance_sum) {
            min_distance_sum = distance_sums[i];
            medoid_index = i;
        }
    }

    return medoid_index;
}


// Function to print vectors
void printVectors(const vector<vector<float>>& vectors) {
    for (const auto& vec : vectors) {
        for (float val : vec) {
            cout << val << " ";
        }
        cout << endl;
    }
}


// Main Vamana Indexing Algorithm Implementation
void VamanaIndexing(Graph &graph, int L, int R, float alpha) {
    int num_nodes = graph.number_of_nodes;

    // Find medoid
    int s = 8736; //findMedoid(graph);
    // cout << "Medoid: " << s << endl;

    vector<int> perm = Ran_permutation(num_nodes);
        // Iterate over each permuted node
    for (int i = 0; i < num_nodes; ++i) {
        int node = perm[i];
        cout << i << endl;
        cout << endl;
        // Run GreedySearch
        auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, graph.nodes_array[node].point, 100, L, s);
        
        // Update out-neighbors of sigma(i) with RobustPrune
        RobustPrune(graph,node, visited_nodes, alpha, R);

        // For all points j in N_out(σ(i)), update out-neighbors
        for (int neighbor : graph.nodes_array[node].edges) {
            if (static_cast<int>(graph.nodes_array[neighbor].edges.size()) + 1 > R) {
                RobustPrune(graph,neighbor, graph.nodes_array[neighbor].edges, alpha, R);
            } else {
                graph.nodes_array[neighbor].edges.insert(node);
            } 
        }
    }
}

int main() {
    // string inputFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_base.fvecs";  // Path to the .fvecs file
    // string queryFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_query.fvecs";  // Path to the .fvecs file
    // string groundTruthFile = "/home/users/sdi2100133/project1/data/siftsmall/siftsmall_groundtruth.ivecs";  // Path to the .ivecs file
    string inputFile = "/home/users/sdi2100172/pro/project1/data/siftsmall/siftsmall_base.fvecs";
    string queryFile = "/home/users/sdi2100172/pro/project1/data/siftsmall/siftsmall_query.fvecs";
    string groundTruthFile = "/home/users/sdi2100172/pro/project1/data/siftsmall/siftsmall_groundtruth.ivecs";
    srand(time(NULL));  // Seed for random number generation
    // Read the vectors from the .fvecs file
    vector<vector<float>> vectors = fvecs_read(inputFile);
    vector<vector<float>> query_vectors = fvecs_read(queryFile);
    vector<vector<int>> ground_truth = ivecs_read(groundTruthFile);
    // Create a random Vamana graph with R = 5
    Graph graph = random_vamana(vectors, 100);
    // cout << "Medoid: " << findMedoid(graph) << endl;
    // Perform Greedy Search to find the k nearest neighbors
    // int k = 100;  // Number of nearest neighbors to find
    int L = 200; // Candidate list size
    // int random_number = 15;
    VamanaIndexing(graph, L, 100, 1.2);
    // auto [nearest_neighbors, visited_nodes] = GreedySearch(graph,query_vectors[0] , 100, 150, 8736);

    // cout << "Nearest neighbors:" << endl;
    // for (int neighbor : nearest_neighbors) {
    //     cout << neighbor << " ";
    // }
    // cout << endl;
    // cout << "Ground truth for the first query:" << endl;
    // for (int val : ground_truth[0]) {
    //     cout << val << " ";
    // }
    // cout << endl;   
















    // for (const auto& edge : graph.nodes_array[2176].edges) {
    //     cout << euclideanDistance(graph.nodes_array[2176].point,graph.nodes_array[edge].point) << " ";
    //     cout << endl;
    //     for (float val : graph.nodes_array[edge].point) {
    //         cout << val << " ";
    //     }
    //     cout <<"edges" << endl;
    //     for (int edge : graph.nodes_array[2176].edges) {
    //         cout << edge << " ";
    //     }
    //     cout << endl;
    //     cout << graph.nodes_array[edge].point.size() << " ";
    // }
    // cout << "Nearest neighbors:" << endl;
    
    // cout << endl;
    // auto [nearest_neighbors, visited_nodes] = GreedySearch(graph, graph.nodes_array[findMedoid(graph)].point, k, L);

    // cout <<visited_nodes.size()<<endl;
    // // Print the k nearest neighbors
    // cout << "Nearest neighbors:" << endl;
    // for (int neighbor : nearest_neighbors) {
    //     cout << neighbor << " ";
    // }
    // cout << endl;
    // cout << nearest_neighbors.size() << endl;
    // cout << "Visited nodes:" << endl;
    // for (int node : visited_nodes) {
    //     cout << node << " ";
    // }
    // cout << visited_nodes.size() << endl;
    // cout << endl;
    // cout << "edges before" << endl;
    // cout << graph.nodes_array[findMedoid(graph)].edges.size() << endl;
    // RobustPrune(graph,findMedoid(graph),visited_nodes,1.2,100);
    // cout << "edges" << endl;
    // cout << graph.nodes_array[findMedoid(graph)].edges.size() << endl;



    return 0;
}

