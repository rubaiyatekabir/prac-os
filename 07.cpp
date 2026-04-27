#include <bits/stdc++.h>   // Includes all standard C++ libraries
using namespace std;

int main()
{
    int n, tq;   // n = number of processes, tq = time quantum
    cin >> n;

    int at[n];    // Arrival Time
    int bt[n];    // Burst Time
    int rt[n];    // Remaining Time
    int wt[n];    // Waiting Time
    int tat[n];   // Turnaround Time

    // Input arrival time and burst time
    for(int i = 0; i < n; i++)
    {
        cin >> at[i] >> bt[i];

        // Initially remaining time = burst time
        rt[i] = bt[i];
    }

    // Input time quantum
    cin >> tq;

    queue<int> q;          // Ready queue for Round Robin
    bool inQueue[n] = {false};   // Tracks if process is already in queue

    int time = 0;          // Current CPU time
    int completed = 0;     // Number of completed processes

    float totalWT = 0;
    float totalTAT = 0;

    // Add processes that arrive at time 0 into ready queue
    for(int i = 0; i < n; i++)
    {
        if(at[i] == 0)
        {
            q.push(i);
            inQueue[i] = true;
        }
    }

    // Continue until all processes finish
    while(completed < n)
    {
        // If queue is empty, CPU is idle
        if(q.empty())
        {
            time++;

            // Add any newly arrived process
            for(int i = 0; i < n; i++)
            {
                if(at[i] <= time && rt[i] > 0 && !inQueue[i])
                {
                    q.push(i);
                    inQueue[i] = true;
                }
            }

            continue;
        }

        // Get first process from queue
        int i = q.front();
        q.pop();

        // Process runs for minimum of:
        // time quantum OR remaining time
        int run = min(tq, rt[i]);

        time += run;
        rt[i] -= run;

        // Add newly arrived processes during execution
        for(int j = 0; j < n; j++)
        {
            if(at[j] <= time && rt[j] > 0 && !inQueue[j])
            {
                q.push(j);
                inQueue[j] = true;
            }
        }

        // If process still has remaining time
        if(rt[i] > 0)
        {
            // Put it back in queue for next turn
            q.push(i);
        }
        else
        {
            // Process finished
            completed++;

            // Turnaround Time = Completion Time - Arrival Time
            tat[i] = time - at[i];

            // Waiting Time = Turnaround Time - Burst Time
            wt[i] = tat[i] - bt[i];

            totalWT += wt[i];
            totalTAT += tat[i];
        }
    }

    // Output table
    cout << "\nP AT BT WT TAT\n";

    for(int i = 0; i < n; i++)
    {
        cout << "P" << i + 1 << " "
             << at[i] << " "
             << bt[i] << " "
             << wt[i] << " "
             << tat[i] << endl;
    }

    // Show decimal values with 2 digits
    cout << fixed << setprecision(2);

    // Average waiting and turnaround time
    cout << "\nAverage WT = " << totalWT / n;
    cout << "\nAverage TAT = " << totalTAT / n;

    return 0;   // Program ends
}