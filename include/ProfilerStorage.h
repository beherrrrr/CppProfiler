#pragma once
#include "Profiler.h"
#include <string>
#include <fstream>

namespace MyProfiler {

class ProfilerStorage {
public:
    // 核心导出接口
    static bool SaveToBinary(const std::string& filename, const std::shared_ptr<Node>& root);

private:
    // 递归写入节点信息
    static void WriteNode(std::ofstream& ofs, const std::shared_ptr<Node>& node);
};

} // namespace MyProfiler