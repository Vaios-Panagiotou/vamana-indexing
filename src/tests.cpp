#include "acutest.hpp"
#include "main.hpp"
#include <iostream>
#include <assert.h>
#include <cmath>
#include <vector>
#include <set>
#include <fstream>

// Unit Test for euclideanDistance
void test_euclideanDistance() {
    // Standard test with positive coordinates
    vector<float> a = {1.0, 2.0, 3.0};
    vector<float> b = {4.0, 5.0, 6.0};
    float result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 5.196152) < 1e-6);

    // Test with zero distances 
    a = {0.0, 0.0, 0.0};
    b = {0.0, 0.0, 0.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 0.0) < 1e-6);

    // Test with one-dimensional distance
    a = {1.0, 0.0, 0.0};
    b = {0.0, 1.0, 0.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - sqrt(2.0)) < 1e-6);

    // Test with smaller dimensions
    a = {1.0, 2.0};
    b = {4.0, 6.0};
    result = euclideanDistance(a, b);
    TEST_CHECK(fabs(result - 5.0) < 1e-6);


}

// Unit Test for Ran_permutation
void test_Ran_permutation() {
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

    // Check if permutation has at least one shuffled element
    bool is_shuffled = false;
    for (int i = 0; i < n; ++i) {
        if (result[i] != i) {
            is_shuffled = true;
            break;
        }
    }
    TEST_CHECK(is_shuffled);
}

