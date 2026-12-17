#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int table[10];
bool insertKey(int key) {
    for (int i=0;i<10;i++) {
        int pos=(key%10+i)%10;
        if (table[pos]==-1) {
            table[pos]=key;
            return true;
        }
    }
    return false;
}
int findKey(int key) {
    for (int i=0;i<10;i++) {
        int pos=(key%10+i)%10;
        if (table[pos]==-1) break;
        if (table[pos]==key) return pos;
    }
    return -1;
}
int main() {
    fill(table,table+10,-1);
    vector<int> buckets[10];
    for (int key:{12,25,34,15,35}) {
        if (!insertKey(key)) cout << "Full";
        buckets[key%10].push_back(key);
    }
    for (int x:table) cout << x << " ";
    cout << endl << "Positions " << findKey(35) << " " << findKey(45);
    cout << endl << "Bucket 5 ";
    for (int x:buckets[5]) cout << x << " ";
}
