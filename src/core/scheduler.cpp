// scheduler.cpp
#include "scheduler.h"
#include <algorithm>
#include <queue>
#include <map>
#include <iostream>
#include <iomanip>
#include <numeric>
#include <unordered_map>

using namespace std;

static vector<int> order_by_arrival(const vector<Process>& procs) {
    int n = procs.size();
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a,int b){
        if(procs[a].arrival != procs[b].arrival) return procs[a].arrival < procs[b].arrival;
        return procs[a].pid < procs[b].pid;
    });
    return idx;
}

vector<GanttSeg> merge_gantt(const vector<GanttSeg>& raw) {
    vector<GanttSeg> res;
    for(const auto &s : raw) {
        if(res.empty()) res.push_back(s);
        else {
            auto &last = res.back();
            if(last.pid == s.pid && last.end == s.start) {
                last.end = s.end;
            } else res.push_back(s);
        }
    }
    return res;
}

void print_gantt(const vector<GanttSeg>& gantt) {
    if(gantt.empty()) { cout << "Gantt: <empty>\n"; return; }
    auto m = merge_gantt(gantt);
    for(const auto &s : m) cout << "| P" << s.pid << " ";
    cout << "|\n";
    cout << m.front().start;
    for(const auto &s : m) {
        int width = s.end - s.start;
        for(int i=0;i<width;i++) cout << "----";
        cout << s.end;
    }
    cout << "\n";
}

void print_metrics(const ScheduleResult& res) {
    const auto &procs = res.processes;
    int n = procs.size();
    map<int,int> idx;
    for(int i=0;i<n;i++) idx[procs[i].pid] = i;
    vector<int> AT(n), BT(n), CT(n), TAT(n), WT(n), RT(n);
    double sumWT=0, sumTAT=0, sumRT=0;
    for(int i=0;i<n;i++){
        AT[i] = procs[i].arrival;
        BT[i] = procs[i].burst;
        CT[i] = procs[i].completion;
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
        RT[i] = (procs[i].start >= 0) ? (procs[i].start - AT[i]) : -1;
        sumWT += WT[i];
        sumTAT += TAT[i];
        sumRT += RT[i];
    }
    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";
    for(const auto &p : idx) {
        int i = p.second;
        cout << "P" << procs[i].pid << "\t" << AT[i] << "\t" << BT[i] << "\t" << procs[i].priority
             << "\t" << CT[i] << "\t" << TAT[i] << "\t" << WT[i] << "\t" << RT[i] << "\n";
    }
    cout << fixed << setprecision(2);
    cout << "Avg Waiting Time: " << (sumWT/n) << "\n";
    cout << "Avg Turnaround Time: " << (sumTAT/n) << "\n";
    cout << "Avg Response Time: " << (sumRT/n) << "\n";
}

ScheduleResult run_fcfs(const vector<Process>& input) {
    auto procs = input;
    sort(procs.begin(), procs.end(), [](const Process& a,const Process& b){
        if(a.arrival != b.arrival) return a.arrival < b.arrival;
        return a.pid < b.pid;
    });
    int t = 0;
    vector<GanttSeg> gantt;
    for(auto &p : procs) {
        if(t < p.arrival) t = p.arrival;
        p.start = t;
        p.responded = true;
        p.completion = t + p.burst;
        p.remaining = 0;
        gantt.push_back({p.pid, p.start, p.completion});
        t = p.completion;
    }
    return {procs, merge_gantt(gantt)};
}

ScheduleResult run_sjf_nonpreemptive(const vector<Process>& input) {
    int n = input.size();
    vector<Process> procs = input;
    vector<int> order = order_by_arrival(procs);
    vector<bool> done(n,false);
    vector<Process> executed; executed.reserve(n);
    int t = 0;
    int completed = 0;
    if(!order.empty()) t = procs[order[0]].arrival;
    while(completed < n) {
        int sel = -1;
        for(int i=0;i<n;i++){
            if(!done[i] && procs[i].arrival <= t) {
                if(sel == -1 || procs[i].burst < procs[sel].burst || (procs[i].burst==procs[sel].burst && procs[i].arrival < procs[sel].arrival))
                    sel = i;
            }
        }
        if(sel == -1) {
            int nextArrival = INT_MAX;
            for(int i=0;i<n;i++) if(!done[i]) nextArrival = min(nextArrival, procs[i].arrival);
            t = max(t, nextArrival);
            continue;
        }
        Process p = procs[sel];
        p.start = t; p.responded = true;
        p.completion = t + p.burst;
        p.remaining = 0;
        executed.push_back(p);
        done[sel] = true; completed++;
        t = p.completion;
    }
    unordered_map<int, Process> mapByPid;
    for(auto &p: executed) mapByPid[p.pid] = p;
    vector<Process> finalProcs;
    finalProcs.reserve(n);
    for(auto &p : input) {
        if(mapByPid.count(p.pid)) finalProcs.push_back(mapByPid[p.pid]);
        else finalProcs.push_back(p);
    }
    vector<GanttSeg> gantt;
    for(auto &p : executed) gantt.push_back({p.pid, p.start, p.completion});
    return {finalProcs, merge_gantt(gantt)};
}

