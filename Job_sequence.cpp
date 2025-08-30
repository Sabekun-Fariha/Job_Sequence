#include <bits/stdc++.h>
using namespace std;

struct Job
{
    string id;
    int deadline;
    int profit;
};

// Comparator to sort jobs by profit in descending order
bool compare(Job a, Job b)
{
    return a.profit > b.profit;
}

pair<vector<string>, int> jobScheduling(vector<Job> jobs, int n, int maxDeadline)
{
    // Sort jobs by profit in descending order
    sort(jobs.begin(), jobs.end(), compare);

    vector<string> slot(maxDeadline + 1, ""); // index 1-based
    int totalProfit = 0;

    for(int i = 0; i < n; i++)
    {
        // Try to find a slot for this job before its deadline
        for(int t = jobs[i].deadline; t > 0; t--)
        {
            if(slot[t] == "")   // Slot is free
            {
                slot[t] = jobs[i].id;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }

    return{slot, totalProfit};
}

int main()
{
    cout << "     ~~~ JOB SEQUENCING ALGORITHM ~~~\n\n" << endl;
    int n;
    cout<<"Enter the number of jobs: ";
    cin >> n;
    cout << endl;

    vector<Job> jobs(n);
    int maxDeadline = 0;

    cout<<" JobID   Deadline  Profit"<<endl;
    cout<<"------------------------------------"<<endl;

    for (int i = 0; i < n; i++)
    {
        //cout<<"Job Id: ";
        cin >> jobs[i].id;

        //cout<<"Deadline: ";
        cin >> jobs[i].deadline;

        //cout<<"Profit: ";
        cin >> jobs[i].profit;
        cout<<endl;

        maxDeadline = max(maxDeadline, jobs[i].deadline);
    }

    auto result = jobScheduling(jobs, n, maxDeadline);
    vector<string> slot = result.first;
    int totalProfit = result.second;

    // Output sequence of jobs
    cout << "Job Sequence: ";
    for(int i = 1; i <= maxDeadline; i++)
    {
        if(slot[i] != "")
        {
            cout << slot[i] << " ";
        }

    }

    cout << "\nTotal Profit: " << totalProfit << endl;
    cout<<endl;

    return 0;
}

