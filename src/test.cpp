
#include "acutest.hpp"
#include "main.hpp"
#include <iostream>
#include <assert.h>
#include <cmath>
#include <vector>
#include <set>
#include <fstream>



void test_euclideanDistance() {// Unit Test for euclideanDistance
    vector<float> a = {1.0, 2.0, 3.0};
    vector<float> b = {4.0, 5.0, 6.0};
    float result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 5.196152) < 1e-6);

    a = {0.0, 0.0, 0.0};
    b = {0.0, 0.0, 0.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 0.0) < 1e-6);

    a = {1.0, 0.0, 0.0};
    b = {0.0, 1.0, 0.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - sqrt(2.0)) < 1e-6);

    a = {1.0, 2.0};
    b = {4.0, 6.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 5.0) < 1e-6);
}

void test_Ran_permutation() {// Unit Test for Ran_permutation
    int n = 10;
    vector<int> result = Ran_permutation(n);

    // Check if the result has the correct size
    TEST_CHECK(static_cast<int>(result.size()) == n);

    // Check if the result contains all numbers from 0 to n-1
    set<int> unique_elements(result.begin(), result.end());
    TEST_CHECK(static_cast<int>(unique_elements.size()) == n);
    for (int i = 0; i < n; ++i) {
        TEST_CHECK(unique_elements.find(i) != unique_elements.end());
    }
}


void setup_dummy_graph(Graph &graph) {// Helper function to set up a dummy graph
    graph.nodes_array.resize(3);
    graph.nodes_array[0].point = {0.0, 0.0};
    graph.nodes_array[1].point = {1.0, 1.0};
    graph.nodes_array[2].point = {2.0, 2.0};
    graph.nodes_array[0].edges = {1, 2};
    graph.nodes_array[1].edges = {0};
    graph.nodes_array[2].edges = {0};
        // Set up a dummy distance matrix
    graph.distance_matrix = {{0.0, 1.414, 2.828},
                             {1.414, 0.0, 1.414},
                             {2.828, 1.414, 0.0}};


}

void test_GreedySearch() {
    // Create a simple graph
    int num_nodes = 3;
    int out_degree = 2;
    int dimension = 2;
    Graph graph(num_nodes, out_degree, dimension);
    setup_dummy_graph(graph);
    
    // Query point
    int xq = 1;  // Index of the query node in the distance matrix

    // Parameters
    int k = 2;
    int L = 3;
    int medoid = findMedoid(graph);

    // Expected result
    vector<int> expected_result = {1, 0};  // Adjust expected result based on dummy data
    set<int> expected_visited = {0, 1, 2};

    // Run GreedySearch with isQuery set to false (use distance_matrix for base vectors)
    auto [result, visited] = GreedySearch(graph, xq, k, L, medoid, false);

    // Check results for base vector distances
    TEST_CHECK(result == expected_result);
    TEST_CHECK(visited == expected_visited);

}

// Unit Test for RobustPrune
void test_RobustPrune(void) {
    int num_nodes = 3;
    int out_degree = 2;
    int dimension = 2;
    Graph graph(num_nodes, out_degree, dimension);
    setup_dummy_graph(graph);

    int p = 0;  // Node to prune
    float alpha = 1.2;
    int R = 2;
    std::set<int> V = {1, 2};  // Visited set

    RobustPrune(graph, p, V, alpha, R);
    
    // Test the expected size of pruned edges and the presence of some edges
    TEST_CHECK(graph.nodes_array[p].edges.size() <= static_cast<size_t>(R));
    TEST_CHECK(graph.nodes_array[p].edges.count(1) || graph.nodes_array[p].edges.count(2));
}


void test_VamanaIndexing() {
    int num_nodes = 3;
    int out_degree = 2;
    int dimension = 2;
    Graph graph(num_nodes, out_degree, dimension);
    setup_dummy_graph(graph);

    int L = 3;
    int R = 2;
    float alpha = 1.2;
    int medoid = findMedoid(graph);
    VamanaIndexing(graph, L, R, alpha,medoid);

    // Check if the graph has been indexed correctly
    for (int i = 0; i < num_nodes; ++i) {
        TEST_CHECK(graph.nodes_array[i].edges.size() <= static_cast<size_t>(R));
    }



}

TEST_LIST = {
    {"test_euclideanDistance", test_euclideanDistance},
    {"test_Ran_permutation", test_Ran_permutation},
    {"test_GreedySearch", test_GreedySearch},
    {"test_RobustPrune", test_RobustPrune},
    {"test_VamanaIndexing", test_VamanaIndexing},
    {NULL, NULL}
};



