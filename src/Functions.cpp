#include <algorithm>
#include <vector>
#include <iostream>
#include <cmath> // For sqrt function

using namespace std;

float euclideanDistance(const vector<float>& a, const vector<float>& b) {
    float sum = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += pow(a[i] - b[i], 2); // Sum of squared differences
    }
    return sqrt(sum); // Return the Euclidean distance
}



vector<int> Ran_permutation(int n) {

    vector<int> Nums;
    
    // populating the vector with in order numbers 
    for (int i = 0 ;  i < n ; i++){ 
        Nums.push_back(i);
    }

    random_shuffle(Nums.begin(), Nums.end()); //shuffling them into a random order

    return Nums; // returns the vector with the random order numbers

}