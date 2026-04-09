#include "Profiler.h"
#include "parser/BinaryDeserializer.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <random>

/**
 * test_persistence.cpp - 演示如何保存和加载性能数据
 */

// 模拟业务逻辑
void SubSystem() {
    PROFILE_FUNCTION();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
}

void ComplexLogic() {
    PROFILE_FUNCTION();
    PROFILE_SCOPE("InnerDataProcess");
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    SubSystem();
}

int main() {
    const std::string bin_file = "test_data.bin";

    // --- 第一部分：生成并保存数据 ---
    std::cout << "[Step 1] Running tasks and saving to binary..." << std::endl;
    {
        PROFILE_SCOPE("RootTask");
        ComplexLogic();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    // 获取单例中的根节点并保存
    auto& context = MyProfiler::getProfilerContext();
    
    // 使用新的导出接口
    context.exportBinary(bin_file);

    // --- 第二部分：从文件解析并重新打印 ---
    std::cout << "\n[Step 2] Loading data from binary and parsing..." << std::endl;
    
    MyProfiler::BinaryDeserializer deserializer;
    auto loaded_roots = deserializer.load(bin_file);

    if (loaded_roots.empty()) {
        std::cerr << "[Error] Failed to load data!" << std::endl;
        return -1;
    }

    std::cout << "\n=== Parsed Result from Binary File ===" << std::endl;
    
    // 计算总耗时用于百分比显示
    double total_time = 0;
    for (const auto& root : loaded_roots) {
        total_time += root->m_duration.count();
    }

    // 使用Context的printExternalNode来展示解析的数据
    for (const auto& root : loaded_roots) {
        context.printExternalNode(root, 0, total_time, "", true);
    }

    std::cout << "\n[Success] Persistence test completed!" << std::endl;

    return 0;
}