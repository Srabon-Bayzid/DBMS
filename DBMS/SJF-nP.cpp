#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n], ct[n], tat[n], wt[n];
    int done[n]; // to track completed processes

    // Input
    for(int i = 0; i < n; i++) {
        cout << "Process " << i + 1 << " Arrival Time: ";
        cin >> at[i];
        cout << "Process " << i + 1 << " Burst Time: ";
        cin >> bt[i];
        done[i] = 0; // initially no process is done
    }

    int completed = 0;   // how many processes finished
    int time = 0;        // current time

    while(completed < n) {

        int min_index = -1;
        int min_bt = 9999;

        // Find process with minimum burst time among arrived processes
        for(int i = 0; i < n; i++) {
            if(at[i] <= time && done[i] == 0) {
                if(bt[i] < min_bt) {
                    min_bt = bt[i];
                    min_index = i;
                }
            }
        }

        if(min_index == -1) {
            // No process available → CPU idle
            time++;
        } else {
            // Execute selected process
            ct[min_index] = time + bt[min_index];
            time = ct[min_index];

            tat[min_index] = ct[min_index] - at[min_index];
            wt[min_index] = tat[min_index] - bt[min_index];

            done[min_index] = 1;
            completed++;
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