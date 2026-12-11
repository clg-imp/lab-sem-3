#include <bits/stdc++.h>
using namespace std;

// Expected O(n) time on uniform distributions, O(n log n) worst-case cap
void bucketSortCP(vector<double>& a) {
    int n = (int)a.size();
    if (n <= 1) return;

    double min_val = *min_element(a.begin(), a.end());
    double max_val = *max_element(a.begin(), a.end());

    // All elements are identical; already sorted
    if (max_val == min_val) return;

    int num_buckets = n;
    vector<vector<double>> buckets(num_buckets);
    double range = max_val - min_val;
    for (double x : a) {
        int idx = (int)(((x - min_val) / range) * (num_buckets - 1));
        buckets[idx].push_back(x);
    }
    int pos = 0;
    for (auto& bucket : buckets) {
        if (bucket.size() <= 32) {
            for (int i = 1; i < (int)bucket.size(); ++i) {
                double key = bucket[i];
                int j = i - 1;
                while (j >= 0 && bucket[j] > key) {
                    bucket[j + 1] = bucket[j];
                    j--;
                }
                bucket[j + 1] = key;
            }
        } else sort(bucket.begin(), bucket.end());

        for (double val : bucket) a[pos++] = val;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<double> a = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};
    bucketSortCP(a);

    for (double x : a) cout << x << " ";
    cout << "\n";

    return 0;
}
