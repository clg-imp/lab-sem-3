#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, W;
    cout << "Enter number of items: ";
    cin >> n;

    vector<int> weight(n + 1), profit(n + 1);
    cout << "Enter weights of items: ";
    for (int i = 1; i <= n; i++) cin >> weight[i];

    cout << "Enter profits of items: ";
    for (int i = 1; i <= n; i++) cin >> profit[i];

    cout << "Enter knapsack capacity: ";
    cin >> W;

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (weight[i] <= w) {
                dp[i][w] = max(dp[i - 1][w], profit[i] + dp[i - 1][w - weight[i]]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    cout << "Maximum Profit: " << dp[n][W] << "\n";

    // Backtrack to find selected items
    cout << "Selected Items (1-indexed): ";
    int w = W;
    vector<int> selected;
    for (int i = n; i >= 1 && w > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(i);
            w -= weight[i];
        }
    }
    reverse(selected.begin(), selected.end());
    for (int idx : selected) cout << idx << " ";
    cout << "\n";

    return 0;
}