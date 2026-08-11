#include <iostream>

#include "D3DInit.h"
#include "WindowHandle.h"
#include "GameTimer.h"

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


    // Msg and Render Loop
    MSG msg {};
    const float color[4] { 0.f, 0.f, 0.5f, 1.f }; //RGBA
    
    GameTimer gt;
    gt.Reset();
    
    while(msg.message != WM_QUIT) {
        if(PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        } else {
            md3dImmediateContext->ClearRenderTargetView(mRenderTargetView, color);
            md3dImmediateContext->ClearDepthStencilView(mDepthView,
                D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
                1.f,
                0    
            );

            gt.Tick();
            CalculateFrameStats(hWnd, gt);
            mSwapChain->Present(1, 0);
        }
    }

}
