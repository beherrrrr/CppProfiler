#pragma once

#include "ProfilerDeserializer.h"
#include <fstream>

namespace MyProfiler {

/**
 * BinaryDeserializer - 二进制格式反序列化实现
 */
class BinaryDeserializer : public ProfilerDeserializer {
public:
    BinaryDeserializer() = default;
    ~BinaryDeserializer() override = default;

    std::vector<std::shared_ptr<ProfileNode>> load(const std::string& filename) override;

    const char* getName() const override { return "BinaryDeserializer"; }

private:
    /**
     * 递归读取节点数据
     */
    static std::shared_ptr<ProfileNode> readNode(std::ifstream& ifs);

    static constexpr const char MAGIC_NUMBER[4] = {'P', 'R', 'O', 'F'};
    static constexpr uint32_t VERSION = 1;
};

} // namespace MyProfiler
