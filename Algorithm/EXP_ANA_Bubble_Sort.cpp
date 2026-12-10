#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;
using namespace std::chrono;

void insertionSortBucket(vector<double>& bucket, long long& operations) {
    for (int i = 1; i < (int)bucket.size(); i++) {
        double key = bucket[i];
        int j = i - 1;
        while (j >= 0) {
            operations++;
            if (bucket[j] > key) {
                bucket[j + 1] = bucket[j];
                operations++;
                j--;
            } else {
                break;
            }
        }
        bucket[j + 1] = key;
    }
}

int bucketSort(vector<double>& arr, int m, long long& operations) {
    int n = (int)arr.size();
    vector<vector<double>> buckets(m);
    operations = 0;

    // Scatter elements into m buckets
    for (int i = 0; i < n; i++) {
        int idx = min(m - 1, (int)(arr[i] * m));
        buckets[idx].push_back(arr[i]);
        operations++;
    }

    int largestBucket = 0;
    int pos = 0;

    // Sort individual buckets and gather back
    for (int i = 0; i < m; i++) {
        largestBucket = max(largestBucket, (int)buckets[i].size());
        insertionSortBucket(buckets[i], operations);
        for (double val : buckets[i]) {
            arr[pos++] = val;
            operations++;
        }
    }
    return largestBucket;
}

int main() {
    const int n = 10000;
    const int m = 10000;
    mt19937 rng(42);
    uniform_real_distribution<double> uni(0.0, 0.999999);

    vector<pair<string, vector<double>>> cases(5);

    // 1. Uniform
    cases[0].first = "Uniform";
    cases[0].second.resize(n);
    for (int i = 0; i < n; i++) cases[0].second[i] = uni(rng);

    // 2. Two-cluster (clustered near 0.2 and 0.8)
    cases[1].first = "Two-cluster";
    cases[1].second.resize(n);
    normal_distribution<double> c1(0.2, 0.02), c2(0.8, 0.02);
    for (int i = 0; i < n; i++) {
        double v = (i % 2 == 0) ? c1(rng) : c2(rng);
        cases[1].second[i] = max(0.0, min(0.999999, v));
    }

    // 3. Highly-skewed (concentrated near 0 using power law x^4)
    cases[2].first = "Highly-skewed";
    cases[2].second.resize(n);
    for (int i = 0; i < n; i++) {
        double u = uni(rng);
        cases[2].second[i] = u * u * u * u;
    }

    // 4. Duplicate-heavy (only 5 distinct values)
    cases[3].first = "Duplicate-heavy";
    cases[3].second.resize(n);
    double vals[5] = {0.1, 0.3, 0.5, 0.7, 0.9};
    for (int i = 0; i < n; i++) cases[3].second[i] = vals[i % 5];

    // 5. Near-sorted
    cases[4].first = "Near-sorted";
    cases[4].second.resize(n);
    for (int i = 0; i < n; i++) cases[4].second[i] = (double)i / n;
    for (int i = 0; i < n; i += 20) {
        if (i + 1 < n) swap(cases[4].second[i], cases[4].second[i + 1]);
    }

    cout << left << setw(6) << "Case"
         << setw(18) << "Distribution"
         << setw(8) << "n"
         << setw(8) << "Range"
         << setw(12) << "Buckets(m)"
         << setw(16) << "Largest Bucket"
         << setw(14) << "Operations"
         << setw(20) << "Execution Time(us)"
         << setw(8) << "Sorted?" << "\n";
    cout << string(110, '-') << "\n";

    for (size_t idx = 0; idx < cases.size(); idx++) {
        long long operations = 0;
        auto start = high_resolution_clock::now();
        int largestBucket = bucketSort(cases[idx].second, m, operations);
        auto stop = high_resolution_clock::now();

        long long timeUs = duration_cast<microseconds>(stop - start).count();
        bool sorted = is_sorted(cases[idx].second.begin(), cases[idx].second.end());

        cout << left << setw(6) << (idx + 1)
             << setw(18) << cases[idx].first
             << setw(8) << n
             << setw(8) << "[0,1)"
             << setw(12) << m
             << setw(16) << largestBucket
             << setw(14) << operations
             << setw(20) << timeUs
             << setw(8) << (sorted ? "Yes" : "No") << "\n";
    }
    return 0;
}