#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;
using namespace std::chrono;

int lomutoPartition(vector<int>& arr, int low, int high, long long& comparisons) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Uses tail-call elimination on the larger partition to keep stack depth O(log n)
// even on n = 1,000,000 worst-case inputs.
void quickSort(vector<int>& arr, int low, int high, long long& comparisons) {
    while (low < high) {
        int p = lomutoPartition(arr, low, high, comparisons);
        if (p - low < high - p) {
            quickSort(arr, low, p - 1, comparisons);
            low = p + 1;
        } else {
            quickSort(arr, p + 1, high, comparisons);
            high = p - 1;
        }
    }
}

// Constructs a permutation of [low..high] where arr[high] is always the exact median
vector<int> generateBestCase(int low, int high) {
    if (low > high) return {};
    if (low == high) return {low};

    int mid = low + (high - low) / 2;
    vector<int> left = generateBestCase(low, mid - 1);
    vector<int> right = generateBestCase(mid + 1, high);

    vector<int> res;
    res.reserve(high - low + 1);
    res.insert(res.end(), left.begin(), left.end());
    if (!right.empty()) {
        res.push_back(right.back());
        res.insert(res.end(), right.begin(), right.end() - 1);
    }
    res.push_back(mid);
    return res;
}

int main() {
    vector<int> sizes = {1000, 5000, 10000, 50000, 100000, 500000, 1000000};
    mt19937 rng(42);

    cout << left << setw(12) << "n"
         << setw(12) << "Case"
         << setw(18) << "Comparisons"
         << setw(20) << "Execution Time (ms)" << "\n";
    cout << string(62, '-') << "\n";

    for (int n : sizes) {
        vector<int> bestArr = generateBestCase(1, n);

        vector<int> worstArr(n);
        for (int i = 0; i < n; i++) worstArr[i] = i + 1;

        vector<int> avgArr = worstArr;
        shuffle(avgArr.begin(), avgArr.end(), rng);

        vector<pair<string, vector<int>>> inputs = {
            {"Best",    bestArr},
            {"Average", avgArr},
            {"Worst",   worstArr}
        };

        for (auto& item : inputs) {
            long long comparisons = 0;
            auto start = high_resolution_clock::now();
            quickSort(item.second, 0, n - 1, comparisons);
            auto stop = high_resolution_clock::now();

            double timeMs = duration_cast<microseconds>(stop - start).count() / 1000.0;

            cout << left << setw(12) << n
                 << setw(12) << item.first
                 << setw(18) << comparisons
                 << setw(20) << fixed << setprecision(3) << timeMs << "\n";
        }
    }
    return 0;
}