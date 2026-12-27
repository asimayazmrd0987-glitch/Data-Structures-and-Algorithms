// I poured my heart into writing this code! If it helps you even a little, please consider leaving a star on GitHub—your support truly means the world to me.
#include <iostream>
#include <vector>
using namespace std;

int main() {
    // Vector initialization
    vector<int> v = {1, 2, 3, 4, 5};
    
    // Traversing
    for(size_t i = 0; i < v.size(); i++) cout << v[i] << " ";
    for(int x : v) cout << x << " ";
    
    // 2D arrays / matrices
    vector<vector<int>> matrix(3, vector<int>(4, 0)); // 3x4 filled with 0
}