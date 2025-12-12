// modern_cpu_scheduler_gui.cpp
// Full modern GUI: Win32 + OpenGL + ImGui + CPU Scheduler integration

#include "scheduler.h"      // Process, ScheduleResult, run_fcfs, etc.
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_opengl3.h"

#include <windows.h>
#include <GL/gl.h>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cfloat>

using namespace std;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

// ------------------------------------------------------------
// Win32 Window Proc
// ------------------------------------------------------------
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED)
        {
            RECT r;
            GetClientRect(hwnd, &r);
            glViewport(0, 0, r.right - r.left, r.bottom - r.top);
        }
        return 0;

    case WM_CLOSE: PostQuitMessage(0); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

// ------------------------------------------------------------
// GUI Data
// ------------------------------------------------------------
struct GuiRow { int pid = 0; int at = 0; int bt = 1; int pr = 0; };

static vector<GuiRow> rows;
static int numProcesses = 3;
static int selectedAlg = 0;
static int quantum = 2;

static ScheduleResult lastResult;
static bool resultsAvailable = false;

static const char* algNames[] = {
    "First Come First Serve (FCFS)",
    "Shortest Job First (Non-preemptive)",
    "Shortest Remaining Time First (SRTF)",
    "Round Robin",
    "Priority (Non-preemptive)",
    "Priority (Preemptive)"
};

// ------------------------------------------------------------
// Helpers
// ------------------------------------------------------------
vector<Process> BuildProcessVector()
{
    vector<Process> v;
    for (auto& r : rows)
    {
        Process p;
        p.pid = r.pid;
        p.arrival = max(0, r.at);
        p.burst = max(1, r.bt);
        p.priority = r.pr;
        v.push_back(p);
    }
    return v;
}

void RunSimulation()
{
    if (rows.empty()) { resultsAvailable = false; return; }
    if (selectedAlg == 3) quantum = max(1, quantum);

    vector<Process> input = BuildProcessVector();

    switch (selectedAlg)
    {
    case 0: lastResult = run_fcfs(input); break;
    case 1: lastResult = run_sjf_nonpreemptive(input); break;
    case 2: lastResult = run_srtf(input); break;
    case 3: lastResult = run_rr(input, quantum); break;
    case 4: lastResult = run_priority(input, false); break;
    case 5: lastResult = run_priority(input, true); break;
    default: lastResult = run_fcfs(input); break;
    }

    resultsAvailable = true;
}

// ------------------------------------------------------------
// Draw Gantt Chart
// ------------------------------------------------------------
void DrawGanttChart(const vector<GanttSeg>& gantt, float chart_height = 80.0f)
{
    if (gantt.empty()) { ImGui::Text("Gantt Chart: Empty"); return; }

    ImGui::Spacing();
    ImGui::Spacing();

    ImGui::Text("Gantt Chart");
    ImGui::Spacing();

    int max_time = 0;
    for (const auto& seg : gantt) max_time = max(max_time, seg.end);

    float chart_width = ImGui::GetContentRegionAvail().x;

    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    float scale = chart_width / float(max(1, max_time));

    draw_list->AddRectFilled(pos, ImVec2(pos.x + chart_width, pos.y + chart_height), IM_COL32(50, 50, 50, 255));

    for (size_t i = 0; i < gantt.size(); ++i)
    {
        const auto& seg = gantt[i];

        float x0 = pos.x + seg.start * scale;
        float x1 = pos.x + seg.end * scale;

        ImU32 color;
        switch (seg.pid % 6)
        {
        case 0: color = IM_COL32(79,157,166,255); break;
        case 1: color = IM_COL32(191,74,76,255); break;
        case 2: color = IM_COL32(115,152,114,255); break;
        case 3: color = IM_COL32(234,196,126,255); break;
        case 4: color = IM_COL32(101,101,153,255); break;
        case 5: color = IM_COL32(173,112,173,255); break;
        default: color = IM_COL32(150,150,150,255); break;
        }

        draw_list->AddRectFilled(ImVec2(x0, pos.y), ImVec2(x1, pos.y + chart_height - 20), color);
        draw_list->AddRect(ImVec2(x0, pos.y), ImVec2(x1, pos.y + chart_height - 20), IM_COL32(255,255,255,255));

        string label = "P" + to_string(seg.pid);
        ImVec2 tsize = ImGui::CalcTextSize(label.c_str());
        draw_list->AddText(ImVec2(x0 + (x1-x0)/2 - tsize.x/2, pos.y + (chart_height-20)/2 - tsize.y/2),
                           IM_COL32(255,255,255,255), label.c_str());

        string tstart = to_string(seg.start);
        string tend = to_string(seg.end);

        ImVec2 ssize = ImGui::CalcTextSize(tstart.c_str());
        draw_list->AddText(ImVec2(x0 - ssize.x/2, pos.y + chart_height-20),
                           IM_COL32(255,255,255,255), tstart.c_str());

        ImVec2 esize = ImGui::CalcTextSize(tend.c_str());
        draw_list->AddText(ImVec2(x1 - esize.x/2, pos.y + chart_height-20),
                           IM_COL32(255,255,255,255), tend.c_str());
    }

    ImGui::Dummy(ImVec2(chart_width, chart_height));
}

