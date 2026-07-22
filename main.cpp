#include <iostream>

#include "D3DInit.h"

/*
ID3D11Device* md3dDevice;
ID3D11DeviceContext* md3dImmediateContext;
*/

int main(int, char**){

    if(!InitDirect3D()) return 1;
    std::cout << "InitDirect3D successfully." << '\n';

    UINT m4xMsaaQuality = 0;
    if(!Check4xMsaaSupport(md3dDevice, m4xMsaaQuality)) {
        std::cout << "4X MSAA unsupported." << '\n';
        return false;
    }
}
