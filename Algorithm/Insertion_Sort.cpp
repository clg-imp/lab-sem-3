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

    long long comparisons = 0, shifts = 0;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else break;
        }
        arr[j + 1] = key;

        cout << "Pass " << i << ": ";
        printArray(arr);
    }

    cout << "\nSorted Array: ";
    printArray(arr);
    cout << "Total Comparisons: " << comparisons << "\n";
    cout << "Total Shifts: " << shifts << "\n";

    return 0;
}

ALGORITHM InsertionSort(A, n)
    shifts ← 0

    FOR i ← 1 TO n - 1 DO
        key ← A[i]
        j ← i - 1

        WHILE j ≥ 0 AND A[j] > key DO
            A[j + 1] ← A[j]
            shifts ← shifts + 1
            j ← j - 1
        END WHILE

        A[j + 1] ← key
    END FOR

    RETURN shifts
END ALGORITHM
