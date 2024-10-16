#include <vector>
using namespace std;

float euclideanDistance(const vector<float>& a, const vector<float>& b) 
vector<vector<float>> fvecs_read(const string& filename)
struct Node {
    vector<float> point;  // Point in the dataset, represented as a vector of floats
    vector<int> edges;    // Outgoing edges, i.e., indices of neighboring nodes
};

struct Graph {
    vector<Node> nodes_array;  // Array of nodes
    int R;  // Out-degree number (max number of neighbors)
    int number_of_nodes;  // Number of nodes in the graph
    int dimension;  // Dimension of the points (vector size)
    
    // Constructor to initialize the graph
    Graph(int num_nodes, int out_degree, int dim) : number_of_nodes(num_nodes), R(out_degree), dimension(dim) {
        nodes_array.resize(num_nodes);  // Resize the nodes array to hold num_nodes nodes
    }
};
