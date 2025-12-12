#include "window.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND, UINT, WPARAM, LPARAM);

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        return 0;
    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}

HWND create_main_window(HINSTANCE hInstance, int width, int height)
{
    WNDCLASSEXA wc = {
        sizeof(WNDCLASSEXA), CS_CLASSDC, WndProc, 0, 0,
        hInstance, NULL, NULL, NULL, NULL,
        "CPU Scheduler GUI", NULL
    };
    RegisterClassExA(&wc);

    return CreateWindowA(
        wc.lpszClassName, "CPU Scheduler GUI",
        WS_OVERLAPPEDWINDOW, 100, 100, width, height,
        NULL, NULL, wc.hInstance, NULL
    );
}
