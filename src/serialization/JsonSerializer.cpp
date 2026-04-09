#include "serialization/JsonSerializer.h"
#include "core/ProfileNode.h"
#include <iostream>
#include <functional>

namespace MyProfiler {

bool JsonSerializer::save(const std::string& filename,
                         const std::shared_ptr<ProfileNode>& root) {
    if (!root) {
        std::cerr << "[JsonSerializer] Root node is null!" << std::endl;
        return false;
    }

    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        std::cerr << "[JsonSerializer] Failed to open file: " << filename << std::endl;
        return false;
    }

    try {
        ofs << "{\"traceEvents\": [\n";

        bool first = true;

        // 遍历树并生成events
        walkTree(ofs, root, root, first);

        ofs << "\n]}\n";
        ofs.close();

        std::cout << "[JsonSerializer] Successfully exported to " << filename << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[JsonSerializer] Exception: " << e.what() << std::endl;
        return false;
    }
}

void JsonSerializer::walkTree(std::ofstream& ofs,
                             const std::shared_ptr<ProfileNode>& node,
                             const std::shared_ptr<ProfileNode>& root,
                             bool& first) {
    if (!node || node == root) {
        // 对于root节点，直接遍历children
        if (node) {
            for (const auto& child : node->m_children) {
                walkTree(ofs, child, root, first);
            }
        }
        return;
    }

    // Lambda用于写入TraceEvent
    auto emit_event = [&](const std::string& name, char ph, int64_t ts) {
        if (!first) ofs << ",\n";
        ofs << "{\"name\": \"" << escapeJsonString(name)
            << "\", \"cat\": \"PERF\", \"ph\": \"" << ph
            << "\", \"pid\": 1, \"tid\": 1, \"ts\": " << ts << "}";
        first = false;
    };

    // 写入Begin事件
    emit_event(node->m_name, 'B', node->m_start_us);

    // 递归处理子节点
    for (const auto& child : node->m_children) {
        walkTree(ofs, child, root, first);
    }

    // 写入End事件
    emit_event(node->m_name, 'E', node->m_start_us + node->m_duration.count());
}

std::string JsonSerializer::escapeJsonString(const std::string& input) {
    std::string result;
    for (char c : input) {
        switch (c) {
            case '"':
                result += "\\\"";
                break;
            case '\\':
                result += "\\\\";
                break;
            case '\b':
                result += "\\b";
                break;
            case '\f':
                result += "\\f";
                break;
            case '\n':
                result += "\\n";
                break;
            case '\r':
                result += "\\r";
                break;
            case '\t':
                result += "\\t";
                break;
            default:
                result += c;
        }
    }
    return result;
}

} // namespace MyProfiler
