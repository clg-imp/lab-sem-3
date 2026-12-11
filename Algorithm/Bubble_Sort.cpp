#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    cout << "Original Array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";

    long long comparisons = 0, swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break; // Early termination if already sorted
    }

    cout << "Sorted Array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
    cout << "Total Comparisons: " << comparisons << "\n";
    cout << "Total Swaps: " << swaps << "\n";

    return 0;
}

ALGORITHM BubbleSort(A, n)
    swaps ← 0
    passes ← 0

    FOR i ← 0 TO n - 2 DO
        swapped ← FALSE
        FOR j ← 0 TO n - i - 2 DO
            IF A[j] > A[j + 1] THEN
                SWAP(A[j], A[j + 1])
                swaps ← swaps + 1
                swapped ← TRUE
            END IF
        END FOR

        IF swapped = FALSE THEN
            BREAK
        END IF
        passes ← passes + 1
    END FOR

    RETURN (swaps, passes)
END ALGORITHM
