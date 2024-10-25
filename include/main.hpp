#include <vector>
#include <string>  // Include string header
// #include </home/users/sdi2100172/pro/project1/src/Functions.cpp>
// //#include </home/users/sdi2100172/pro/project1/src/GreedySearch.cpp>
// #include </home/users/sdi2100133/project1/src/Functions.cpp>
// #include </home/users/sdi2100133/project1/src/GreedySearch.cpp>
#include <set>
using namespace std;

#ifndef MAIN_HPP
#define MAIN_HPP

                            /* Calls for the functions */

float euclideanDistance(const vector<float>& a, const vector<float>& b);  // Added semicolon
vector<int> Ran_permutation(int n); // Function for shuffling up to a n number 
vector<vector<float>> fvecs_read(const string& filename);  // Added semicolon
void fvecs_read_and_populate_graph(const string& filename, int R);  // Added semicolon
vector<int> GreedySearch(const Graph& graph, const vector<float>& xq, int k, int L);


// concept using pointers to locate neighbours
struct NNode {
    vector<float> point;  // Point in the dataset, represented as a vector of floats
    vector<NNode *> connections; // connects to N numbers of other nodes (it's neighbours)
    int dis; // The distance of the Destination node 
};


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
        
#endif // MAIN_HPP
