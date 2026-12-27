#include <iostream>
using namespace std;

// What is the output of the following C++ code snippet?
int main(){
int x = 10;
// Intentional assignment: store 5 first. For a comparison use x == 5.
if ((x = 5)) {
    cout << "True";
} 
else {
    cout << "False";
}
}