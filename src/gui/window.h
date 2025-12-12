#pragma once
#include <windows.h>

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

HWND create_main_window(HINSTANCE hInstance, int width, int height);
