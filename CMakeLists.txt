cmake_minimum_required(VERSION 3.15)

project(MyProject VERSION 1.0 LANGUAGES CXX)

# 如果用户没有指定构建类型，默认设为 Debug
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/src/*.cpp
)
list(REMOVE_ITEM SRC_FILES ${PROJECT_SOURCE_DIR}/src/main.cpp)

if(SRC_FILES)
    add_library(core STATIC ${SRC_FILES})
    target_include_directories(core PUBLIC ${INCLUDE_DIR})
    # 显式确保 Debug 模式下有调试符号（通常 CMAKE_BUILD_TYPE=Debug 已自带 -g，这步是保险）
    target_compile_options(core PRIVATE $<$<CONFIG:Debug>:-g -O0>)
endif()

add_executable(code ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_include_directories(code PRIVATE ${INCLUDE_DIR})
if(TARGET core)
    target_link_libraries(code PRIVATE core)
endif()
# 同样确保可执行文件在 Debug 下有调试符号
target_compile_options(code PRIVATE $<$<CONFIG:Debug>:-g -O0>)

set_target_properties(code PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY             ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_DEBUG       ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELEASE     ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL  ${PROJECT_BINARY_DIR}
)