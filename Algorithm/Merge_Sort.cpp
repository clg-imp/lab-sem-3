#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;
using namespace std::chrono;

void mergeArrays(vector<int>& arr, int left, int mid, int right, long long& comparisons) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<int>& arr, int left, int right, long long& comparisons) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid, comparisons);
    mergeSort(arr, mid + 1, right, comparisons);
    mergeArrays(arr, left, mid, right, comparisons);
}

// vector<int> generateAverageCase(int n, mt19937& rng) {
//     vector<int> arr(n);
//     iota(arr.begin(), arr.end(), 1);
//     shuffle(arr.begin(), arr.end(), rng);
//     return arr;
// }

// Generates an input that maximizes merge comparisons at every recursion level
void generateWorstCase(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    int n = right - left + 1;

    vector<int> temp(n);
    for (int i = 0; i < n; i++) temp[i] = arr[left + i];

    int idx = left;
    for (int i = 0; i < n; i += 2) arr[idx++] = temp[i];
    for (int i = 1; i < n; i += 2) arr[idx++] = temp[i];

    generateWorstCase(arr, left, mid);
    generateWorstCase(arr, mid + 1, right);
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
        vector<int> bestArr(n);
        for (int i = 0; i < n; i++) bestArr[i] = i + 1;

        vector<int> avgArr = bestArr;
        shuffle(avgArr.begin(), avgArr.end(), rng);

        vector<int> worstArr = bestArr;
        generateWorstCase(worstArr, 0, n - 1);

        vector<pair<string, vector<int>>> inputs = {
            {"Best",    bestArr},
            {"Average", avgArr},
            {"Worst",   worstArr}
        };

        for (auto& item : inputs) {
            long long comparisons = 0;
            auto start = high_resolution_clock::now();
            mergeSort(item.second, 0, n - 1, comparisons);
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

ALGORITHM MergeArrays(A, left, mid, right, temp)
    i ← left
    j ← mid + 1
    k ← left

    WHILE i ≤ mid AND j ≤ right DO
        IF A[i] ≤ A[j] THEN
            temp[k] ← A[i]
            i ← i + 1
        ELSE
            temp[k] ← A[j]
            j ← j + 1
        END IF
        k ← k + 1
    END WHILE

    WHILE i ≤ mid DO
        temp[k] ← A[i]
        i ← i + 1
        k ← k + 1
    END WHILE

    WHILE j ≤ right DO
        temp[k] ← A[j]
        j ← j + 1
        k ← k + 1
    END WHILE

    FOR idx ← left TO right DO
        A[idx] ← temp[idx]
    END FOR
END ALGORITHM

ALGORITHM MergeSort(A, left, right, temp)
    IF left ≥ right THEN
        RETURN
    END IF

    mid ← left + FLOOR((right - left) / 2)
    MergeSort(A, left, mid, temp)
    MergeSort(A, mid + 1, right, temp)
    MergeArrays(A, left, mid, right, temp)
END ALGORITHM

ALGORITHM BuildWorstCase(A, left, right)
    IF left ≥ right THEN
        RETURN
    END IF

    mid ← left + FLOOR((right - left) / 2)
    n ← right - left + 1
    temp ← ARRAY of size n

    FOR i ← 0 TO n - 1 DO
        temp[i] ← A[left + i]
    END FOR

    idx ← left
    FOR i ← 0 TO n - 1 STEP 2 DO
        A[idx] ← temp[i]
        idx ← idx + 1
    END FOR
    FOR i ← 1 TO n - 1 STEP 2 DO
        A[idx] ← temp[i]
        idx ← idx + 1
    END FOR

    BuildWorstCase(A, left, mid)
    BuildWorstCase(A, mid + 1, right)
END ALGORITHM
