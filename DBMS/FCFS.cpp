#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n], wt[n], tat[n], ct[n];

    // Input Arrival Time and Burst Time
    cout << "\nEnter Arrival Time and Burst Time:\n";
    for(int i = 0; i < n; i++) {
        cout << "Process " << i + 1 << " AT: ";
        cin >> at[i];
        cout << "Process " << i + 1 << " BT: ";
        cin >> bt[i];
    }

    // Step 1: Sort processes based on Arrival Time (simple bubble sort)
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(at[j] > at[j + 1]) {
                // Swap AT
                int temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                // Swap BT
                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;
            }
        }
    }

    // Step 2: Calculate Completion Time
    ct[0] = at[0] + bt[0];

    for(int i = 1; i < n; i++) {
        if(ct[i - 1] < at[i]) {
            // CPU is idle
            ct[i] = at[i] + bt[i];
        } else {
            ct[i] = ct[i - 1] + bt[i];
        }
    }

    // Step 3: Calculate Turnaround Time and Waiting Time
    for(int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // Output
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    return 0;
}