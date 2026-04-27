 #include <bits/stdc++.h>   // Includes all standard C++ libraries
using namespace std;

int main()
{
    int n;   // Number of processes

    cout << "Enter number of process: ";
    cin >> n;

    int at[n];    // Arrival Time
    int bt[n];    // Burst Time
    int p[n];     // Priority (smaller number = higher priority)
    int wt[n];    // Waiting Time
    int ct[n];    // Completion Time
    int tat[n];   // Turnaround Time
    int rt[n];    // Remaining/Status tracker

    int completed = 0;   // Number of finished processes
    int time = 0;        // Current CPU time

    // Input process data
    for(int i = 0; i < n; i++)
    {
        cin >> at[i] >> bt[i] >> p[i];

        // For non-preemptive version:
        // rt stores whether process is unfinished
        rt[i] = bt[i];
    }

    // Continue until all processes complete
    while(completed < n)
    {
        int hp = INT_MAX;   // Highest priority = smallest number
        int idx = -1;      // Selected process index

        // Find highest priority process among arrived processes
        for(int i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0 && p[i] < hp)
            {
                hp = p[i];
                idx = i;
            }
        }

        // No process available, CPU idle
        if(idx == -1)
        {
            time++;
        }
        else
        {
            // Run selected process completely
            time += bt[idx];

            completed++;

            // Mark process finished
            rt[idx] = 0;

            // Calculate times
            ct[idx] = time;            // Completion Time
            tat[idx] = ct[idx] - at[idx]; // Turnaround Time
            wt[idx] = tat[idx] - bt[idx]; // Waiting Time
        }
    }

    // Output table
    cout << "PID\tBT\tAT\tWT\tTAT\tCT\n";

    for(int i = 0; i < n; i++)
    {
        cout << i + 1 << "\t"
             << bt[i] << "\t"
             << at[i] << "\t"
             << wt[i] << "\t"
             << tat[i] << "\t"
             << ct[i] << endl;
    }

    return 0;   // Program ends
}