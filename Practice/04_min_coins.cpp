#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// For small nonnegative targets and positive coin values, with unlimited copies.
int minCoins(const vector<int>& coins, int target) {
    if (target < 0) return -1;
    int impossible = target + 1;
    vector<int> best(target + 1, impossible);
    best[0] = 0;
    for (int sum = 1; sum <= target; sum++) {
        for (int coin : coins) {
            if (coin > 0 && coin <= sum && best[sum - coin] != impossible)
                best[sum] = min(best[sum], 1 + best[sum - coin]);
        }
    }
    return best[target] == impossible ? -1 : best[target];
}

int main() {
    // Greedy would pick 4 + 1 + 1. The best solution is 3 + 3.
    cout << minCoins({1, 3, 4}, 6) << '\n';
    cout << minCoins({2}, 3) << '\n';
    cout << minCoins({2}, 0) << '\n';
}
