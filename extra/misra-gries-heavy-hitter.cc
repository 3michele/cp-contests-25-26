#include <stdio.h>
#include <stdlib.h>
#include <unordered_map>
#include <vector>

/*
    Misra-Gries heavy hitter algorithm: given an array A[1,n] and a fixed integer T >= 2, return the set of elements in the array which appear 
    more than floor(n/T) times. Clearly, the maximum size of the returned set is T-1. 

    Streaming algorithm: useful only when the data comes with a very huge size. 

    RAM model
        Time complexity: O(n)*. 
        Space complexity: O(T). 
*/
std::vector<int> heavy_hitter(std::vector<int>& A, const size_t T)
{
    std::unordered_map<int, int> K = {};

    // Compute all the possible candidates (possible "heavy hitters")
    for (size_t i = 0; i < A.size(); i++) {
        int e = A[i];
        if (K.count(e)) 
            K[e] += 1;
        else {
            K[e] = 1;
            if (K.size() > T-1) {
                // Safe loop in the hashmap
                for (auto it = K.begin(); it != K.end(); ) {
                    it->second -= 1;
                    if (it->second == 0)
                        it = K.erase(it);
                    else 
                        it++;
                }
            }
        }
    }

    // Reset K
    for (auto &pair : K)
        pair.second = 0;

    // Compute real frequencies
    for (int &v : A) {
        if (K.count(v)) 
            K[v] += 1;
    }

    std::vector<int> res; 
    for (auto &pair : K)
        if (pair.second > A.size()/T) 
            res.push_back(pair.first);

    return res; 
}


int main(void)
{


    return 0;
}