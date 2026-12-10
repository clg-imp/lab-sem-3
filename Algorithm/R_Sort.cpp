#include <bits/stdc++.h>
using namespace std;

// Fast LSD Radix Sort for 32-bit signed integers: O(4 * (n + 256)) time, O(n) space
void radixSort32(vector<int>& a) {
    int n = (int)a.size();
    if (n <= 1) return;

    const int BITS = 8;
    const int BASE = 1 << BITS;      // 256
    const int MASK = BASE - 1;       // 0xFF
    const uint32_t SIGN_BIT = 1u << 31;

    vector<uint32_t> u(n), temp(n);
    for (int i = 0; i < n; ++i) {
        // Flip sign bit so negative numbers sort before non-negative numbers
        u[i] = static_cast<uint32_t>(a[i]) ^ SIGN_BIT;
    }

    int cnt[BASE];
    for (int shift = 0; shift < 32; shift += BITS) {
        memset(cnt, 0, sizeof(cnt));

        // 1. Count byte frequencies
        for (int i = 0; i < n; ++i) {
            cnt[(u[i] >> shift) & MASK]++;
        }

        // 2. Prefix sums for starting offsets (0-based)
        int total = 0;
        for (int b = 0; b < BASE; ++b) {
            int c = cnt[b];
            cnt[b] = total;
            total += c;
        }

        // 3. Stable scatter into temp buffer
        for (int i = 0; i < n; ++i) {
            int byte_val = (u[i] >> shift) & MASK;
            temp[cnt[byte_val]++] = u[i];
        }

        u.swap(temp);
    }

    // Restore original signed values
    for (int i = 0; i < n; ++i) {
        a[i] = static_cast<int>(u[i] ^ SIGN_BIT);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> a = {170, -45, 75, -90, 802, 24, 2, 0, -1000000000, 1000000000};
    radixSort32(a);

    for (int x : a) cout << x << " ";
    cout << "\n";

    return 0;
}