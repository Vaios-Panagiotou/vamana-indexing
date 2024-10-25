#include <vector>
#include <string>  // Include string header
// #include </home/users/sdi2100172/pro/project1/src/Functions.cpp>
// #include </home/users/sdi2100172/pro/project1/src/GreedySearch.cpp>
// #include </home/users/sdi2100133/project1/src/Functions.cpp>
// #include </home/users/sdi2100133/project1/src/GreedySearch.cpp>
#include <set>
using namespace std;

#ifndef MAIN_HPP
#define MAIN_HPP




// // concept using pointers to locate neighbours
// struct NNode {
//     vector<float> point;  // Point in the dataset, represented as a vector of floats
//     vector<NNode *> connections; // connects to N numbers of other nodes (it's neighbours)
//     int dis; // The distance of the Destination node 
// };


struct Node {
    vector<float> point;  // Point in the dataset, represented as a vector of floats
    set<int> edges;    // Outgoing edges, i.e., indices of neighboring nodes
};


struct Graph {
    vector<Node> nodes_array;  // Array of nodes
    int R;  // Out-degree number (max number of neighbors)
    int number_of_nodes;  // Number of nodes in the graph
    int dimension;  // Dimension of the points (vector size)
    
    // Constructor to initialize the graph
    Graph(int num_nodes, int out_degree, int dim) 
        : R(out_degree), number_of_nodes(num_nodes), dimension(dim) {
        nodes_array.resize(num_nodes); // Resize the vector to accommodate nodes
    }
};

extern Graph graph;

                            /* Calls for the functions */

pair<vector<int>, set<int>> GreedySearch(const Graph& graph, const vector<float>& xq, int k, int L, int medoid);
float euclideanDistance(const vector<float>& a, const vector<float>& b); // Function to calculate the Euclidean distance between two vectors
vector<int> Ran_permutation(int n); // Function for shuffling up to a n number 
vector<vector<float>> fvecs_read(const string& filename);  // Function to read vectors from a .fvecs file
void fvecs_read_and_populate_graph(const string& filename, int R); // Function to read vectors from a .fvecs file and populate the graph
void RobustPrune(Graph& graph, int p, set<int>& V, float alpha, int R); // Function to perform RobustPrune on a node
#endif // MAIN_HPP
