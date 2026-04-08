#include "Profiler.h"
#include <thread>
#include <chrono>
#include <vector>
#include <random>

void random_sleep() {
    // 使用 thread_local 保证随机数引擎在线程间独立且只初始化一次
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(10, 200);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(distribution(generator)));
}

// 模拟一个递归算法（如文件系统遍历或树处理）
void RecursiveTask(int level) {
    PROFILE_FUNCTION();
    if (level <= 0) return;
    
    random_sleep();
    RecursiveTask(level - 1);
}

// 模拟底层 IO 操作
void LowLevelIO(int id) {
    // 动态构造名称以区分不同的 IO 调用
    std::string scope_name = "IO_Op_" + std::to_string(id);
    PROFILE_SCOPE(scope_name.c_str()); 
    random_sleep();
}

// 模拟数据预处理
void PreProcess() {
    PROFILE_FUNCTION();
    for(int i = 0; i < 3; ++i) {
        LowLevelIO(i);
    }
}

// 模拟核心算法计算
void ComputeEngine() {
    PROFILE_FUNCTION();
    {
        PROFILE_SCOPE("NeuralNetworkInference");
        random_sleep();
    }
    {
        PROFILE_SCOPE("PostProcessing");
        RecursiveTask(2); // 嵌套递归调用
    }
}

void ImageProcessingPipeline() {
    PROFILE_FUNCTION();
    
    PreProcess();
    ComputeEngine();
}

int main() {
    {
        PROFILE_SCOPE("SystemRuntime");
        
        // 第一阶段：系统初始化
        {
            PROFILE_SCOPE("HardwareInit");
            random_sleep();
        }

        // 第二阶段：循环处理多帧数据
        for (int frame = 0; frame < 5; ++frame) {
            std::string frame_name = "Frame_" + std::to_string(frame);
            PROFILE_SCOPE(frame_name.c_str());
            ImageProcessingPipeline();
        }
    }

    // 测试点 1：只看顶层业务模块
    std::cout << "\n--- View Level 0 (Top Level Only) ---";
    MyProfiler::ProfilerContext::GetInstance().PrintResult(0);

    // 测试点 2：看模块内部，但不看递归细节
    std::cout << "\n--- View Level 2 (Module Overview) ---";
    MyProfiler::ProfilerContext::GetInstance().PrintResult(2);

    // 测试点 3：查看完整调用链路
    std::cout << "\n--- View Level Unlimited (Full Trace) ---";
    MyProfiler::ProfilerContext::GetInstance().PrintResult();

    return 0;
}