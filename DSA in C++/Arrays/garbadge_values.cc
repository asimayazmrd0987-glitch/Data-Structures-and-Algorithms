#include<iostream>
using namespace std;

int main(){

    int cpp[5]{}; // Start at zero. Reading uninitialized integers is unsafe.

    for(int k=0; k<5; ++k) 
    {
        cout<<cpp[k]<<" ";
    }
}