# C++ Multi-Threaded Performance Profiler

A lightweight, non-invasive, and high-performance C++ profiling library designed for system-level performance analysis. It supports nested scope timing, binary serialization for offline analysis, and JSON export for Chrome Tracing visualization.

一个轻量级、非侵入式且高性能的 C++ 性能分析库，专为系统级性能分析设计。支持嵌套作用域计时、用于离线分析的二进制序列化以及用于 Chrome Tracing 可视化的 JSON 导出。

---

## Features | 特性

* **Non-Invasive | 非侵入式**: Easy integration using `PROFILE_FUNCTION()` and `PROFILE_SCOPE()`.
    * 使用宏定义轻松集成，对原有代码逻辑干扰极小。
* **Thread-Safe | 线程安全**: Powered by `thread_local` to ensure independent tracing per thread.
    * 基于 `thread_local` 实现，确保多线程环境下各线程链路互不干扰。
* **Hierarchical Analysis | 层级分析**: Visualizes call stacks as a multi-way tree with percentage breakdown.
    * 将调用栈可视化为多叉树，并自动计算各节点的时间占比。
* **Dual-Format Export | 双格式导出**:
    * **Binary (.bin)**: High-efficiency storage for large-scale profile data. (高效二进制存储)
    * **JSON (.json)**: Compatible with `chrome://tracing` for flame charts. (兼容 Chrome 火焰图)

---

## Quick Start | 快速上手

### 1. Integration | 集成
Simply wrap your functions or blocks with the provided macros:
只需在函数或代码块中使用宏即可：

```cpp
#include "Profiler.h"

void ComplexTask() {
    PROFILE_FUNCTION(); // Automatically records function name | 自动记录函数名
    
    {
        PROFILE_SCOPE("DataTransformation"); 
        // Do some heavy lifting...
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}
```

### 2. Result Output | 结果输出
At the end of your program or a specific logic gate:
在程序结束或特定逻辑节点处：

```cpp
// 1. Print to console with depth control (e.g., depth = 2)
// 控制台打印，支持深度控制
MyProfiler::ProfilerContext::GetInstance().PrintResult(2);

// 2. Export to Binary for later parsing
// 导出二进制文件供后续解析
MyProfiler::ProfilerContext::GetInstance().ExportBinary("output.bin");

// 3. Export to JSON for Chrome Tracing
// 导出 JSON 用于 Chrome 浏览器可视化
MyProfiler::ProfilerContext::GetInstance().ExportJson("trace.json");
```

---

## Visualization | 可视化

To view the timeline and flame charts:
查看时间轴和火焰图：

1.  Open **Google Chrome**.
2.  Navigate to `chrome://tracing`.
3.  Drag and drop the generated `trace.json` file into the window.



---

## Build | 编译

This project uses CMake and builds the core as a **shared library**.
本项目使用 CMake 并将核心库编译为**动态库**。

```bash
mkdir build && cd build
cmake ..
make
```

All examples in the `examples/` directory will be automatically compiled.
`examples/` 目录下的所有例程都会被自动编译。

---

## Project Structure | 项目结构

* `include/`: Header files (Profiler, Storage, Parser).
* `src/`: Core implementation logic.
* `examples/`: Test cases for persistence and visualization.

---

## Design Philosophy | 设计理念

Designed for performance-critical environments like autonomous driving or high-frequency trading. By minimizing the "Observer Effect" through binary I/O and RAII timing, it provides ground-truth insights into your system's behavior.

专为自动驾驶或高频交易等性能敏感环境设计。通过二进制 I/O 和 RAII 计时将“观察者效应”降至最低，为您的系统行为提供最真实的数据洞察。
```