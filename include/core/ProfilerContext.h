#pragma once

#include "core/ProfileNode.h"
#include "output/ProfileLogger.h"
#include "serialization/ProfilerSerializer.h"
#include <memory>
#include <string>

namespace MyProfiler {

/**
 * ProfilerContext - 性能分析上下文管理器
 * 
 * 职责：
 * 1. 管理性能数据树（PushNode/PopNode）
 * 2. 输出结果（PrintResult - 使用注入的Logger）
 * 3. 序列化数据（导出为Binary/Json - 使用注入的Serializer）
 * 
 * 采用依赖注入模式，支持自定义Logger和Serializer
 */
class ProfilerContext {
public:
    /**
     * 获取单例实例（线程安全）
     */
    static ProfilerContext& getInstance();

    /**
     * 获取根节点
     */
    std::shared_ptr<ProfileNode> getRoot() const { return m_root; }

    /**
     * 获取当前节点
     */
    std::shared_ptr<ProfileNode> getCurrent() const { return m_current; }

    // ===== 数据管理接口 =====

    /**
     * 创建新的性能计时节点并进入该节点
     */
    void pushNode(const std::string& name);

    /**
     * 退出当前节点，计算耗时
     */
    void popNode();

    // ===== 输出接口 =====

    /**
     * 打印性能分析结果
     * @param max_depth 最大显示深度（-1表示无限制）
     */
    void printResult(int max_depth = -1);

    /**
     * 打印外部节点树（用于解析验证）
     */
    void printExternalNode(const std::shared_ptr<ProfileNode>& node,
                          int current_depth,
                          double parent_duration,
                          const std::string& prefix,
                          bool is_last);

    // ===== 序列化接口 =====

    /**
     * 导出为二进制格式
     */
    void exportBinary(const std::string& filename);

    /**
     * 导出为JSON格式（Chrome TraceEvent）
     */
    void exportJson(const std::string& filename);

    /**
     * 使用自定义Serializer导出
     */
    void exportWithSerializer(const std::string& filename,
                            const std::shared_ptr<ProfilerSerializer>& serializer);

    // ===== 依赖注入接口 =====

    /**
     * 设置日志输出器（用于自定义输出行为）
     */
    void setLogger(std::shared_ptr<ProfileLogger> logger) { m_logger = logger; }

    /**
     * 设置二进制序列化器
     */
    void setBinarySerializer(std::shared_ptr<ProfilerSerializer> serializer) {
        m_binary_serializer = serializer;
    }

    /**
     * 设置JSON序列化器
     */
    void setJsonSerializer(std::shared_ptr<ProfilerSerializer> serializer) {
        m_json_serializer = serializer;
    }

    /**
     * 获取当前日志输出器
     */
    std::shared_ptr<ProfileLogger> getLogger() const { return m_logger; }

private:
    // 禁用复制和移动
    ProfilerContext(const ProfilerContext&) = delete;
    ProfilerContext& operator=(const ProfilerContext&) = delete;
    ProfilerContext(ProfilerContext&&) = delete;
    ProfilerContext& operator=(ProfilerContext&&) = delete;

    ProfilerContext();
    ~ProfilerContext() = default;

    // ===== 私有辅助方法 =====

    /**
     * 递归打印节点树
     */
    void printNode(const std::shared_ptr<ProfileNode>& node,
                   int current_depth,
                   int max_depth,
                   double parent_duration,
                   const std::string& prefix,
                   bool is_last);

    // ===== 成员变量 =====

    std::shared_ptr<ProfileNode> m_root;
    std::shared_ptr<ProfileNode> m_current;
    std::chrono::steady_clock::time_point m_base_time;

    // 依赖注入的组件
    std::shared_ptr<ProfileLogger> m_logger;
    std::shared_ptr<ProfilerSerializer> m_binary_serializer;
    std::shared_ptr<ProfilerSerializer> m_json_serializer;
};

} // namespace MyProfiler
