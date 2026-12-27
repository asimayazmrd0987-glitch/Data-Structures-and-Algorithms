// I poured my heart into writing this code! If it helps you even a little, please consider leaving a star on GitHub—your support truly means the world to me.
#include <iostream>
using namespace std;

int main() {
    int x = 10;

    {
        int y = 20;
        cout << x; 
        cout << y; 
    }

    cout << x << endl;
    // cout << y; // y only exists inside the inner block.
}
