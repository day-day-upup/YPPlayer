set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")
cmake_minimum_required(VERSION 3.16)

project(YPPlayer VERSION 1.0.0 LANGUAGES CXX C)

find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==============================
# 第三方库路径
# ==============================
set(DEPS_Dir ${CMAKE_SOURCE_DIR}/Deps)
set(GLFW_DIR ${DEPS_Dir}/GLFW)
set(GLAD_DIR ${DEPS_Dir}/Glad)
set(FFMPEG_DIR ${DEPS_Dir}/ffmpeg)

# ==============================
# 自动分平台链接配置
# ==============================
if(WIN32)
    # Windows 库路径
    link_directories(
        ${GLFW_DIR}/lib
        ${FFMPEG_DIR}/lib
    )

    if(MSVC)
        # VS2022 编译器
        set(PLATFORM_LIBS
            glfw3.lib
            avcodec.lib
            avformat.lib
            avutil.lib
            swscale.lib
            swresample.lib
            opengl32.lib
        )
    elseif(MINGW)
        # MinGW 编译器
        set(PLATFORM_LIBS
            glfw3
            avcodec
            avformat
            avutil
            swscale
            swresample
            opengl32
        )
    endif()
else()
    # Linux
    link_directories(
        ${GLFW_DIR}/lib
        ${FFMPEG_DIR}/lib
    )
    set(PLATFORM_LIBS
        glfw
        avcodec
        avformat
        avutil
        swscale
        swresample
        GL
        pthread
        dl
    )
endif()

# ==============================
# 进入源码目录
# ==============================
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Src)