#include <iostream>   // For cin and cout
using namespace std;

int main()
{
    int n, m;   // n = number of processes, m = number of resource types

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[n][m];     // Allocation matrix: resources currently held by each process
    int request[n][m];   // Request matrix: resources each process is still requesting
    int avail[m];        // Available resources in the system

    // Input allocation matrix
    cout << "\nEnter Allocation Matrix:\n";
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> alloc[i][j];
        }
    }

    // Input request matrix
    cout << "\nEnter Request Matrix:\n";
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> request[i][j];
        }
    }

    // Input available resources
    cout << "\nEnter Available Resources:\n";
    for(int j = 0; j < m; j++)
    {
        cin >> avail[j];
    }

    bool finish[n] = {false};   // false = process not finished, true = process finished
    int work[m];                // Temporary available resources used for checking

    // Initially, work is same as available resources
    for(int j = 0; j < m; j++)
    {
        work[j] = avail[j];
    }

    int count = 0;   // Number of processes that can finish

    // Try to find processes that can complete
    while(count < n)
    {
        bool found = false;   // Checks if any process runs in this round

        for(int i = 0; i < n; i++)
        {
            // Only check unfinished processes
            if(!finish[i])
            {
                bool canRun = true;

                // Check if request of process i can be satisfied
                for(int j = 0; j < m; j++)
                {
                    if(request[i][j] > work[j])
                    {
                        canRun = false;
                        break;
                    }
                }

                // If process can run, assume it finishes
                if(canRun)
                {
                    // After finishing, process releases allocated resources
                    for(int j = 0; j < m; j++)
                    {
                        work[j] += alloc[i][j];
                    }

                    finish[i] = true;   // Mark process as finished
                    found = true;       // At least one process completed
                    count++;            // Increase finished process count
                }
            }
        }

        // If no unfinished process can run, deadlock exists
        if(!found)
        {
            break;
        }
    }

    // Print deadlocked processes
    cout << "\nDeadlocked Processes: ";

    bool deadlock = false;

    for(int i = 0; i < n; i++)
    {
        if(!finish[i])
        {
            cout << "P" << i << " ";
            deadlock = true;
        }
    }

    // If all processes finished, no deadlock
    if(!deadlock)
    {
        cout << "None (No Deadlock)";
    }

    cout << endl;

    return 0;
}