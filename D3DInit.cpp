#include "D3DInit.h"

ID3D11Device* md3dDevice =                      nullptr;
ID3D11DeviceContext* md3dImmediateContext =     nullptr;
IDXGISwapChain* mSwapChain =                    nullptr;
ID3D11RenderTargetView* mRenderTargetView =     nullptr;
ID3D11Texture2D* mDepthBuffer =                 nullptr;
ID3D11DepthStencilView* mDepthView =            nullptr;

bool CreateDeviceAndContext() {
    UINT createDeviceFlags = 0;

    #if defined(DEBUG) || defined(_DEBUG)
        createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
    #endif

    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDevice(
        0, //default adapter
        D3D_DRIVER_TYPE_HARDWARE,
        0, //no software device
        createDeviceFlags,
        0, 0, //default feature level array
        D3D11_SDK_VERSION,
        & md3dDevice,
        & featureLevel,
        & md3dImmediateContext
    );
    
    if(FAILED(hr)){
        std::cout << "D3D11CreateDevice Failed. HRESULT =" << std::hex << hr << '\n';
        MessageBoxW(0, L"D3D11CreateDevice Failed.", 0, 0);
        return false;
    }
    
    if( featureLevel != D3D_FEATURE_LEVEL_11_0 ){
        std::cout << "D3D11 Feature Level 11 unsupported. featureLevel =" << featureLevel << '\n';
        MessageBoxW(0, L"Direct3D Feature Level 11 unsupported.", 0, 0);
        return false;
    }

    return true;
}


bool Check4xMsaaSupport(ID3D11Device* device, UINT& quality)
{
    HRESULT hr = device->CheckMultisampleQualityLevels(
        DXGI_FORMAT_R8G8B8A8_UNORM,
        4,
        &quality
    );

    return SUCCEEDED(hr) && quality > 0;
}


bool CreateSwapChain(HWND hWnd, UINT width, UINT height, UINT m4xMsaaQuality, bool enable4xMsaa)
{
    DXGI_SWAP_CHAIN_DESC sd = {};

    sd.BufferDesc.Width = width;
    sd.BufferDesc.Height = height;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.ScanlineOrdering =
        DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    sd.BufferDesc.Scaling =
        DXGI_MODE_SCALING_UNSPECIFIED;

    if(enable4xMsaa){
        sd.SampleDesc.Count = 4;
        sd.SampleDesc.Quality = m4xMsaaQuality - 1;
    }
    else{
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
    }

    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 1;
    sd.OutputWindow = hWnd;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    sd.Flags = 0;

    IDXGIDevice* dxgiDevice = nullptr;

    HRESULT hr = md3dDevice->QueryInterface(
        __uuidof(IDXGIDevice),
        reinterpret_cast<void**>(&dxgiDevice)
    );

    if(FAILED(hr)){
        std::cout << "CreateSwapChain: Query failed." << '\n';
        return false;
    }

    IDXGIAdapter* dxgiAdapter = nullptr;

    hr = dxgiDevice->GetParent(
        __uuidof(IDXGIAdapter),
        reinterpret_cast<void**>(&dxgiAdapter)
    );

    if(FAILED(hr)){
        std::cout << "CreateSwapChain: GetParent=>IDXGIAdapter failed." << '\n';
        dxgiDevice->Release();
        return false;
    }

    IDXGIFactory* dxgiFactory = nullptr;

    hr = dxgiAdapter->GetParent(
        __uuidof(IDXGIFactory),
        reinterpret_cast<void**>(&dxgiFactory)
    );

    if(FAILED(hr)){
        std::cout << "CreateSwapChain: GetParent=>IDXGIFactory failed." << '\n';
        dxgiAdapter->Release();
        dxgiDevice->Release();
        return false;
    }

    hr = dxgiFactory->CreateSwapChain(
        md3dDevice,
        &sd,
        &mSwapChain
    );


    dxgiFactory->Release();
    dxgiAdapter->Release();
    dxgiDevice->Release();

    if(FAILED(hr)){
        std::cout << "CreateSwapChain failed." << '\n';
        return false;
    }

    return true;
}


bool CreateRenderTargetView()
{
    ID3D11Texture2D* backBuffer = nullptr;

    HRESULT hr = mSwapChain->GetBuffer(
        0,
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(&backBuffer)
    );

    if (FAILED(hr)){
        std::cout << "GetBuffer failed." << '\n';
        return false;
    }

    hr = md3dDevice->CreateRenderTargetView(
        backBuffer,
        nullptr,
        &mRenderTargetView
    );

    backBuffer->Release();

    if (FAILED(hr)){
        std::cout << "CreateRenderTargetView failed." << '\n';
        return false;
    }

    return true;
}


bool CreateDepthBuffer(UINT width, UINT height, UINT m4xMsaaQuality, bool enable4xMsaa)
{
    D3D11_TEXTURE2D_DESC depthDesc {};
    depthDesc.Width = width;
    depthDesc.Height = height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;

    if(enable4xMsaa) {
        depthDesc.SampleDesc.Count = 4;
        depthDesc.SampleDesc.Quality = m4xMsaaQuality - 1;
    } else {
        depthDesc.SampleDesc.Count = 1;
        depthDesc.SampleDesc.Quality = 0;
    }

    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthDesc.CPUAccessFlags = 0;
    depthDesc.MiscFlags = 0;

    //create depth buffer
    HRESULT hr = md3dDevice->CreateTexture2D(&depthDesc, nullptr, &mDepthBuffer);

    if(FAILED(hr)) {
        std::cout << "CreateTexture2D for depth failed." << '\n';
        return false;
    }

    //create depth view
    hr = md3dDevice->CreateDepthStencilView(mDepthBuffer, nullptr, &mDepthView);

    if(FAILED(hr)) {
        std::cout << "CreateDepthStencilView failed." << '\n';
        return false;
    }

    return true;
}


void BindRenderTargets()
{
    md3dImmediateContext->OMSetRenderTargets(1, &mRenderTargetView, mDepthView);
}


void SetViewport(UINT width, UINT height)
{
    D3D11_VIEWPORT vp {};
    
    vp.TopLeftX = 0.f;
    vp.TopLeftY = 0.f;
    vp.Width = static_cast<float>(width);
    vp.Height = static_cast<float>(height);
    vp.MinDepth = 0.f;
    vp.MaxDepth = 1.f;

    md3dImmediateContext->RSSetViewports(1, &vp);
}


//
