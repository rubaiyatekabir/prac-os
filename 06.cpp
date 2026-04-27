// Preemptive SJF / SRTF Scheduling
// SRTF = Shortest Remaining Time First

#include <bits/stdc++.h>   // Includes all standard C++ libraries
using namespace std;

int main()
{
    int n;   // Number of processes
    cin >> n;

    int at[n];    // Arrival Time
    int bt[n];    // Burst Time
    int rt[n];    // Remaining Time
    int wt[n];    // Waiting Time
    int tat[n];   // Turnaround Time

    // Input arrival time and burst time for each process
    for(int i = 0; i < n; i++)
    {
        cin >> at[i] >> bt[i];

        // Initially remaining time is equal to burst time
        rt[i] = bt[i];
    }

    int time = 0;        // Current CPU time
    int completed = 0;   // Number of completed processes

    float totalWT = 0;
    float totalTAT = 0;

    // Continue until all processes are completed
    while(completed < n)
    {
        int idx = -1;        // Index of selected process
        int minRT = 100000;  // Large value to find minimum remaining time

        // Find process with shortest remaining time among arrived processes
        for(int i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0 && rt[i] < minRT)
            {
                minRT = rt[i];
                idx = i;
            }
        }

        if(idx == -1)
        {
            // No process has arrived, so CPU stays idle
            time++;
        }
        else
        {
            // Run selected process for 1 time unit
            rt[idx]--;
            time++;

            // If process finishes
            if(rt[idx] == 0)
            {
                completed++;

                // Turnaround Time = Completion Time - Arrival Time
                tat[idx] = time - at[idx];

                // Waiting Time = Turnaround Time - Burst Time
                wt[idx] = tat[idx] - bt[idx];

                totalWT += wt[idx];
                totalTAT += tat[idx];
            }
        }
    }

    // Display result table
    cout << "\nP AT BT WT TAT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " "
             << at[i] << " "
             << bt[i] << " "
             << wt[i] << " "
             << tat[i] << endl;
    }

    // Display averages
    cout << "\nAverage WT = " << totalWT / n;
    cout << "\nAverage TAT = " << totalTAT / n;

    return 0;   // Program ends
}