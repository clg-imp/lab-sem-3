#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    double weight;
    double profit;
    double ratio;
};

int main() {
    int n;
    double W;
    cout << "Enter number of items: ";
    cin >> n;

    vector<Item> items(n);
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        cout << "Enter weight and profit for Item " << i + 1 << ": ";
        cin >> items[i].weight >> items[i].profit;
        items[i].ratio = items[i].profit / items[i].weight;
    }

    cout << "Enter knapsack capacity: ";
    cin >> W;

    // Sort by profit-to-weight ratio descending
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.ratio > b.ratio;
    });

    double totalProfit = 0.0, remaining = W;
    cout << "\nSelection Breakdown:\n";

    for (const auto& item : items) {
        if (remaining <= 0) break;
        if (item.weight <= remaining) {
            totalProfit += item.profit;
            remaining -= item.weight;
            cout << "Item " << item.id << ": 100% taken (Profit = " << item.profit << ")\n";
        } else {
            double fraction = remaining / item.weight;
            double gained = item.profit * fraction;
            totalProfit += gained;
            cout << "Item " << item.id << ": " << fixed << setprecision(2)
                 << (fraction * 100.0) << "% taken (Profit = " << gained << ")\n";
            remaining = 0;
        }
    }

    cout << fixed << setprecision(2) << "Maximum Total Profit: " << totalProfit << "\n";
    return 0;
}