#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {
    stack<int> s;
    string expr="82-3+";
    for (char c:expr) {
        if (c>='0' && c<='9') s.push(c-'0');
        else {
            if (s.size()<2 || (c!='+' && c!='-')) {
                cout << "Invalid";
                return 0;
            }
            int right=s.top(); s.pop();
            int left=s.top(); s.pop();
            s.push(c=='+' ? left+right : left-right);
        }
    }
    if (s.size()==1) cout << s.top();
    else cout << "Invalid";
}
