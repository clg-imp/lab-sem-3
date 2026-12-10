#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

struct Job {
    string id;
    int deadline;
    int profit;
};

int main() {
    int n;
    cout << "Enter number of jobs: ";
    cin >> n;

    vector<Job> jobs(n);
    int maxDeadline = 0;
    for (int i = 0; i < n; i++) {
        cout << "Enter Job ID, Deadline, and Profit for job " << i + 1 << ": ";
        cin >> jobs[i].id >> jobs[i].deadline >> jobs[i].profit;
        maxDeadline = max(maxDeadline, jobs[i].deadline);
    }

    // Sort jobs in descending order of profit
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        return a.profit > b.profit;
    });

    int slotsCount = min(n, maxDeadline);
    vector<string> slot(slotsCount + 1, "");
    int totalProfit = 0, scheduledCount = 0;

    for (const auto& job : jobs) {
        // Assign to latest free slot <= min(slotsCount, job.deadline)
        for (int t = min(slotsCount, job.deadline); t >= 1; t--) {
            if (slot[t].empty()) {
                slot[t] = job.id;
                totalProfit += job.profit;
                scheduledCount++;
                break;
            }
        }
    }

    cout << "\nScheduled Job Sequence: ";
    for (int t = 1; t <= slotsCount; t++) {
        if (!slot[t].empty()) {
            cout << slot[t] << " ";
        }
    }
    cout << "\nTotal Jobs Scheduled: " << scheduledCount << "\n";
    cout << "Maximum Total Profit: " << totalProfit << "\n";

    return 0;
}