#pragma once
#include <windows.h>
#include <GL/gl.h>

HGLRC init_opengl(HWND hwnd);
void shutdown_opengl(HWND hwnd, HGLRC glrc);
