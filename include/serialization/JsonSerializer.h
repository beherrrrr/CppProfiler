#pragma once

#include "ProfilerSerializer.h"
#include <fstream>
#include <functional>

namespace MyProfiler {

class ProfileNode;

/**
 * JsonSerializer - JSON格式序列化实现
 * 采用Chrome TraceEvent Format (catapult format)
 */
class JsonSerializer : public ProfilerSerializer {
public:
    JsonSerializer() = default;
    ~JsonSerializer() override = default;

    bool save(const std::string& filename,
             const std::shared_ptr<ProfileNode>& root) override;

    const char* getName() const override { return "JsonSerializer"; }

private:
    using EventEmitter = std::function<void(const std::string&, char, int64_t)>;

    /**
     * 递归遍历节点树，生成TraceEvent事件
     */
    static void walkTree(std::ofstream& ofs,
                        const std::shared_ptr<ProfileNode>& node,
                        const std::shared_ptr<ProfileNode>& root,
                        bool& first);

    /**
     * 处理特殊字符转义
     */
    static std::string escapeJsonString(const std::string& input);
};

} // namespace MyProfiler
