#include <bits/stdc++.h>
using namespace std;

void printArray(const vector<int>& arr) {
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i] << (i + 1 < arr.size() ? " " : "");
    }
    cout << "\n";
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    long long comparisons = 0, swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            swaps++;
        }
        cout << "Pass " << i + 1 << ": ";
        printArray(arr);
    }

    cout << "\nSorted Array: ";
    printArray(arr);
    cout << "Total Comparisons: " << comparisons << "\n";
    cout << "Total Swaps: " << swaps << "\n";

    return 0;
}

ALGORITHM SelectionSort(A, n)
    swaps ← 0

    FOR i ← 0 TO n - 2 DO
        min_idx ← i
        FOR j ← i + 1 TO n - 1 DO
            IF A[j] < A[min_idx] THEN
                min_idx ← j
            END IF
        END FOR

        IF min_idx ≠ i THEN
            SWAP(A[i], A[min_idx])
            swaps ← swaps + 1
        END IF
    END FOR

    RETURN swaps
END ALGORITHM
