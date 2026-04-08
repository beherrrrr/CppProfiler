#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <memory>
#include <iomanip>

namespace MyProfiler {

struct Node {
    std::string name;
    std::chrono::steady_clock::time_point start_time;
    int64_t start_us; 
    std::chrono::microseconds duration{0};
    std::vector<std::shared_ptr<Node>> children;
    std::weak_ptr<Node> parent;

    explicit Node(std::string n, std::shared_ptr<Node> p = nullptr) 
        : name(std::move(n)), parent(p) {
        start_time = std::chrono::steady_clock::now();
    }
};

class ProfilerContext {
public:
    static ProfilerContext& GetInstance();
    
    std::shared_ptr<Node> GetRoot() const { return root; }
    
    // 基础接口
    void PushNode(const std::string& name);
    void PopNode();
    
    // 打印接口：支持深度控制
    void PrintResult(int max_depth = -1);
    
    // 导出接口：由 ProfilerStorage 实现
    void ExportBinary(const std::string& filename);

    // 辅助接口：允许打印外部传入的节点树（用于解析验证）
    void PrintExternalNode(const std::shared_ptr<Node>& node, int current_depth, 
                           double parent_duration, std::string prefix, bool isLast);

    void ExportJson(const std::string& filename);

private:
    ProfilerContext();
    
    void PrintNode(const std::shared_ptr<Node>& node, 
                   int current_depth, 
                   int max_depth, 
                   double parent_duration, 
                   std::string prefix, 
                   bool isLast);

    std::shared_ptr<Node> root;
    std::shared_ptr<Node> current;
    std::chrono::steady_clock::time_point base_time;
};

class ScopedTimer {
public:
    explicit ScopedTimer(const std::string& name) {
        ProfilerContext::GetInstance().PushNode(name);
    }
    ~ScopedTimer() {
        ProfilerContext::GetInstance().PopNode();
    }
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;
};

} // namespace MyProfiler

// 宏定义：处理行号连接问题
#define PROFILER_CONCAT_INNER(a, b) a##b
#define PROFILER_CONCAT(a, b) PROFILER_CONCAT_INNER(a, b)

#if defined(__GNUC__) || defined(__clang__)
    #define PROFILE_FUNCTION() \
        MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(__PRETTY_FUNCTION__)
#else
    #define PROFILE_FUNCTION() \
        MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(__FUNCTION__)
#endif

#define PROFILE_SCOPE(name) \
    MyProfiler::ScopedTimer PROFILER_CONCAT(timer, __LINE__)(name)
