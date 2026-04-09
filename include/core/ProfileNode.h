#pragma once

#include <string>
#include <vector>
#include <memory>
#include <chrono>

namespace MyProfiler {

/**
 * ProfileNode - 性能分析的树形节点
 * 使用重构后的命名规范：m_前缀私有成员、snake_case变量
 */
struct ProfileNode {
    std::string m_name;
    std::chrono::steady_clock::time_point m_start_time;
    int64_t m_start_us{0};
    std::chrono::microseconds m_duration{0};
    std::vector<std::shared_ptr<ProfileNode>> m_children;
    std::weak_ptr<ProfileNode> m_parent;

    explicit ProfileNode(std::string name, std::shared_ptr<ProfileNode> parent = nullptr)
        : m_name(std::move(name)), m_parent(parent) {
        m_start_time = std::chrono::steady_clock::now();
    }

    ~ProfileNode() = default;

    /**
     * 获取节点名称
     */
    const std::string& getName() const { return m_name; }

    /**
     * 获取节点耗时（微秒）
     */
    int64_t getDurationUs() const { return m_duration.count(); }

    /**
     * 获取节点耗时（毫秒）
     */
    double getDurationMs() const { return m_duration.count() / 1000.0; }

    /**
     * 获取子节点列表
     */
    const std::vector<std::shared_ptr<ProfileNode>>& getChildren() const { return m_children; }

    /**
     * 获取父节点
     */
    std::shared_ptr<ProfileNode> getParent() const { return m_parent.lock(); }

    /**
     * 添加子节点
     */
    void addChild(std::shared_ptr<ProfileNode> child) {
        if (child) {
            m_children.push_back(child);
        }
    }
};

} // namespace MyProfiler
