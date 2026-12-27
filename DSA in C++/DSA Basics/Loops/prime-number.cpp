#include <iostream>
using namespace std;

bool isPrime(int n) {
    if (n < 2) return false;
    int i = 2;
    // A composite number has a factor no larger than its square root.
    while (i <= n / i) {
        if (n % i == 0) return false;
        i++;
    }
    return true;
}

int main() {
    int n;
    cout << "Enter a number: ";
    if (!(cin >> n)) return 1;
    cout << n << (isPrime(n) ? " is prime" : " is not prime") << endl;
}
