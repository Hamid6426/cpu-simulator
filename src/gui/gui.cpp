#include "gui.h"
#include "scheduler.h"
#include "imgui.h"
#include <vector>

void draw_scheduler_gui()
{
    static std::vector<Process> processes = {
        {1,0,5,0,1},
        {2,2,3,0,2},
        {3,4,1,0,1},
        {4,6,7,0,3},
    };

    static int alg_idx = 0;
    static int rr_quantum = 2;
    static bool run_requested = false;

    ImGui::Begin("CPU Scheduling Simulator");

    const char* alg_items[] = {
        "FCFS",
        "SJF (Non-preemptive)",
        "SRTF",
        "Round Robin",
        "Priority (Non-preemptive)",
        "Priority (Preemptive)"
    };

    ImGui::Combo("Algorithm", &alg_idx, alg_items, IM_ARRAYSIZE(alg_items));

    if (alg_idx == 3)
    {
        ImGui::InputInt("Time Quantum", &rr_quantum);
        if (rr_quantum <= 0) rr_quantum = 1;
    }

    if (ImGui::Button("Run Scheduling"))
        run_requested = true;

    if (run_requested)
    {
        Algorithm selected = static_cast<Algorithm>(alg_idx);
        ScheduleResult res;

        switch (selected)
        {
        case Algorithm::FCFS: res = run_fcfs(processes); break;
        case Algorithm::SJF_NONPREEMPTIVE: res = run_sjf_nonpreemptive(processes); break;
        case Algorithm::SRTF: res = run_srtf(processes); break;
        case Algorithm::RR: res = run_rr(processes, rr_quantum); break;
        case Algorithm::PRIORITY_NONPREEMPTIVE: res = run_priority(processes, false); break;
        case Algorithm::PRIORITY_PREEMPTIVE: res = run_priority(processes, true); break;
        }

        ImGui::Separator();
        ImGui::Text("Gantt Chart:");
        for (auto &seg : res.gantt)
            ImGui::Text("P%d: %d -> %d", seg.pid, seg.start, seg.end);

        ImGui::Separator();
        ImGui::Text("PID  AT  BT  PR  CT  TAT  WT  RT");
        for (auto &p : res.processes)
        {
            int TAT = p.completion - p.arrival;
            int WT = TAT - p.burst;
            int RT = p.start - p.arrival;
            ImGui::Text("%d %d %d %d %d %d %d %d",
                p.pid, p.arrival, p.burst, p.priority,
                p.completion, TAT, WT, RT
            );
        }

        run_requested = false;
    }

    ImGui::End();
}


