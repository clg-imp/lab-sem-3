#include <bits/stdc++.h>
using namespace std;

void countingSortCP(vector<int>& a) {
    int n = a.size();
    if (n <= 1) return;

    int min_val = *min_element(a.begin(), a.end());
    int max_val = *max_element(a.begin(), a.end());
    int range = max_val - min_val + 1;

    vector<int> count(range, 0);
    vector<int> output(n);

    for (int x : a) {
        count[x - min_val]++;
    }
    for (int i = 1; i < range; ++i) {
        count[i] += count[i - 1];
    }
    for (int i = n - 1; i >= 0; --i) {
        int shifted = a[i] - min_val;
        output[count[shifted] - 1] = a[i];
        count[shifted]--;
    }

    a = move(output);
}

int main() {
    vector<int> a = {4, -2, 2, 8, -2, 3, 3, 1};
    countingSortCP(a);

    for (int x : a) cout << x << " ";
    cout << "\n";

    return 0;
}