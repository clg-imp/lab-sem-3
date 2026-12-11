#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

void countingSortByDigit(vector<int>& arr, int exp, long long& operations) {
    int n = arr.size();
    vector<int> output(n),count(10,0);
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
        operations++;
    }
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
        operations++;
    }
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
        operations++;
    }
    arr = output;
}

int radixSort(vector<int>& arr, long long& operations) {
    operations = 0;
    int maxVal = *max_element(arr.begin(), arr.end());
    int passes = 0;

    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countingSortByDigit(arr, exp, operations);
        passes++;
    }
    return passes;
}

int main() {
    const int n = 10000;
    vector<int> maxValues = {99, 999, 9999, 99999, 999999, 9999999};
    mt19937 rng(42);

    cout << left << setw(6) << "Case"
         << setw(9) << "n"
         << setw(15) << "Maximum Value"
         << setw(11) << "Digits(d)"
         << setw(14) << "Digit Passes"
         << setw(14) << "Operations"
         << setw(20) << "Execution Time(us)"
         << setw(8) << "Sorted?" << "\n";
    cout << string(97, '-') << "\n";

    for (size_t idx = 0; idx < maxValues.size(); idx++) {
        int maxVal = maxValues[idx];
        int digits = (int)idx + 2;
        int minVal = maxVal / 10 + 1; 
        uniform_int_distribution<int> dist(minVal, maxVal);

        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = dist(rng);

        long long operations = 0;
        auto start = high_resolution_clock::now();
        int passes = radixSort(arr, operations);
        auto stop = high_resolution_clock::now();

        long long timeUs = duration_cast<microseconds>(stop - start).count();
        bool sorted = is_sorted(arr.begin(), arr.end());

        cout << left << setw(6) << (idx + 1)
             << setw(9) << n
             << setw(15) << maxVal
             << setw(11) << digits
             << setw(14) << passes
             << setw(14) << operations
             << setw(20) << timeUs
             << setw(8) << (sorted ? "Yes" : "No") << "\n";
    }
    return 0;
}

ALGORITHM RadixSort32(A, n)
    IF n ≤ 1 THEN
        RETURN
    END IF

    BASE ← 256
    MASK ← 255
    SIGN_BIT ← 2^31

    U ← ARRAY of size n
    temp ← ARRAY of size n

    // Map signed integers to monotonic unsigned integers
    FOR i ← 0 TO n - 1 DO
        U[i] ← A[i] XOR SIGN_BIT
    END FOR

    FOR shift ← 0 TO 24 STEP 8 DO
        count ← ARRAY of size BASE initialized to 0

        // 1. Count byte frequencies
        FOR i ← 0 TO n - 1 DO
            byte_val ← (U[i] >> shift) AND MASK
            count[byte_val] ← count[byte_val] + 1
        END FOR

        // 2. Prefix sums for 0-based starting offsets
        total ← 0
        FOR b ← 0 TO BASE - 1 DO
            c ← count[b]
            count[b] ← total
            total ← total + c
        END FOR

        // 3. Stable scatter into temp
        FOR i ← 0 TO n - 1 DO
            byte_val ← (U[i] >> shift) AND MASK
            temp[count[byte_val]] ← U[i]
            count[byte_val] ← count[byte_val] + 1
        END FOR

        SWAP(U, temp)
    END FOR

    // Restore original signed integers
    FOR i ← 0 TO n - 1 DO
        A[i] ← U[i] XOR SIGN_BIT
    END FOR
END ALGORITHM

