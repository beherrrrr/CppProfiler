#pragma once

#include <memory>
#include <string>
#include <vector>

namespace MyProfiler {

class ProfileNode;

/**
 * ProfilerDeserializer - 抽象反序列化接口
 */
class ProfilerDeserializer {
public:
    virtual ~ProfilerDeserializer() = default;

    /**
     * 从文件反序列化性能数据
     * @param filename 源文件路径
     * @return 节点列表（若失败返回空列表）
     */
    virtual std::vector<std::shared_ptr<ProfileNode>> load(const std::string& filename) = 0;

    /**
     * 获取反序列化器的名称
     */
    virtual const char* getName() const = 0;
};

} // namespace MyProfiler
