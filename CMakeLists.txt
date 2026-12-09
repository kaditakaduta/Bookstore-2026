cmake_minimum_required(VERSION 3.15)

project(MyProject VERSION 1.0 LANGUAGES CXX)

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
endif()

# 目标名叫 code，产物文件名就是 code
add_executable(code ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_include_directories(code PRIVATE ${INCLUDE_DIR})
if(TARGET core)
    target_link_libraries(code PRIVATE core)
endif()

# 保证产物落在 build 根目录（不论构建配置是 Debug/Release 还是单/多配置生成器）
set_target_properties(code PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY             ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_DEBUG       ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELEASE     ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${PROJECT_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL  ${PROJECT_BINARY_DIR}
)