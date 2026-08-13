#pragma once
#include <cstdint>

#include "Graphics/GraphicsDevice.h"

// 백버퍼·뎁스버퍼·뷰포트의 수명을 혼자 책임진다. 크기가 바뀌면 전부 다시 만든다.
class SwapChain
{
public:
    bool Create(GraphicsDevice& device, HWND hwnd, uint32_t width, uint32_t height);
    bool Resize(uint32_t width, uint32_t height);
    void Present(bool vsync);

    ID3D11RenderTargetView* RenderTargetView() const { return mRTV.Get(); }
    ID3D11DepthStencilView* DepthStencilView() const { return mDSV.Get(); }
    const D3D11_VIEWPORT&   Viewport()         const { return mViewport; }

private:
    bool CreateBuffers(uint32_t width, uint32_t height);
    void ReleaseBuffers();

    GraphicsDevice* mDevice = nullptr; // 참조만 한다. 소유하지 않음.

    ComPtr<IDXGISwapChain1>        mSwapChain;
    ComPtr<ID3D11RenderTargetView> mRTV;
    ComPtr<ID3D11Texture2D>        mDepthBuffer;
    ComPtr<ID3D11DepthStencilView> mDSV;

    D3D11_VIEWPORT mViewport {};
    bool           mAllowTearing = false;
};
