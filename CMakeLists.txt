cmake_minimum_required(VERSION 3.16)
project(MyProject LANGUAGES CXX)

# ---- C++ 标准 ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- 默认 Release（CMake 会自动加 -O3 / -DNDEBUG，MSVC 会加 /O2 /DNDEBUG）----
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---- 收集 src 下所有 cpp（递归子目录）----
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# ---- 可执行文件 code ----
add_executable(code ${SOURCES})

# ---- 头文件目录 ----
target_include_directories(code PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# ---- MSVC: 源文件/执行字符集统一为 UTF-8 ----
if(MSVC)
    target_compile_options(code PRIVATE /utf-8 /W4)
    # 关闭strcpy告警
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(code PRIVATE -Wall -Wextra)
endif()

# ---- 输出到 build/code（CMAKE_BINARY_DIR 即 build/）----
set_target_properties(code PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)