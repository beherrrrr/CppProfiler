#include "Profiler.h"
#include "ProfilerStorage.h" // 确保包含 Storage 的定义
#include <functional>

namespace MyProfiler {

ProfilerContext& ProfilerContext::GetInstance() {
    // thread_local 确保每个线程有独立的树，互不干扰
    static thread_local ProfilerContext instance;
    return instance;
}

ProfilerContext::ProfilerContext() {
    base_time = std::chrono::steady_clock::now();
    root = std::make_shared<Node>("Root");
    current = root;
}

void ProfilerContext::PushNode(const std::string& name) {
    auto newNode = std::make_shared<Node>(name, current);
    // 计算相对于基准时间的偏移
    newNode->start_us = std::chrono::duration_cast<std::chrono::microseconds>(
        newNode->start_time - base_time).count();
    
    current->children.push_back(newNode);
    current = newNode;
}

void ProfilerContext::PopNode() {
    auto now = std::chrono::steady_clock::now();
    current->duration = std::chrono::duration_cast<std::chrono::microseconds>(now - current->start_time);
    
    if (auto p = current->parent.lock()) {
        current = p;
    }
}

void ProfilerContext::PrintResult(int max_depth) {
    std::cout << "\n=== Performance Analysis Tree (Max Depth: " 
              << (max_depth == -1 ? "Unlimited" : std::to_string(max_depth)) << ") ===\n";
    
    double total_time = 0;
    for (const auto& child : root->children) total_time += child->duration.count();
    
    for (size_t i = 0; i < root->children.size(); ++i) {
        bool isLast = (i == root->children.size() - 1);
        PrintNode(root->children[i], 0, max_depth, total_time, "", isLast);
    }
}

void ProfilerContext::PrintExternalNode(const std::shared_ptr<Node>& node, int current_depth, 
                                        double parent_duration, std::string prefix, bool isLast) {
    // 外部节点打印不限制深度，设为 -1
    PrintNode(node, current_depth, -1, parent_duration, prefix, isLast);
}

void ProfilerContext::PrintNode(const std::shared_ptr<Node>& node, int current_depth, int max_depth, 
                               double parent_duration, std::string prefix, bool isLast) {
    double current_ms = node->duration.count() / 1000.0;
    double percentage = (parent_duration > 0) ? (node->duration.count() / parent_duration) * 100.0 : 100.0;


    std::cout << prefix;
    if (current_depth >= 0) {
        std::cout << (isLast ? "└── " : "├── ");
    }

    std::cout << node->name << " [" << std::fixed << std::setprecision(2) 
              << current_ms << "ms, " << percentage << "%]\033[0m" << std::endl;

    // 深度控制
    if (max_depth != -1 && current_depth >= max_depth) {
        if (!node->children.empty()) {
            std::string next_prefix = prefix + (isLast ? "    " : "│   ");
            std::cout << next_prefix << "└── ..." << std::endl;
        }
        return; 
    }

    std::string next_prefix = prefix + (current_depth < 0 ? "" : (isLast ? "    " : "│   "));
    for (size_t i = 0; i < node->children.size(); ++i) {
        bool lastChild = (i == node->children.size() - 1);
        PrintNode(node->children[i], current_depth + 1, max_depth, 
                  (double)node->duration.count(), next_prefix, lastChild);
    }
}

void ProfilerContext::ExportBinary(const std::string& filename) {
    if (ProfilerStorage::SaveToBinary(filename, this->root)) {
        std::cout << "[Storage] Successfully exported profile to " << filename << std::endl;
    } else {
        std::cerr << "[Storage] Export failed!" << std::endl;
    }
}

void ProfilerContext::ExportJson(const std::string& filename) {
    std::ofstream ofs(filename);
    if (!ofs.is_open()) return;

    ofs << "{\"traceEvents\": [\n";

    bool first = true;
    
    // 定义一个 Lambda 专门负责安全地写入事件字符串
    auto emit_event = [&](const std::string& name, char ph, int64_t ts) {
        if (!first) ofs << ",\n"; // 只有第一个不加逗号
        ofs << "{\"name\": \"" << name << "\", \"cat\": \"PERF\", \"ph\": \"" << ph 
            << "\", \"pid\": 1, \"tid\": 1, \"ts\": " << ts << "}";
        first = false;
    };

    std::function<void(std::shared_ptr<Node>)> walk = [&](std::shared_ptr<Node> node) {
        if (node != root) {
            // 写入 B 事件
            emit_event(node->name, 'B', node->start_us);
            
            // 递归子节点
            for (auto& child : node->children) walk(child);
            
            // 写入 E 事件
            emit_event(node->name, 'E', node->start_us + node->duration.count());
        } else {
            for (auto& child : node->children) walk(child);
        }
    };

    walk(root);

    ofs << "\n]}\n";
}

} // namespace MyProfiler