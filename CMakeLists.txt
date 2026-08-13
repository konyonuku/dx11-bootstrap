cmake_minimum_required(VERSION 3.10.0)
project(engine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(engine
    main.cpp
    Core/Log.h
    Core/GameTimer.h Core/GameTimer.cpp
    Platform/Window.h Platform/Window.cpp
    Graphics/GraphicsDevice.h Graphics/GraphicsDevice.cpp
    Graphics/SwapChain.h Graphics/SwapChain.cpp
    Graphics/TriangleRenderer.h Graphics/TriangleRenderer.cpp
)

target_include_directories(engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(engine PRIVATE
    d3d11
    dxgi
    d3dcompiler.lib
)

target_compile_definitions(engine PRIVATE
    $<$<CONFIG:Debug>:_DEBUG>
)

target_compile_options(engine PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)

add_custom_command(TARGET engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:engine>/Shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/Shaders/Triangle.hlsl"
            "$<TARGET_FILE_DIR:engine>/Shaders/Triangle.hlsl"
)
