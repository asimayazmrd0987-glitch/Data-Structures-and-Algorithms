#include <iostream>
#include <vector>
using namespace std;

// Works even if the values are not sorted. O(n) time.
int linearSearch(const vector<int>& a, int key) {
    for (int i = 0; i < static_cast<int>(a.size()); i++)
        if (a[i] == key) return i;
    return -1;
}

// Sorted input only. Keep looking left after a match to find the first one.
int binarySearch(const vector<int>& a, int key) {
    int left = 0, right = static_cast<int>(a.size()) - 1;
    int answer = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid] < key) left = mid + 1;
        else {
            if (a[mid] == key) answer = mid;
            right = mid - 1;
        }
    }
    return answer;
}

int main() {
    vector<int> a = {2, 4, 4, 8, 13};
    for (int key : {4, 7, 13})
        cout << key << ": " << linearSearch(a, key) << " " << binarySearch(a, key) << '\n';
}
