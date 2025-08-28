#include <bits/stdc++.h>
using namespace std;

struct Job {
    string id;
    int deadline;
    int profit;
};

// Comparator to sort jobs by profit in descending order
bool compare(Job a, Job b) {
    return a.profit > b.profit;
}

int main() {
    int N;
    cout<<"Number of Jobs: ";
    cin >> N;

    vector<Job> jobs(N);
    int maxDeadline = 0;

    cout<<" JobID   Deadline  Profit"<<endl;
    cout<<"------------------------------------"<<endl;

    for (int i = 0; i < N; i++) {
       // cout<<"Job Id: ";
        cin >> jobs[i].id;
      //  cout<<"Deadline: ";
        cin >> jobs[i].deadline;
      //  cout<<"Profit: "; 
        cin >> jobs[i].profit;
      //  cout<<endl;
        maxDeadline = max(maxDeadline, jobs[i].deadline);
    }

    // Sort jobs by profit in descending order
    sort(jobs.begin(), jobs.end(), compare);

    vector<string> slot(maxDeadline + 1, ""); // index 1-based
    int totalProfit = 0;

    for (int i = 0; i < N; i++) {
        // Try to find a slot for this job before its deadline
        for (int t = jobs[i].deadline; t > 0; t--) {
            if (slot[t] == "") { // Slot is free
                slot[t] = jobs[i].id;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }

    // Output sequence of jobs
    cout << "Job Sequence: ";
    for (int i = 1; i <= maxDeadline; i++) {
        if (slot[i] != "")
            cout << slot[i] << " ";
    }
    cout << "\nTotal Profit: " << totalProfit << endl;
    cout<<endl;

    return 0;
}