// ------------------------------------------------------------
// Full GUI
// ------------------------------------------------------------
void DrawCPU_GUI()
{
    if (rows.size() != numProcesses)
    {
        rows.resize(numProcesses);
        for (int i = 0; i < rows.size(); i++)
            if (rows[i].pid == 0) rows[i].pid = i + 1;
    }

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

    ImGui::Begin("CPU Scheduler GUI", nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove);

    // ------------------------------------------------------------
    // TITLE (CENTER, 36, BOLD)
    // ------------------------------------------------------------
    ImGui::PushFont(ImGui::GetFont());
    {
        float winWidth = ImGui::GetWindowWidth();
        string title = "CPU Scheduling Simulator";

        ImVec2 textSize = ImGui::CalcTextSize(title.c_str());
        ImGui::SetCursorPosX((winWidth - textSize.x) * 0.5f);

        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1,1,1,1));
        ImGui::Text("%s", title.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::PopFont();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ------------------------------------------------------------
    // INPUT: Number of processes
    // ------------------------------------------------------------
    {
        float winWidth = ImGui::GetWindowWidth();
        ImVec2 labelSize = ImGui::CalcTextSize("Enter Number of Processes:");
        ImGui::SetCursorPosX((winWidth - labelSize.x) * 0.5f);
        ImGui::Text("Enter Number of Processes:");

        ImGui::SetCursorPosX((winWidth * 0.5f) - 100);
        ImGui::SetNextItemWidth(200);
        if (ImGui::InputInt("##numproc", &numProcesses))
            if (numProcesses < 0) numProcesses = 0;
    }

    ImGui::Spacing();
    ImGui::Spacing();

    // ------------------------------------------------------------
    // PROCESS TABLE (CENTERED, MEDIUM SIZE)
    // ------------------------------------------------------------
    {
        float tableWidth = ImGui::GetWindowWidth() * 0.65f;
        float cursorX    = (ImGui::GetWindowWidth() - tableWidth) * 0.5f;
        ImGui::SetCursorPosX(cursorX);

        ImGui::BeginChild("ProcessTableContainer", ImVec2(tableWidth, 260), true);

        if (!rows.empty())
        {
            if (ImGui::BeginTable("ptable", 4,
                ImGuiTableFlags_Borders |
                ImGuiTableFlags_RowBg |
                ImGuiTableFlags_SizingFixedFit,
                ImVec2(tableWidth - 10, 250)))
            {
                ImGui::TableSetupColumn("Process ID", ImGuiTableColumnFlags_WidthFixed, 120);
                ImGui::TableSetupColumn("Arrival Time", ImGuiTableColumnFlags_WidthFixed, 160);
                ImGui::TableSetupColumn("Burst Time", ImGuiTableColumnFlags_WidthFixed, 160);
                ImGui::TableSetupColumn("Priority", ImGuiTableColumnFlags_WidthFixed, 140);

                ImGui::TableHeadersRow();

                for (int i = 0; i < rows.size(); i++)
                {
                    ImGui::TableNextRow(ImGuiTableRowFlags_None, 42.0f);

                    ImGui::TableSetColumnIndex(0);
                    ImGui::SetNextItemWidth(110);
                    ImGui::InputInt(("##pid" + to_string(i)).c_str(), &rows[i].pid);

                    ImGui::TableSetColumnIndex(1);
                    ImGui::SetNextItemWidth(130);
                    ImGui::InputInt(("##at" + to_string(i)).c_str(), &rows[i].at);

                    ImGui::TableSetColumnIndex(2);
                    ImGui::SetNextItemWidth(130);
                    ImGui::InputInt(("##bt" + to_string(i)).c_str(), &rows[i].bt);
                    if (rows[i].bt < 1) rows[i].bt = 1;

                    ImGui::TableSetColumnIndex(3);
                    ImGui::SetNextItemWidth(110);
                    ImGui::InputInt(("##pr" + to_string(i)).c_str(), &rows[i].pr);
                }

                ImGui::EndTable();
            }
        }

        ImGui::EndChild();
    }

    ImGui::Spacing();
    ImGui::Spacing();

    // ------------------------------------------------------------
    // ALGORITHM SELECTION
    // ------------------------------------------------------------
    {
        float winWidth = ImGui::GetWindowWidth();
        ImVec2 tsize = ImGui::CalcTextSize("Scheduling Algorithm:");
        ImGui::SetCursorPosX((winWidth - tsize.x) * 0.5f);
        ImGui::Text("Scheduling Algorithm:");

        ImGui::SetCursorPosX((winWidth * 0.5f) - 200);
        ImGui::SetNextItemWidth(400);
        ImGui::Combo("##alg", &selectedAlg, algNames, IM_ARRAYSIZE(algNames));

        if (selectedAlg == 3)
        {
            ImGui::SetCursorPosX((winWidth * 0.5f) - 120);
            ImGui::SetNextItemWidth(240);
            ImGui::InputInt("Quantum", &quantum);
            if (quantum < 1) quantum = 1;
        }
    }

    ImGui::Spacing();
    ImGui::Spacing();

    // RUN BUTTON
    {
        float winWidth = ImGui::GetWindowWidth();
        ImGui::SetCursorPosX((winWidth * 0.5f) - 150);
        if (ImGui::Button("Run Simulation", ImVec2(300, 45)))
            RunSimulation();
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ------------------------------------------------------------
    // RESULTS
    // ------------------------------------------------------------
    if (resultsAvailable)
    {
        DrawGanttChart(lastResult.gantt, 80.0f);

        ImGui::Spacing();
        ImGui::Spacing();

        float tableWidth = ImGui::GetWindowWidth() * 0.80f;
        float cursorX    = (ImGui::GetWindowWidth() - tableWidth) * 0.5f;
        ImGui::SetCursorPosX(cursorX);

        ImGui::Text("Results Table");

        ImGui::BeginChild("ResultTableContainer", ImVec2(tableWidth, 350), true);

        if (ImGui::BeginTable("restable", 8,
            ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit))
        {
            ImGui::TableSetupColumn("Process ID");
            ImGui::TableSetupColumn("Arrival Time");
            ImGui::TableSetupColumn("Burst Time");
            ImGui::TableSetupColumn("Priority");
            ImGui::TableSetupColumn("Completion Time");
            ImGui::TableSetupColumn("Turnaround Time");
            ImGui::TableSetupColumn("Waiting Time");
            ImGui::TableSetupColumn("Response Time");

            ImGui::TableHeadersRow();

            double sumTAT = 0, sumWT = 0, sumRT = 0;
            int count = 0;

            for (auto& p : lastResult.processes)
            {
                int tat = p.completion - p.arrival;
                int wt  = tat - p.burst;
                int rt  = p.start - p.arrival;

                sumTAT += tat;
                sumWT  += wt;
                sumRT  += rt;
                count++;

                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0); ImGui::Text("P%d", p.pid);
                ImGui::TableSetColumnIndex(1); ImGui::Text("%d", p.arrival);
                ImGui::TableSetColumnIndex(2); ImGui::Text("%d", p.burst);
                ImGui::TableSetColumnIndex(3); ImGui::Text("%d", p.priority);
                ImGui::TableSetColumnIndex(4); ImGui::Text("%d", p.completion);

                ImGui::TableSetColumnIndex(5);
                ImGui::TextColored(ImVec4(0.2f,0.6f,1.0f,1.0f), "%d", tat);

                ImGui::TableSetColumnIndex(6);
                ImGui::TextColored(ImVec4(1.0f,0.4f,0.4f,1.0f), "%d", wt);

                ImGui::TableSetColumnIndex(7);
                ImGui::TextColored(ImVec4(0.3f,1.0f,0.3f,1.0f), "%d", rt);
            }

            ImGui::EndTable();

            if (count > 0)
            {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(1.0f,1.0f,0.2f,1.0f), 
                    "Average Turnaround Time: %.2f", sumTAT / count);
                ImGui::TextColored(ImVec4(1.0f,0.8f,0.0f,1.0f), 
                    "Average Waiting Time: %.2f", sumWT / count);
                ImGui::TextColored(ImVec4(0.4f,1.0f,0.4f,1.0f), 
                    "Average Response Time: %.2f", sumRT / count);
            }
        }

       	ImGui::EndChild();
    }

    ImGui::End();
}

