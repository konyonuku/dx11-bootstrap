#include <windows.h>

#include <cstdint>
#include <sstream>

#include "Core/GameTimer.h"
#include "Core/Log.h"
#include "Graphics/GraphicsDevice.h"
#include "Graphics/SwapChain.h"
#include "Graphics/TriangleRenderer.h"
#include "Platform/Window.h"

namespace
{
    const float kClearColor[4] { 0.f, 0.f, 0.5f, 1.f }; // RGBA

    struct FrameStats
    {
        uint32_t frameCount = 0;
        float    elapsed    = 0.f;
    };

    void RenderFrame(GraphicsDevice& device, SwapChain& swapChain,
                     TriangleRenderer& triangle)
    {
        ID3D11DeviceContext* ctx = device.Context();
        ID3D11RenderTargetView* rtv = swapChain.RenderTargetView();

        // 리사이즈로 뷰가 새로 만들어지므로 매 프레임 다시 바인딩한다.
        ctx->OMSetRenderTargets(1, &rtv, swapChain.DepthStencilView());
        ctx->RSSetViewports(1, &swapChain.Viewport());

        ctx->ClearRenderTargetView(rtv, kClearColor);
        ctx->ClearDepthStencilView(swapChain.DepthStencilView(),
                                   D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);

        triangle.Render(ctx);
        swapChain.Present(true); // true=(VSync On)
    }

    void UpdateFrameStats(Window& window, const GameTimer& timer, FrameStats& stats)
    {
        ++stats.frameCount;

        if (timer.TotalTime() - stats.elapsed < 1.0f) return;

        const int   fps  = static_cast<int>(stats.frameCount);
        const float mspf = 1000.0f / static_cast<float>(stats.frameCount);

        std::wostringstream outs;
        outs.precision(6);
        outs << L"DX11 Bootstrap"
             << L"   Fps: " << fps
             << L"   Frame Time: " << mspf << L" (ms)";

        window.SetTitle(outs.str().c_str());

        stats.frameCount = 0;
        stats.elapsed += 1.0f;
    }
}

int main()
{
    Window           window;
    GraphicsDevice   device;
    SwapChain        swapChain;
    TriangleRenderer triangle;

    /////config
    Window::Desc desc;
    desc.title  = L"DX11 Bootstrap";
    desc.width  = 500;
    desc.height = 300;
    /////

    if (!window.Create(GetModuleHandleW(nullptr), desc)) return 1;
    if (!device.Create()) return 1;
    if (!swapChain.Create(device, window.Handle(), window.ClientWidth(), window.ClientHeight()))
        return 1;
    if (!triangle.Create(device)) return 1;

    // 창은 크기만 알린다. 무엇을 다시 만들지는 여기서 정한다.
    window.OnResize = [&swapChain](uint32_t w, uint32_t h) { swapChain.Resize(w, h); };

    GameTimer  timer;
    FrameStats stats;
    timer.Reset();

    while (window.PumpMessages()) {
        timer.Tick();
        UpdateFrameStats(window, timer, stats);

        if (window.IsMinimized()) {
            Sleep(16); // 최소화 상태에서 CPU를 태우지 않는다.
            continue;
        }

        RenderFrame(device, swapChain, triangle);
    }

    Core::LogInfo("Exiting.");
    return 0;
}
