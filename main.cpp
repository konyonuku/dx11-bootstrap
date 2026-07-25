#include <iostream>

#include "D3DInit.h"
#include "WindowHandle.h"

////////////////////////////////
UINT width = 500, height = 300;

UINT m4xMsaaQuality = 0;
bool enable4xMsaa = false;
////////////////////////////////

int main(int, char**){

    // 1) Device & Context
    if(!CreateDeviceAndContext()) return 1;

    // Check Multi-sampling
    if(!Check4xMsaaSupport(md3dDevice, m4xMsaaQuality)) return 1;

    // Create Window
    HINSTANCE hInstance = GetModuleHandleW(nullptr);
    HWND hWnd = CreateMainWindow(hInstance, width, height);
    if(!hWnd) return 1;

    // 2) Swap Chain
    if(!CreateSwapChain(hWnd, width, height, m4xMsaaQuality, enable4xMsaa)) return 1;

    // 3) Render Target View
    if(!CreateRenderTargetView()) return 1;

    // 4) Depth Buffer and View
    if(!CreateDepthBuffer(width, height, m4xMsaaQuality, enable4xMsaa)) return 1;

    // Merge Outputs
    BindRenderTargets();

    // 5) Set Viewport
    SetViewport(width, height);

}
