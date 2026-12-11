#include <bits/stdc++.h>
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

ALGORITHM HoarePartition(A, low, high)
    rand_idx ← RANDOM_INT(low, high)
    SWAP(A[low], A[rand_idx])
    pivot ← A[low]

    i ← low - 1
    j ← high + 1

    WHILE TRUE DO
        REPEAT
            i ← i + 1
        UNTIL A[i] ≥ pivot

        REPEAT
            j ← j - 1
        UNTIL A[j] ≤ pivot

        IF i ≥ j THEN
            RETURN j
        END IF

        SWAP(A[i], A[j])
    END WHILE
END ALGORITHM

ALGORITHM QuickSort(A, low, high)
    WHILE low < high DO
        p ← HoarePartition(A, low, high)

        // Recurse on smaller subarray, loop on larger subarray
        IF (p - low) < (high - p) THEN
            QuickSort(A, low, p)
            low ← p + 1
        ELSE
            QuickSort(A, p + 1, high)
            high ← p
        END IF
    END WHILE
END ALGORITHM
