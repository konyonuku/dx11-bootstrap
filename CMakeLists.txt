cmake_minimum_required(VERSION 3.10.0)
project(engine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(engine
    main.cpp
    D3DInit.h D3DInit.cpp
    WindowHandle.h WindowHandle.cpp
    GameTimer.h GameTimer.cpp
)

target_link_libraries(engine PRIVATE
    d3d11
    dxgi
)

target_compile_definitions(engine PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
)

target_compile_options(engine PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)