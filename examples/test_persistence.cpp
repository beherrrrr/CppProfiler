#include "Profiler.h"
#include "ProfilerStorage.h"
#include "ProfilerParser.h"
#include <thread>
#include <chrono>
#include <random>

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
    auto& context = MyProfiler::ProfilerContext::GetInstance();
    // 假设我们在 Context 中添加一个接口获取 root 节点
    if (MyProfiler::ProfilerStorage::SaveToBinary(bin_file, context.GetRoot())) {
        std::cout << "[Success] Data serialized to " << bin_file << std::endl;
    }

    // --- 第二部分：从文件解析并重新打印 ---
    std::cout << "\n[Step 2] Loading data from binary and parsing..." << std::endl;
    auto loaded_roots = MyProfiler::ProfilerParser::LoadFromBinary(bin_file);

    if (loaded_roots.empty()) {
        std::cerr << "[Error] Failed to load data!" << std::endl;
        return -1;
    }

    // 为了使用我们之前的 PrintNode 逻辑，我们可以利用 Context 打印，
    // 或者写一个独立的静态打印工具。这里演示直接展示解析结果：
    std::cout << "\n=== Parsed Result from Binary File ===" << std::endl;
    
    // 我们手动计算一下总时间用于占比显示
    double total_time = 0;
    for(auto& r : loaded_roots) total_time += r->duration.count();

    // 借用之前的打印逻辑进行验证 (假设你已将 PrintNode 设为 public 或放在工具类中)
    // 这里为了演示，假设我们已经有一个简单的打印函数
    for (auto& root : loaded_roots) {
        context.PrintExternalNode(root, 0, total_time, "", true);
    }

    return 0;
}