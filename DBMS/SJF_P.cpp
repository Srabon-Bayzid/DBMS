#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n], rt[n], ct[n], tat[n], wt[n];

    // Input
    for(int i = 0; i < n; i++) {
        cout << "Process " << i + 1 << " AT: ";
        cin >> at[i];
        cout << "Process " << i + 1 << " BT: ";
        cin >> bt[i];
        rt[i] = bt[i]; // remaining time = burst time initially
    }

    int completed = 0;
    int time = 0;

    while(completed < n) {

        int min_index = -1;
        int min_rt = 9999;

        // Find process with smallest remaining time
        for(int i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0) {
                if(rt[i] < min_rt) {
                    min_rt = rt[i];
                    min_index = i;
                }
            }
        }

        if(min_index == -1) {
            // CPU idle
            time++;
        } else {
            // Execute for 1 unit time
            rt[min_index]--;
            time++;

            // If process finishes
            if(rt[min_index] == 0) {
                completed++;

                ct[min_index] = time;
                tat[min_index] = ct[min_index] - at[min_index];
                wt[min_index] = tat[min_index] - bt[min_index];
            }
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