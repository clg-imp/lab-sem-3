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

ALGORITHM CountingSort(A, n)
    IF n ≤ 1 THEN
        RETURN
    END IF

    min_val ← MIN(A)
    max_val ← MAX(A)
    range ← max_val - min_val + 1

    count ← ARRAY of size range initialized to 0
    output ← ARRAY of size n

    // 1. Frequency count
    FOR i ← 0 TO n - 1 DO
        count[A[i] - min_val] ← count[A[i] - min_val] + 1
    END FOR

    // 2. Prefix sums for ending positions
    FOR i ← 1 TO range - 1 DO
        count[i] ← count[i] + count[i - 1]
    END FOR

    // 3. Stable placement from right to left
    FOR i ← n - 1 DOWNTO 0 DO
        shifted ← A[i] - min_val
        output[count[shifted] - 1] ← A[i]
        count[shifted] ← count[shifted] - 1
    END FOR

    A ← output
END ALGORITHM