// ------------------------------------------------------------
// WinMain
// ------------------------------------------------------------
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    WNDCLASSEXA wc{
        sizeof(WNDCLASSEXA),
        CS_CLASSDC, WndProc,
        0L, 0L,
        hInstance,
        NULL, NULL, NULL, NULL,
        "CPU_Scheduler_GUI_WindowClass",
        NULL
    };

    RegisterClassExA(&wc);

    HWND hwnd = CreateWindowA(
        wc.lpszClassName,
        "CPU Scheduler GUI",
        WS_OVERLAPPEDWINDOW,
        0, 0,
        GetSystemMetrics(SM_CXSCREEN),
        GetSystemMetrics(SM_CYSCREEN),
        NULL, NULL,
        wc.hInstance, NULL);

    if (!hwnd) return -1;

    HDC hdc = GetDC(hwnd);

    PIXELFORMATDESCRIPTOR pfd{ sizeof(pfd), 1 };
    pfd.dwFlags   = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType= PFD_TYPE_RGBA;
    pfd.cColorBits= 32;
    pfd.cDepthBits= 24;
    pfd.cStencilBits= 8;

    int pf = ChoosePixelFormat(hdc, &pfd);
    SetPixelFormat(hdc, pf, &pfd);

    HGLRC glrc = wglCreateContext(hdc);
    wglMakeCurrent(hdc, glrc);

    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    UpdateWindow(hwnd);

    // ########################################################
    // ImGui Setup (Dark Theme + Times New Roman Font)
    // ########################################################
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    // DARK THEME
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 6;
    style.FrameRounding = 5;
    style.ScrollbarRounding = 8;

    // Add Times New Roman font
    io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/times.ttf", 24.0f);
    io.FontDefault = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/times.ttf", 20.0f);

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplOpenGL3_Init("#version 130");

    MSG msg;
    ZeroMemory(&msg, sizeof(msg));

    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            continue;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        DrawCPU_GUI();

        ImGui::Render();

        RECT rc;
        GetClientRect(hwnd, &rc);
        glViewport(0, 0, rc.right - rc.left, rc.bottom - rc.top);
        glClearColor(0.07f, 0.07f, 0.07f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SwapBuffers(hdc);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    if (glrc) { wglMakeCurrent(NULL, NULL); wglDeleteContext(glrc); }
    if (hwnd && hdc) ReleaseDC(hwnd, hdc);

    DestroyWindow(hwnd);
    UnregisterClassA(wc.lpszClassName, wc.hInstance);

    return 0;
}
