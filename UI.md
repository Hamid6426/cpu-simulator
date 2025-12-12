On launch of cpu_sim_gui.exe file 

A full screen UI will open up;

- No need for accodian
- White BG
- CPU Scheduling Simulator      

iT LOOK LIKE THIS ON CLI and I want something intuitive for gui of this app.
```
1) Load processes from keyboard
2) Use sample processes        
3) Quit
Select: 1
Enter number of processes: 5
Enter lines: pid arrival burst priority  (space separated)
5 2 3 4
6 5 3 2
6 4 2 1
5 2 1 2
5 1 2 3

Choose algorithm to run (number):
1 FCFS
2 SJF (Non-preemptive)
3 SRTF
4 Round Robin
5 Priority (Non-preemptive)
6 Priority (Preemptive)
Select: 2

=== Algorithm: SJF (Non-preemptive) ===
| P5 | P6 | P5 | P6 |
1------------4--------6------------9------------12

PID     AT      BT      PR      CT      TAT     WT      RT
P5      2       3       4       9       7       4       4
P6      5       3       2       12      7       4       4
Avg Waiting Time: 4.00
Avg Turnaround Time: 7.00
Avg Response Time: 4.00
```