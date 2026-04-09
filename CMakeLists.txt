cmake_minimum_required(VERSION 3.10)
project(CppProfiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 编译选项优化
# -O3: 极致性能优化
# -fPIC: 编译动态库必须的“位置无关代码”选项
add_compile_options(-O3 -Wall -Wextra -fPIC)

# 包含头文件路径
include_directories(include)

# 2. 定义库源文件
set(PROFILER_SOURCES
    # Core Profiling Engine
    src/core/ProfilerContext.cpp
    
    # Serialization Layer (导出功能)
    src/serialization/BinarySerializer.cpp
    src/serialization/JsonSerializer.cpp
    
    # Deserialization Layer (导入功能)
    src/parser/BinaryDeserializer.cpp
    
    # Output Layer (输出功能)
    src/output/ConsoleLogger.cpp
)

# 2. 将库编译为动态库 (SHARED)
# 在 Linux 下生成 libProfiler.so
add_library(Profiler SHARED ${PROFILER_SOURCES})

# 3. 自动遍历并编译所有例程
# 寻找 examples 目录下所有的 .cpp 文件
file(GLOB EXAMPLE_SOURCES "examples/*.cpp")

foreach(SOURCE_FILE ${EXAMPLE_SOURCES})
    # 获取文件名（不带后缀）作为可执行程序名
    get_filename_component(EXE_NAME ${SOURCE_FILE} NAME_WE)
    
    # 定义可执行文件
    add_executable(${EXE_NAME} ${SOURCE_FILE})
    
    # 链接动态库
    target_link_libraries(${EXE_NAME} Profiler)
    
    # 设置 RPATH，确保运行时能找到同目录下的 .so 文件（Linux 常用）
    set_target_properties(${EXE_NAME} PROPERTIES INSTALL_RPATH "$ORIGIN")
    set_target_properties(${EXE_NAME} PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
    
    message(STATUS "Configuring example: ${EXE_NAME}")
endforeach()