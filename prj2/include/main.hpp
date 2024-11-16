#include <vector>
#include <string>  // Include string header
#include <set>
#include <unordered_map>

using namespace std;

#ifndef MAIN_HPP
#define MAIN_HPP

using namespace std;

struct Node {
    vector<float> point;  // Point in the dataset
    set<int> edges;       // Outgoing edges (neighbors)
    int filter;           // Associated filter (label)
};

struct Graph {
    vector<Node> nodes_array;  // Array of nodes
    int R;  // Out-degree number (max number of neighbors)
    int number_of_nodes;  // Number of nodes
    int dimension;  // Dimension of the points (vector size)
    vector<vector<float>> distance_matrix;  // Matrix to store pairwise distances between nodes
    vector<vector<float>> query_distance_matrix;  // Matrix to store distances from each node to each query
    unordered_map<int, vector<int>> filters_to_points;  // Map from filters to points

    // Constructor to initialize the graph
    Graph(int num_nodes, int out_degree, int dim) 
        : R(out_degree), number_of_nodes(num_nodes), dimension(dim) {
        nodes_array.resize(num_nodes);  // Resize vector for nodes
        distance_matrix.resize(num_nodes, vector<float>(num_nodes, -1.0));  // Initialize distance matrix
        query_distance_matrix.resize(num_nodes, vector<float>(num_nodes, -1.0));  // Initialize query distance matrix
    }
};

struct MultiGraph {
    vector<Graph> subgraphs;  // Vector to hold multiple subgraphs

    // Constructor to initialize the multigraph with a given number of subgraphs
    MultiGraph(int num_subgraphs, int num_nodes, int out_degree, int dim) {
        for (int i = 0; i < num_subgraphs; ++i) {
            subgraphs.emplace_back(num_nodes, out_degree, dim);
        }
    }

    // Function to add a new subgraph
    void addSubgraph(int num_nodes, int out_degree, int dim) {
        subgraphs.emplace_back(num_nodes, out_degree, dim);
    }
};

                            /* Calls for the functions */
void ReadQueryBin(const std::string& filepath, uint32_t num_dimensions, std::vector<std::vector<float>>& data);
void FilteredRobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R);
pair<vector<int>, set<int>> FilteredGreedySearch(const Graph& graph, int xq, int k, int L, const unordered_map<int, int>& medoids, int filter) ;
void FilteredVamanaIndexing(Graph& graph, float alpha, int L, int R);  // Function to perform Filtered Vamana Indexing 
void buildFiltersToPoints(Graph& graph);  // Function to build the filters_to_points map
unordered_map<int, int> FindMedoid(Graph& graph, int sample_size);
void ReadBin(const std::string& filepath, uint32_t num_dimensions, std::vector<std::vector<float>>& data);  // Function to read binary data
float euclideanDistance(const vector<float>& a, const vector<float>& b);  
void ReadGroundTruthBin(const std::string& filepath, std::vector<std::vector<int>>& ground_truth);
vector<int> Ran_permutation(int n);
void VamanaIndexing(Graph &graph, int L, int R, float alpha,int s) ;
pair<vector<int>, set<int>> GreedySearch(const Graph& graph, int xq, int k, int L, int medoid,bool isQuery);
void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R);
void StitchedVamanaIndexing(Graph& graph, float alpha, int L_small, int R_small, int R_stitched) ;
void precomputebaseDistances(Graph& graph, const vector<vector<float>>& base_vectors) ;
void precomputeQueryDistances(Graph& graph, const vector<vector<float>>& query_vectors);

#endif // MAIN_HPP
