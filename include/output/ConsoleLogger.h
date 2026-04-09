#pragma once

#include "ProfileLogger.h"

namespace MyProfiler {

/**
 * ConsoleLogger - 控制台输出实现
 */
class ConsoleLogger : public ProfileLogger {
public:
    explicit ConsoleLogger(bool use_color = true);
    ~ConsoleLogger() override = default;

    void logLine(const std::string& content) override;
    void logFormatted(const std::string& prefix,
                     const std::string& node_name,
                     const std::string& metrics) override;
    void beginOutput() override;
    void endOutput() override;

private:
    bool m_use_color;

    // 控制台颜色代码
    static constexpr const char* RESET_COLOR = "\033[0m";
    static constexpr const char* GREEN_COLOR = "\033[32m";
    static constexpr const char* BLUE_COLOR = "\033[34m";
    static constexpr const char* YELLOW_COLOR = "\033[33m";
};

} // namespace MyProfiler
