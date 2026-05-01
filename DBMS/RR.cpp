#include <iostream>
using namespace std;

int main() {
    int n, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter Time Quantum: ";
    cin >> tq;

    int at[n], bt[n], rt[n], ct[n], tat[n], wt[n];

    // Input
    for(int i = 0; i < n; i++) {
        cout << "Process " << i + 1 << " AT: ";
        cin >> at[i];
        cout << "Process " << i + 1 << " BT: ";
        cin >> bt[i];
        rt[i] = bt[i]; // remaining time
    }

    int time = 0;
    int completed = 0;

    while(completed < n) {

        int executed = 0; // to check if any process ran

        for(int i = 0; i < n; i++) {

            if(at[i] <= time && rt[i] > 0) {

                executed = 1;

                if(rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                } else {
                    time += rt[i];
                    rt[i] = 0;

                    ct[i] = time;
                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];

                    completed++;
                }
            }
        }

        if(executed == 0) {
            // CPU idle
            time++;
        }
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