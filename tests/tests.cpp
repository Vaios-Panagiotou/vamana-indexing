// #include "/home/users/sdi2100172/pro/project1/include/acutest.hpp"
// #include "/home/users/sdi2100172/pro/project1/src/Functions.cpp"
#include "/home/users/sdi2100133/project1/include/acutest.hpp"
#include "/home/users/sdi2100133/project1/src/Functions.cpp"
#include <iostream>
#include <assert.h>
#include <cmath>
#include <vector>
#include <set>
//#include <unordered_set>



void test_euclideanDistance() {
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
}




TEST_LIST = {
    {"test_euclideanDistance", test_euclideanDistance},
    {"test_Ran_permutation", test_Ran_permutation},
    {NULL, NULL}
};