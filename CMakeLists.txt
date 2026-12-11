
cmake_minimum_required(VERSION 3.20)

project(FourSeasons LANGUAGES C CXX)

# ==================================================
# C++ CONFIGURATION
# ==================================================

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>"
)

# ==================================================
# SDL3
# ==================================================

set(SDL3_DIR "${CMAKE_SOURCE_DIR}/vendor/SDL3/cmake")

find_package(SDL3 REQUIRED CONFIG)

# ==================================================
# OPENGL
# ==================================================

find_package(OpenGL REQUIRED)

# ==================================================
# GLAD
# ==================================================

add_library(glad STATIC
    vendor/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    vendor/glad/include
)

# ==================================================
# GLM
# ==================================================

add_library(glm INTERFACE)

target_include_directories(glm INTERFACE
    vendor/glm
)

# ==================================================
# STB IMAGE
# ==================================================

add_library(stb STATIC
    vendor/stb/stb_image.cpp
)

target_include_directories(stb PUBLIC
    vendor/stb
)

# ==================================================
# IMGUI
# ==================================================

add_library(imgui STATIC
    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp
    vendor/imgui/imgui_demo.cpp

    vendor/imgui/backends/imgui_impl_sdl3.cpp
    vendor/imgui/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    vendor/imgui
    vendor/imgui/backends
)

target_link_libraries(imgui PUBLIC
    SDL3::SDL3
    OpenGL::GL
)


# ==================================================
# ENGINE
# ==================================================

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    src/Engine/*.cpp
    src/Engine/*.h
)

if(ENGINE_SOURCES)

    add_library(Engine STATIC
        ${ENGINE_SOURCES}
    )

    target_include_directories(Engine PUBLIC
        ${CMAKE_SOURCE_DIR}/src
    )

    target_link_libraries(Engine PUBLIC
        SDL3::SDL3
        glad
        glm
        stb
        OpenGL::GL
    )

else()

    add_library(Engine INTERFACE)

    target_include_directories(Engine INTERFACE
        ${CMAKE_SOURCE_DIR}/src
    )

    target_link_libraries(Engine INTERFACE
        SDL3::SDL3
        glad
        glm
        stb
        OpenGL::GL
    )

endif()

# ==================================================
# GAME
# ==================================================

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/*.h"
)

add_executable(FourSeasons ${SOURCES})

target_include_directories(FourSeasons PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(FourSeasons PRIVATE
    Engine
    imgui
)

if(MSVC)

    target_compile_options(FourSeasons PRIVATE
        /W4
        /permissive-
        /utf-8
    )

else()

    target_compile_options(FourSeasons PRIVATE
        -Wall
        -Wextra
    )

endif()

# ==================================================
# WINDOWS APPLICATION
# ==================================================

set_target_properties(FourSeasons PROPERTIES
    WIN32_EXECUTABLE $<CONFIG:Release>
)

# ==================================================
# WORKING DIRECTORY
# ==================================================

set_property(TARGET FourSeasons PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

# ==================================================
# SDL3 DLL
# ==================================================

add_custom_command(TARGET FourSeasons POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:SDL3::SDL3>
    $<TARGET_FILE_DIR:FourSeasons>
)