ScheduleResult run_rr(const vector<Process>& input, int quantum) {
    int n = input.size();
    vector<Process> procs = input;
    for(auto &p : procs) p.remaining = p.burst, p.responded = false;
    vector<int> order = order_by_arrival(procs);
    queue<int> q;
    vector<GanttSeg> gantt;
    int t = 0;
    int idx = 0;
    if(idx < n) t = procs[order[idx]].arrival;
    while(idx < n && procs[order[idx]].arrival <= t) { q.push(order[idx]); idx++; }
    if(q.empty() && idx < n) { t = procs[order[idx]].arrival; while(idx<n && procs[order[idx]].arrival <= t){ q.push(order[idx]); idx++; } }
    while(!q.empty()) {
        int i = q.front(); q.pop();
        Process &p = procs[i];
        if(!p.responded) { p.start = t; p.responded = true; }
        int run = min(quantum, p.remaining);
        int start = t, end = t + run;
        p.remaining -= run;
        gantt.push_back({p.pid, start, end});
        t = end;
        while(idx < n && procs[order[idx]].arrival <= t) { q.push(order[idx]); idx++; }
        if(p.remaining > 0) q.push(i);
        else p.completion = t;
        if(q.empty() && idx < n) { t = procs[order[idx]].arrival; while(idx<n && procs[order[idx]].arrival <= t){ q.push(order[idx]); idx++; } }
    }
    return {procs, merge_gantt(gantt)};
}

ScheduleResult run_srtf(const vector<Process>& input) {
    int n = input.size();
    vector<Process> procs = input;
    for(auto &p : procs) { p.remaining = p.burst; p.responded = false; }
    vector<int> order = order_by_arrival(procs);
    int idx = 0;
    int t = (n?procs[order[0]].arrival:0);
    auto cmp = [&](int a,int b){
        if(procs[a].remaining != procs[b].remaining) return procs[a].remaining > procs[b].remaining;
        if(procs[a].arrival != procs[b].arrival) return procs[a].arrival > procs[b].arrival;
        return procs[a].pid > procs[b].pid;
    };
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
    vector<GanttSeg> gantt;
    int completed = 0;
    while(completed < n) {
        while(idx < n && procs[order[idx]].arrival <= t) { pq.push(order[idx]); idx++; }
        if(pq.empty()) {
            if(idx < n) t = procs[order[idx]].arrival;
            continue;
        }
        int i = pq.top(); pq.pop();
        Process &p = procs[i];
        if(!p.responded) { p.start = t; p.responded = true; }
        int start = t;
        t += 1;
        p.remaining -= 1;
        int end = t;
        gantt.push_back({p.pid, start, end});
        while(idx < n && procs[order[idx]].arrival <= t) pq.push(order[idx++]);
        if(p.remaining == 0) {
            p.completion = t; completed++;
        } else pq.push(i);
    }
    return {procs, merge_gantt(gantt)};
}

ScheduleResult run_priority(const vector<Process>& input, bool preemptive) {
    int n = input.size();
    vector<Process> procs = input;
    for(auto &p : procs) { p.remaining = p.burst; p.responded = false; }
    vector<int> order = order_by_arrival(procs);
    int idx = 0;
    int t = (n?procs[order[0]].arrival:0);
    vector<GanttSeg> gantt;
    if(preemptive) {
        auto cmp = [&](int a,int b){
            if(procs[a].priority != procs[b].priority) return procs[a].priority > procs[b].priority;
            if(procs[a].arrival != procs[b].arrival) return procs[a].arrival > procs[b].arrival;
            return procs[a].pid > procs[b].pid;
        };
        priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
        int completed = 0;
        while(completed < n) {
            while(idx < n && procs[order[idx]].arrival <= t) pq.push(order[idx++]);
            if(pq.empty()) {
                if(idx < n) t = procs[order[idx]].arrival;
                continue;
            }
            int i = pq.top(); pq.pop();
            Process &p = procs[i];
            if(!p.responded) { p.start = t; p.responded = true; }
            int start = t; t += 1;
            p.remaining -= 1;
            int end = t;
            gantt.push_back({p.pid, start, end});
            while(idx < n && procs[order[idx]].arrival <= t) pq.push(order[idx++]);
            if(p.remaining == 0) { p.completion = t; completed++; } else pq.push(i);
        }
    } else {
        vector<bool> done(n,false);
        int completed = 0;
        while(completed < n) {
            int sel = -1;
            for(int i=0;i<n;i++){
                if(!done[i] && procs[i].arrival <= t) {
                    if(sel == -1 || procs[i].priority < procs[sel].priority || (procs[i].priority==procs[sel].priority && procs[i].arrival < procs[sel].arrival))
                        sel = i;
                }
            }
            if(sel == -1) {
                if(idx < n) t = procs[order[idx]].arrival;
                else t++;
                continue;
            }
            Process &p = procs[sel];
            p.start = t; p.responded = true;
            int start = t; t += p.burst; p.completion = t; int end = t;
            p.remaining = 0;
            done[sel] = true; completed++;
            gantt.push_back({p.pid, start, end});
        }
    }
    return {procs, merge_gantt(gantt)};
}

string alg_name(Algorithm alg) {
    switch(alg) {
        case Algorithm::FCFS: return "FCFS";
        case Algorithm::SJF_NONPREEMPTIVE: return "SJF (Non-preemptive)";
        case Algorithm::SRTF: return "SRTF";
        case Algorithm::RR: return "Round Robin";
        case Algorithm::PRIORITY_NONPREEMPTIVE: return "Priority (Non-preemptive)";
        case Algorithm::PRIORITY_PREEMPTIVE: return "Priority (Preemptive)";
    }
    return "Unknown";
}
