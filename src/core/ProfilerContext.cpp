#include "core/ProfilerContext.h"
#include "output/ConsoleLogger.h"
#include "serialization/BinarySerializer.h"
#include "serialization/JsonSerializer.h"
#include <iostream>
#include <iomanip>
#include <functional>

namespace MyProfiler {

ProfilerContext& ProfilerContext::getInstance() {
    // thread_local确保每个线程有独立的实例
    static thread_local ProfilerContext instance;
    return instance;
}

ProfilerContext::ProfilerContext() {
    m_base_time = std::chrono::steady_clock::now();
    m_root = std::make_shared<ProfileNode>("Root");
    m_current = m_root;

    // 初始化默认的Logger和Serializer
    m_logger = std::make_shared<ConsoleLogger>(true);
    m_binary_serializer = std::make_shared<BinarySerializer>();
    m_json_serializer = std::make_shared<JsonSerializer>();
}

void ProfilerContext::pushNode(const std::string& name) {
    auto new_node = std::make_shared<ProfileNode>(name, m_current);

    // 计算相对于基准时间的偏移（微秒）
    new_node->m_start_us = std::chrono::duration_cast<std::chrono::microseconds>(
        new_node->m_start_time - m_base_time).count();

    m_current->m_children.push_back(new_node);
    m_current = new_node;
}

void ProfilerContext::popNode() {
    auto now = std::chrono::steady_clock::now();
    m_current->m_duration = std::chrono::duration_cast<std::chrono::microseconds>(
        now - m_current->m_start_time);

    if (auto parent = m_current->getParent()) {
        m_current = parent;
    }
}

void ProfilerContext::printResult(int max_depth) {
    if (!m_logger) {
        return;
    }

    m_logger->beginOutput();

    std::string header = "Max Depth: ";
    header += (max_depth == -1 ? "Unlimited" : std::to_string(max_depth));
    m_logger->logLine(header);

    double total_time = 0;
    for (const auto& child : m_root->m_children) {
        total_time += child->m_duration.count();
    }

    for (size_t i = 0; i < m_root->m_children.size(); ++i) {
        bool is_last = (i == m_root->m_children.size() - 1);
        printNode(m_root->m_children[i], 0, max_depth, total_time, "", is_last);
    }

    m_logger->endOutput();
}

void ProfilerContext::printExternalNode(const std::shared_ptr<ProfileNode>& node,
                                       int current_depth,
                                       double parent_duration,
                                       const std::string& prefix,
                                       bool is_last) {
    // 外部节点打印不限制深度
    printNode(node, current_depth, -1, parent_duration, prefix, is_last);
}

void ProfilerContext::printNode(const std::shared_ptr<ProfileNode>& node,
                               int current_depth,
                               int max_depth,
                               double parent_duration,
                               const std::string& prefix,
                               bool is_last) {
    if (!node) return;

    double duration_ms = node->getDurationMs();
    double percentage = (parent_duration > 0) ? (node->m_duration.count() / parent_duration) * 100.0 : 100.0;

    // 构建前缀
    std::string node_prefix = prefix;
    if (current_depth >= 0) {
        node_prefix += (is_last ? "└── " : "├── ");
    }

    // 构建性能指标字符串
    std::string metrics;
    metrics += std::to_string(duration_ms).substr(0, 6);  // 显示6个字符的duration
    metrics += "ms, ";
    metrics += std::to_string(percentage).substr(0, 5);   // 显示5个字符的percentage
    metrics += "%";

    if (m_logger) {
        m_logger->logFormatted(node_prefix, node->getName(), metrics);
    }

    // 深度控制
    if (max_depth != -1 && current_depth >= max_depth) {
        if (!node->m_children.empty()) {
            std::string next_prefix = prefix + (is_last ? "    " : "│   ");
            if (m_logger) {
                m_logger->logLine(next_prefix + "└── ...");
            }
        }
        return;
    }

    // 递归打印子节点
    std::string next_prefix = prefix + (current_depth < 0 ? "" : (is_last ? "    " : "│   "));
    for (size_t i = 0; i < node->m_children.size(); ++i) {
        bool last_child = (i == node->m_children.size() - 1);
        printNode(node->m_children[i], current_depth + 1, max_depth,
                 static_cast<double>(node->m_duration.count()), next_prefix, last_child);
    }
}

void ProfilerContext::exportBinary(const std::string& filename) {
    if (!m_binary_serializer) {
        std::cerr << "[ProfilerContext] Binary serializer not set!" << std::endl;
        return;
    }

    exportWithSerializer(filename, m_binary_serializer);
}

void ProfilerContext::exportJson(const std::string& filename) {
    if (!m_json_serializer) {
        std::cerr << "[ProfilerContext] Json serializer not set!" << std::endl;
        return;
    }

    exportWithSerializer(filename, m_json_serializer);
}

void ProfilerContext::exportWithSerializer(const std::string& filename,
                                         const std::shared_ptr<ProfilerSerializer>& serializer) {
    if (!serializer) {
        std::cerr << "[ProfilerContext] Serializer is null!" << std::endl;
        return;
    }

    if (!m_root) {
        std::cerr << "[ProfilerContext] Root node is null!" << std::endl;
        return;
    }

    serializer->save(filename, m_root);
}

} // namespace MyProfiler
