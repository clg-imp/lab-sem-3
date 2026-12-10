#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;
using namespace std::chrono;

int linearSearch(const vector<int>& arr, int target, long long& comparisons) {
    comparisons = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        comparisons++;
        if (arr[i] == target) return i;
    }
    return -1;
}

int binarySearch(const vector<int>& arr, int target, long long& comparisons) {
    comparisons = 0;
    int low = 0, high = (int)arr.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    vector<int> sizes = {1000, 5000, 10000, 50000, 100000, 500000, 1000000};

    cout << left << setw(10) << "n"
         << setw(10) << "Case"
         << setw(20) << "Linear Comparisons"
         << setw(20) << "Binary Comparisons"
         << setw(18) << "Linear Time (us)"
         << setw(18) << "Binary Time (us)" << "\n";
    cout << string(96, '-') << "\n";

    volatile int sink = 0; // Prevents dead-code elimination by compiler

    for (int n : sizes) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = i + 1;

        struct TestCase {
            string name;
            int linearTarget;
            int binaryTarget;
        };

        vector<TestCase> cases = {
            {"Best",    arr[0],             arr[(n - 1) / 2]},
            {"Average", arr[n / 2],         arr[n / 3]},
            {"Worst",   -1,                 -1}
        };

        for (const auto& tc : cases) {
            long long linComp = 0, binComp = 0;

            auto t1 = high_resolution_clock::now();
            sink = linearSearch(arr, tc.linearTarget, linComp);
            auto t2 = high_resolution_clock::now();
            double linTimeUs = duration_cast<nanoseconds>(t2 - t1).count() / 1000.0;

            auto t3 = high_resolution_clock::now();
            sink = binarySearch(arr, tc.binaryTarget, binComp);
            auto t4 = high_resolution_clock::now();
            double binTimeUs = duration_cast<nanoseconds>(t4 - t3).count() / 1000.0;

            cout << left << setw(10) << n
                 << setw(10) << tc.name
                 << setw(20) << linComp
                 << setw(20) << binComp
                 << setw(18) << fixed << setprecision(3) << linTimeUs
                 << setw(18) << fixed << setprecision(3) << binTimeUs << "\n";
        }
    }
    return 0;
}