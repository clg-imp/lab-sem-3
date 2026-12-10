#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void printOptimalParens(const vector<vector<int>>& s, int i, int j) {
    if (i == j) {
        cout << "A" << i;
        return;
    }
    cout << "(";
    printOptimalParens(s, i, s[i][j]);
    printOptimalParens(s, s[i][j] + 1, j);
    cout << ")";
}

int main() {
    int n;
    cout << "Enter number of matrices: ";
    cin >> n;

    // Matrix A_i has dimensions p[i-1] x p[i]
    vector<int> p(n + 1);
    cout << "Enter " << n + 1 << " dimension values: ";
    for (int i = 0; i <= n; i++) {
        cin >> p[i];
    }

    vector<vector<long long>> m(n + 1, vector<long long>(n + 1, 0));
    vector<vector<int>> s(n + 1, vector<int>(n + 1, 0));

    // L is chain length
    for (int L = 2; L <= n; L++) {
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long cost = m[i][k] + m[k + 1][j] + 1LL * p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    cout << "Minimum Scalar Multiplications: " << m[1][n] << "\n";
    cout << "Optimal Parenthesization: ";
    printOptimalParens(s, 1, n);
    cout << "\n";

    return 0;
}