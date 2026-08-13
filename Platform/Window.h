#pragma once
#include <windows.h>

#include <cstdint>
#include <functional>

// Win32 창만 담당한다. D3D는 전혀 알지 못하며, 크기 변경은 콜백으로만 알린다.
class Window
{
public:
    struct Desc
    {
        const wchar_t* title  = L"Engine";
        uint32_t       width  = 800; // 클라이언트 영역 기준
        uint32_t       height = 600;
    };

    bool Create(HINSTANCE hInstance, const Desc& desc);

    bool PumpMessages();                    // WM_QUIT을 받으면 false
    void SetTitle(const wchar_t* title);

    HWND     Handle()       const { return mHwnd; }
    uint32_t ClientWidth()  const { return mClientWidth; }
    uint32_t ClientHeight() const { return mClientHeight; }
    bool     IsMinimized()  const { return mMinimized; }

    // 상위 계층이 연결한다. 무엇을 다시 만들지는 Window가 정하지 않는다.
    std::function<void(uint32_t, uint32_t)> OnResize;

private:
    static LRESULT CALLBACK WndProcThunk(HWND, UINT, WPARAM, LPARAM);
    LRESULT MsgProc(HWND, UINT, WPARAM, LPARAM);
    void NotifyResize();

    HWND     mHwnd         = nullptr;
    uint32_t mClientWidth  = 0;
    uint32_t mClientHeight = 0;
    bool     mMinimized    = false;
    bool     mResizing     = false;
};
