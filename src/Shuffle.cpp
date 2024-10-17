#include <algorithm>
#include <vector>
#include <iostream>

using namespace std;

vector<int> Ran_permutation(int n) {

    vector<int> Nums;
    
    // populating the vector with in order numbers 
    for (int i = 0 ;  i < n ; i++){ 
        Nums.push_back(i);
    }

random_shuffle(Nums.begin(), Nums.end()); //shuffling them into a random order

return Nums; // returns the vector with the random order numbers

}