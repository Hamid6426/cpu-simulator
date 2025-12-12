#pragma once
#include <vector>
#include <string>

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int priority;
    int start = -1;
    int completion = -1;
    bool responded = false;
};

struct GanttSeg {
    int pid;
    int start;
    int end;
};

struct ScheduleResult {
    std::vector<Process> processes;
    std::vector<GanttSeg> gantt;
};

enum class Algorithm {
    FCFS,
    SJF_NONPREEMPTIVE,
    SRTF,
    RR,
    PRIORITY_NONPREEMPTIVE,
    PRIORITY_PREEMPTIVE
};

ScheduleResult run_fcfs(const std::vector<Process>& procs);
ScheduleResult run_sjf_nonpreemptive(const std::vector<Process>& procs);
ScheduleResult run_srtf(const std::vector<Process>& procs);
ScheduleResult run_rr(const std::vector<Process>& procs, int quantum);
ScheduleResult run_priority(const std::vector<Process>& procs, bool preemptive);

std::vector<GanttSeg> merge_gantt(const std::vector<GanttSeg>& raw);
void print_gantt(const std::vector<GanttSeg>& gantt);
void print_metrics(const ScheduleResult& res);
std::string alg_name(Algorithm alg);

