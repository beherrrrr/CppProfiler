#pragma once

#include "ProfilerSerializer.h"
#include <fstream>

namespace MyProfiler {

class ProfileNode;

/**
 * BinarySerializer - 二进制格式序列化实现
 * 格式：
 *   - Magic Number (4 bytes): "PROF"
 *   - Version (4 bytes): uint32_t
 *   - Root Children Count (8 bytes): size_t
 *   - Node Data (递归)
 */
class BinarySerializer : public ProfilerSerializer {
public:
    BinarySerializer() = default;
    ~BinarySerializer() override = default;

    bool save(const std::string& filename,
             const std::shared_ptr<ProfileNode>& root) override;

    const char* getName() const override { return "BinarySerializer"; }

private:
    /**
     * 递归写入节点数据
     */
    static void writeNode(std::ofstream& ofs, const std::shared_ptr<ProfileNode>& node);

    static constexpr const char MAGIC_NUMBER[4] = {'P', 'R', 'O', 'F'};
    static constexpr uint32_t VERSION = 1;
};

} // namespace MyProfiler
