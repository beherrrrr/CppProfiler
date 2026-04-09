#pragma once

#include <memory>
#include <string>

namespace MyProfiler {

class ProfileNode;

/**
 * ProfilerSerializer - 抽象序列化接口
 * 支持多种输出格式：Binary、JSON、CSV等
 */
class ProfilerSerializer {
public:
    virtual ~ProfilerSerializer() = default;

    /**
     * 将性能数据序列化到文件
     * @param filename 目标文件路径
     * @param root 根节点
     * @return 是否成功
     */
    virtual bool save(const std::string& filename,
                     const std::shared_ptr<ProfileNode>& root) = 0;

    /**
     * 获取序列化器的名称
     */
    virtual const char* getName() const = 0;
};

} // namespace MyProfiler
