#include "Profiler.h"
#include <thread>
#include <chrono>
#include <random>

// 模拟带有随机波动的耗时任务
void SimulateWork(int min_ms, int max_ms) {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(min_ms, max_ms);
    std::this_thread::sleep_for(std::chrono::milliseconds(dis(gen)));
}

void NetworkUpload() {
    PROFILE_FUNCTION();
    SimulateWork(5, 60); // 模拟上传网络延迟
}

void DataLayer() {
    PROFILE_FUNCTION();
    {
        PROFILE_SCOPE("DatabaseQuery");
        SimulateWork(5, 20);
    }
    {
        PROFILE_SCOPE("DataParsing");
        SimulateWork(5, 15);
    }
}

void AlgorithmEngine() {
    PROFILE_FUNCTION();
    DataLayer();
    
    {
        PROFILE_SCOPE("MatrixComputation");
        SimulateWork(5, 80);
    }
    
    // 模拟某种逻辑导致的内部再次调用
    DataLayer();
}

int main() {
    std::cout << "Starting performance tracing..." << std::endl;

    {
        PROFILE_SCOPE("MainPipeline");

        // 模拟 5 帧的处理过程
        for (int i = 0; i < 5; ++i) {
            std::string frame_name = "Frame_Process_" + std::to_string(i);
            PROFILE_SCOPE(frame_name.c_str());

            AlgorithmEngine();

            // 模拟每一帧处理完后的短暂空隙
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        NetworkUpload();
    }

    // 1. 在控制台打印，确认逻辑占比
    MyProfiler::ProfilerContext::GetInstance().PrintResult();

    // 2. 导出 JSON，用于 Chrome Tracing 可视化
    MyProfiler::ProfilerContext::GetInstance().ExportJson("trace_result.json");

    return 0;
}