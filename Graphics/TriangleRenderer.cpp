#include "Graphics/TriangleRenderer.h"

#include <cstddef>
#include <filesystem>

#include <d3dcompiler.h>

#include "Core/Log.h"
#include "Graphics/GraphicsDevice.h"

namespace
{
    struct Vertex
    {
        float position[3];
        float color[4];
    };

    const Vertex kVertices[] = {
        { {  0.0f,  0.5f, 0.0f }, { 1.f, 0.f, 0.f, 1.f } },
        { {  0.5f, -0.5f, 0.0f }, { 0.f, 1.f, 0.f, 1.f } },
        { { -0.5f, -0.5f, 0.0f }, { 0.f, 0.f, 1.f, 1.f } },
    };

    bool CompileShader(const char* entryPoint, const char* target,
                       Microsoft::WRL::ComPtr<ID3DBlob>& shaderBlob)
    {
        wchar_t modulePath[MAX_PATH] {};
        const DWORD pathLength = GetModuleFileNameW(nullptr, modulePath, ARRAYSIZE(modulePath));
        if (pathLength == 0 || pathLength == ARRAYSIZE(modulePath)) {
            Core::LogError("Failed to resolve the executable path. err=%lu", GetLastError());
            return false;
        }

        const std::filesystem::path shaderPath =
            std::filesystem::path(modulePath).parent_path() / L"Shaders" / L"Triangle.hlsl";

        UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#if defined(_DEBUG)
        flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

        Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;
        const HRESULT hr = D3DCompileFromFile(
            shaderPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entryPoint, target, flags, 0, &shaderBlob, &errorBlob);

        if (FAILED(hr)) {
            if (errorBlob) {
                Core::LogError("Shader compilation failed (%s, %s):\n%s", entryPoint, target,
                               static_cast<const char*>(errorBlob->GetBufferPointer()));
            } else {
                Core::LogHrFailure("D3DCompileFromFile", hr, __FILE__, __LINE__);
            }
            return false;
        }

        return true;
    }
}

bool TriangleRenderer::Create(GraphicsDevice& graphicsDevice)
{
    ID3D11Device* device = graphicsDevice.Device();

    Microsoft::WRL::ComPtr<ID3DBlob> vertexShaderBlob;
    if (!CompileShader("VSMain", "vs_5_0", vertexShaderBlob)) return false;

    Microsoft::WRL::ComPtr<ID3DBlob> pixelShaderBlob;
    if (!CompileShader("PSMain", "ps_5_0", pixelShaderBlob)) return false;

    HR_CHECK(device->CreateVertexShader(
        vertexShaderBlob->GetBufferPointer(), vertexShaderBlob->GetBufferSize(),
        nullptr, &mVertexShader));

    HR_CHECK(device->CreatePixelShader(
        pixelShaderBlob->GetBufferPointer(), pixelShaderBlob->GetBufferSize(),
        nullptr, &mPixelShader));

    const D3D11_INPUT_ELEMENT_DESC inputElements[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(Vertex, position),
          D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(Vertex, color),
          D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };

    HR_CHECK(device->CreateInputLayout(
        inputElements, ARRAYSIZE(inputElements), vertexShaderBlob->GetBufferPointer(),
        vertexShaderBlob->GetBufferSize(), &mInputLayout));

    D3D11_BUFFER_DESC bufferDesc {};
    bufferDesc.ByteWidth = sizeof(kVertices);
    bufferDesc.Usage     = D3D11_USAGE_IMMUTABLE;
    bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA initialData {};
    initialData.pSysMem = kVertices;

    HR_CHECK(device->CreateBuffer(&bufferDesc, &initialData, &mVertexBuffer));

    Core::LogInfo("Triangle renderer created.");
    return true;
}

void TriangleRenderer::Render(ID3D11DeviceContext* context)
{
    const UINT stride = sizeof(Vertex);
    const UINT offset = 0;
    ID3D11Buffer* vertexBuffer = mVertexBuffer.Get();

    context->IASetInputLayout(mInputLayout.Get());
    context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    context->VSSetShader(mVertexShader.Get(), nullptr, 0);
    context->PSSetShader(mPixelShader.Get(), nullptr, 0);

    context->Draw(3, 0);
}
