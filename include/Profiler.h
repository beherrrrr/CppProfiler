#pragma once

#include "core/ProfilerContext.h"
#include <string>

namespace MyProfiler {

/**
 * ScopedTimer - RAII风格的性能计时器
 * 
 * 用法：
 *   {
 *       ScopedTimer timer("MyFunction");
 *       // ... 需要计时的代码 ...
 *   } // 自动调用popNode并计算耗时
 */
class ScopedTimer {
public:
    explicit ScopedTimer(const std::string& name) {
        ProfilerContext::getInstance().pushNode(name);
    }

    ~ScopedTimer() {
        ProfilerContext::getInstance().popNode();
    }

    // 禁用复制
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;

    // 允许移动
    ScopedTimer(ScopedTimer&&) = default;
    ScopedTimer& operator=(ScopedTimer&&) = default;
};

} // namespace MyProfiler

// ===== 用户级别的宏定义 =====

/**
 * 宏工具：用于连接符号（避免命名冲突）
 */
#define PROFILER_CONCAT_INNER(a, b) a##b
#define PROFILER_CONCAT(a, b) PROFILER_CONCAT_INNER(a, b)

/**
 * PROFILE_FUNCTION - 自动为整个函数计时
 * 
 * 用法：
 *   void myFunction() {
 *       PROFILE_FUNCTION();
 *       // 函数体
 *   }
 */
#if defined(__GNUC__) || defined(__clang__)
    #define PROFILE_FUNCTION() \
        MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(__PRETTY_FUNCTION__)
#else
    #define PROFILE_FUNCTION() \
        MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(__FUNCTION__)
#endif

/**
 * PROFILE_SCOPE - 为代码块计时
 * 
 * 用法：
 *   {
 *       PROFILE_SCOPE("MyCodeBlock");
 *       // 需要计时的代码
 *   }
 */
/**
 * PROFILE_SCOPE - 为代码块计时
 * 
 * 用法：
 *   {
 *       PROFILE_SCOPE("MyCodeBlock");
 *       // 需要计时的代码
 *   }
 */
#define PROFILE_SCOPE(name) \
    MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(name)

namespace MyProfiler {

/**
 * 便利函数：打印性能分析结果
 */
inline void printProfileResult(int max_depth = -1) {
    ProfilerContext::getInstance().printResult(max_depth);
}

/**
 * 便利函数：导出为二进制格式
 */
inline void exportProfileBinary(const std::string& filename) {
    ProfilerContext::getInstance().exportBinary(filename);
}

/**
 * 便利函数：导出为JSON格式
 */
inline void exportProfileJson(const std::string& filename) {
    ProfilerContext::getInstance().exportJson(filename);
}

/**
 * 便利函数：获取ProfilerContext单例
 */
inline ProfilerContext& getProfilerContext() {
    return ProfilerContext::getInstance();
}

} // namespace MyProfiler
