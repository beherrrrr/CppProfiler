#pragma once

#include <string>
#include <memory>

namespace MyProfiler {

/**
 * ProfileLogger - 抽象日志输出接口
 * 支持各种输出目标：控制台、文件、网络等
 */
class ProfileLogger {
public:
    virtual ~ProfileLogger() = default;

    /**
     * 输出单行文本
     */
    virtual void logLine(const std::string& content) = 0;

    /**
     * 输出格式化的节点信息
     * @param prefix 树形前缀
     * @param node_name 节点名称
     * @param metrics 性能指标 [duration(ms), percentage(%)]
     */
    virtual void logFormatted(const std::string& prefix,
                             const std::string& node_name,
                             const std::string& metrics) = 0;

    /**
     * 开始输出（可用于文件头、表格初始化等）
     */
    virtual void beginOutput() {}

    /**
     * 结束输出（可用于文件尾、汇总信息等）
     */
    virtual void endOutput() {}
};

} // namespace MyProfiler
