#pragma once
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>

#include <iostream>

extern ID3D11Device* md3dDevice;
extern ID3D11DeviceContext* md3dImmediateContext;
extern IDXGISwapChain* mSwapChain;
extern ID3D11RenderTargetView* mRenderTargetView;
extern ID3D11Texture2D* mDepthBuffer;
extern ID3D11DepthStencilView* mDepthView;

bool CreateDeviceAndContext();
bool Check4xMsaaSupport(ID3D11Device*, UINT&);
bool CreateSwapChain(HWND hWnd, UINT width, UINT height, UINT m4xMsaaQuality, bool enable4xMsaa);
bool CreateRenderTargetView();
bool CreateDepthBuffer(UINT width, UINT height, UINT m4xMsaaQuality, bool enable4xMsaa);
void BindRenderTargets();
void SetViewport(UINT width, UINT height);