// src/cli/main.cpp
#include "scheduler.h"
#include <iostream>
#include <vector>
#include <limits>

using namespace std;

void print_menu() {
    cout << "\nCPU Scheduling Simulator\n";
    cout << "1) Load processes from keyboard\n";
    cout << "2) Use sample processes\n";
    cout << "3) Quit\n";
    cout << "Select: ";
    cout.flush();
}

vector<Process> read_processes_keyboard() {
    int n;
    cout << "Enter number of processes: ";
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter an integer: ";
    }

    vector<Process> procs; procs.reserve(n);
    cout << "Enter lines: pid arrival burst priority  (space separated)\n";
    for (int i = 0; i < n; i++) {
        Process p;
        while (!(cin >> p.pid >> p.arrival >> p.burst >> p.priority)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Re-enter pid arrival burst priority: ";
        }
        p.remaining = p.burst;
        p.start = -1; p.completion = -1; p.responded = false;
        procs.push_back(p);
    }
    return procs;
}

vector<Process> sample_input() {
    return {
        {1, 1, 15, 15, 4},
        {2, 6, 3, 3, 8},
        {3, 0, 7, 7, 5},
        {4, 2, 5, 5, 2},
        {5, 5, 1, 1, 5},
        {6, 4, 2, 2, 5}
    };
}

void run_and_show(const vector<Process>& procs, Algorithm alg, int quantum = 0) {
    ScheduleResult res;
    switch(alg) {
        case Algorithm::FCFS: res = run_fcfs(procs); break;
        case Algorithm::SJF_NONPREEMPTIVE: res = run_sjf_nonpreemptive(procs); break;
        case Algorithm::SRTF: res = run_srtf(procs); break;
        case Algorithm::RR: res = run_rr(procs, quantum); break;
        case Algorithm::PRIORITY_NONPREEMPTIVE: res = run_priority(procs, false); break;
        case Algorithm::PRIORITY_PREEMPTIVE: res = run_priority(procs, true); break;
    }
    cout << "\n=== Algorithm: " << alg_name(alg) << " ===\n";
    print_gantt(res.gantt);
    print_metrics(res);
}

int main() {
    while (true) {
        print_menu();
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 3) return 0;

        vector<Process> procs;
        if (choice == 1) procs = read_processes_keyboard();
        else if (choice == 2) procs = sample_input();
        else {
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        cout << "\nChoose algorithm to run (number):\n";
        cout << "1 FCFS\n2 SJF (Non-preemptive)\n3 SRTF\n4 Round Robin\n5 Priority (Non-preemptive)\n6 Priority (Preemptive)\nSelect: ";
        int algch;
        if (!(cin >> algch)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Returning to main menu.\n";
            continue;
        }

        Algorithm alg = Algorithm::FCFS;
        int quantum = 0;
        switch (algch) {
            case 1: alg = Algorithm::FCFS; break;
            case 2: alg = Algorithm::SJF_NONPREEMPTIVE; break;
            case 3: alg = Algorithm::SRTF; break;
            case 4: alg = Algorithm::RR; 
                    cout << "Enter time quantum: ";
                    while (!(cin >> quantum)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input. Enter an integer for quantum: ";
                    }
                    alg = Algorithm::RR;
                    break;
            case 5: alg = Algorithm::PRIORITY_NONPREEMPTIVE; break;
            case 6: alg = Algorithm::PRIORITY_PREEMPTIVE; break;
            default: cout << "Invalid choice. Returning to main menu.\n"; continue;
        }

        run_and_show(procs, alg, quantum);

        cout << "\nRun another algorithm on same input? (y/n): ";
        char c;
        cin >> c;
        if (c == 'y' || c == 'Y') continue;
        else break;
    }
    return 0;
}