// Helper function to set up a dummy graph
void setup_dummy_graph(Graph &graph) {
    graph.nodes_array.resize(3);
    for (int i = 0; i < 3; ++i) {
        graph.nodes_array[i].prev_index = i;
    }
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

// Unit Test for GreedySearch
void test_GreedySearch() {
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
    int medoid = findMedoid_old(graph);

    // Expected result
    vector<int> expected_result = {1, 0};  // Adjusted for dummy data
    set<int> expected_visited = {0, 1, 2};

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    // Run GreedySearch with isQuery set to false (using base distance_matrix)
    auto [result, visited] = GreedySearch(graph, xq, k, L, medoid, false, base_distances);

    // Check results
    TEST_CHECK(result == expected_result);
    TEST_CHECK(visited == expected_visited);

    // Verify behavior with a higher L value
    L = 10;
    auto [result_large_L, visited_large_L] = GreedySearch(graph, xq, k, L, medoid, false, base_distances);
    TEST_CHECK(result_large_L == expected_result);
    TEST_CHECK(visited_large_L == expected_visited);
}

// Unit Test for RobustPrune
void test_RobustPrune(void) {
    int num_nodes = 3;
    int out_degree = 2;
    int dimension = 2;
    Graph graph(num_nodes, out_degree, dimension);
    setup_dummy_graph(graph);

    int p = 0;
    float alpha = 1.2;
    int R = 2;
    std::set<int> V = {1, 2};

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    RobustPrune(graph, p, V, alpha, R, base_distances);

    // Check if pruning maintains edge limits
    TEST_CHECK(graph.nodes_array[p].edges.size() <= static_cast<size_t>(R));
    TEST_CHECK(graph.nodes_array[p].edges.count(1) || graph.nodes_array[p].edges.count(2));
}

// Unit Test for VamanaIndexing
void test_VamanaIndexing() {
    int num_nodes = 3;
    int out_degree = 2;
    int dimension = 2;
    Graph graph(num_nodes, out_degree, dimension);
    setup_dummy_graph(graph);

    int L = 3;
    int R = 2;
    float alpha = 1.2;
    int medoid = findMedoid_old(graph);

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    VamanaIndexing(graph, L, R, alpha, medoid, base_distances);

    // Check if the graph has been indexed correctly
    for (int i = 0; i < num_nodes; ++i) {
        TEST_CHECK(graph.nodes_array[i].edges.size() <= static_cast<size_t>(R));
    }

    // Check if each node has at least one neighbor
    for (int i = 0; i < num_nodes; ++i) {
        TEST_CHECK(!graph.nodes_array[i].edges.empty());
    }
}

void test_FilteredGreedySearch() {
    // Setup dummy graph
    Graph graph(3, 2, 2);
    setup_dummy_graph(graph);

    // Medoids
    unordered_map<float, int> medoids = {{1.0, 0}, {2.0, 1}, {3.0, 2}};
    set<int> medoid_set = {0, 1, 2};

    // Query point
    int xq = 1;
    int k = 2;
    int L = 3;
    float filter = -1;

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    auto [result, visited] = FilteredGreedySearch(graph, xq, k, L, medoids, filter, false, medoid_set);

    // Expected result
    vector<int> expected_result = {1, 0};
    set<int> expected_visited = {0, 1, 2};

    // Check results
    TEST_CHECK(result == expected_result);
    TEST_CHECK(visited == expected_visited);
}

void test_FilteredRobustPrune() {
    // Setup dummy graph
    Graph graph(3, 2, 2);
    setup_dummy_graph(graph);

    int p = 0;
    float alpha = 1.2;
    int R = 2;
    set<int> V = {1, 2};

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    FilteredRobustPrune(graph, p, V, alpha, R);

    // Check if pruning maintains edge limits
    TEST_CHECK(graph.nodes_array[p].edges.size() <= static_cast<size_t>(R));
    TEST_CHECK(graph.nodes_array[p].edges.count(1) || graph.nodes_array[p].edges.count(2));
}

void test_StitchedVamanaIndexing() {
    // Setup dummy graph
    Graph graph(3, 2, 2);
    setup_dummy_graph(graph);

    float alpha = 1.2;
    int L_small = 3;
    int R_small = 2;
    int R_stitched = 2;

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    auto [medoids, stitched_graph] = StitchedVamanaIndexing(graph, alpha, L_small, R_small, R_stitched, base_distances);

    // Check if the graph has been indexed correctly
    for (int i = 0; i < stitched_graph.number_of_nodes; ++i) {
        TEST_CHECK(stitched_graph.nodes_array[i].edges.size() <= static_cast<size_t>(R_stitched));
    }

    // Check if each node has at least one neighbor
    for (int i = 0; i < stitched_graph.number_of_nodes; ++i) {
        TEST_CHECK(!stitched_graph.nodes_array[i].edges.empty());
    }
}

void test_FilteredVamanaIndexing() {
    // Setup a dummy graph with 3 nodes
    Graph graph(3, 2, 2);
    setup_dummy_graph(graph);

    // Add filters to nodes
    graph.nodes_array[0].filter = 1.0;
    graph.nodes_array[1].filter = 2.0;
    graph.nodes_array[2].filter = 3.0;

    float alpha = 1.2;
    int L = 3;
    int R = 2;

    // Base distance matrix for testing
    vector<vector<float>> base_distances = {
        {0.0, 1.414, 2.828},
        {1.414, 0.0, 1.414},
        {2.828, 1.414, 0.0}
    };

    // Run FilteredVamanaIndexing
    auto medoids = FilteredVamanaIndexing(graph, alpha, L, R);

    // Check if the medoids map has correct size and keys
    TEST_CHECK(medoids.size() == 3); // One medoid per unique filter
    TEST_CHECK(medoids.count(1.0) > 0);
    TEST_CHECK(medoids.count(2.0) > 0);
    TEST_CHECK(medoids.count(3.0) > 0);

    // Check if the graph nodes respect the degree constraint
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        TEST_CHECK(graph.nodes_array[i].edges.size() <= static_cast<size_t>(R));
    }

    // Check if every node has at least one neighbor (valid connectivity)
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        TEST_CHECK(!graph.nodes_array[i].edges.empty());
    }

    // Verify bidirectional edges
    for (int i = 0; i < graph.number_of_nodes; ++i) {
        for (int neighbor : graph.nodes_array[i].edges) {
            TEST_CHECK(graph.nodes_array[neighbor].edges.count(i) > 0);
        }
    }
}
TEST_LIST = {
    {"test_euclideanDistance", test_euclideanDistance},
    {"test_Ran_permutation", test_Ran_permutation},
    {"test_GreedySearch", test_GreedySearch},
    {"test_RobustPrune", test_RobustPrune},
    {"test_VamanaIndexing", test_VamanaIndexing},
    {"test_FilteredGreedySearch", test_FilteredGreedySearch},
    {"test_FilteredRobustPrune", test_FilteredRobustPrune},
    {"test_StitchedVamanaIndexing", test_StitchedVamanaIndexing},
    {"test_FilteredVamanaIndexing", test_FilteredVamanaIndexing},
    {NULL, NULL}
};
