#include <vector>
#include <string>  // Include string header
#include <set>
using namespace std;

#ifndef MAIN_HPP
#define MAIN_HPP


    

struct Node {
    vector<float> point;  // Point in the dataset, represented as a vector of floats
    set<int> edges;    // Outgoing edges, i.e., indices of neighboring nodes
};


struct Graph {
    vector<Node> nodes_array;  // Array of nodes
    int R;  // Out-degree number (max number of neighbors)
    int number_of_nodes;  // Number of nodes in the graph
    int dimension;  // Dimension of the points (vector size)
    vector<vector<float>> distance_matrix;  // Matrix to store pairwise distances between nodes
    vector<vector<float>> query_distance_matrix;  // Matrix to store distances from each node to each query
    
    // Constructor to initialize the graph
    Graph(int num_nodes, int out_degree, int dim) 
        : R(out_degree), number_of_nodes(num_nodes), dimension(dim) {
        nodes_array.resize(num_nodes); // Resize the vector to accommodate nodes
        distance_matrix.resize(num_nodes, vector<float>(num_nodes, -1.0));  // Initialize distances as -1 (not calculated)
        query_distance_matrix.resize(num_nodes, vector<float>(num_nodes, -1.0));  // Initialize query distances as -1
    }
};

                            /* Calls for the functions */

float euclideanDistance(const vector<float>& a, const vector<float>& b);  
void precomputeQueryDistances(Graph& graph, const vector<vector<float>>& query_vectors);  
void VamanaIndexing(Graph &graph, int L, int R, float alpha,int s) ; // Function to perform Vamana Indexing
vector<int> Ran_permutation(int n); // Function for shuffling up to a n number 
int findMedoid(Graph& graph); // Function to calculate the medoid of the graph
vector<vector<float>> fvecs_read(const string& filename);  
void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R);
void fvecs_read_and_populate_graph(const string& filename, int R);  
pair<vector<int>, set<int>> GreedySearch(const Graph& graph, int xq, int k, int L, int medoid,bool isQuery, const vector<float>& query_vector) ;  
vector<float> precomputeSingularQueryDistances(Graph& graph, const vector<float>& query_vector);
#endif // MAIN_HPP