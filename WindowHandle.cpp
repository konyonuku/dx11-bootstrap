#include "WindowHandle.h"
#include <iostream>

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch(msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

HWND CreateMainWindow(HINSTANCE hInstance, int width, int height)
{
    WNDCLASSW w = {};
    w.lpfnWndProc = WndProc;
    w.hInstance = hInstance;
    w.lpszClassName = L"DX11Window";

    if (!RegisterClassW(&w)) return nullptr;

    HWND hWnd = CreateWindowW(
        L"DX11Window",
        L"僕の新しい３Ｄエンジン！",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        width, height,
        nullptr, nullptr, hInstance, nullptr
    );

    if(!hWnd) {
        std::cout << "CreateMainWindnow failed." << '\n';
        return nullptr;
    }

    ShowWindow(hWnd, SW_SHOW);

    return hWnd;
}
