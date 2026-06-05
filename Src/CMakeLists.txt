# 收集你的所有 cpp 源文件
file(GLOB_RECURSE CPP_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
)

# 收集 GLAD 源文件
set(GLAD_SOURCES ${GLAD_DIR}/src/glad.c)

# ==============================
# 生成可执行文件
# ==============================
add_executable(${PROJECT_NAME}
    ${CPP_SOURCES}
    ${GLAD_SOURCES}
)

# ==============================
# 包含第三方头文件
# ==============================
target_include_directories(${PROJECT_NAME} PRIVATE
    ${GLFW_DIR}/include
    ${GLAD_DIR}/include
    ${FFMPEG_DIR}/include
)

# ==============================
# 链接所有库
# ==============================
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PLATFORM_LIBS}
    Threads::Threads # 内置的跨平台线程
    opengl32.lib   # 链接windows上的opengl
)

# ==============================
# 安装输出到 build/bin
# ==============================
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_BINARY_DIR}/bin
)