#pragma once
#include "Profiler.h"
#include <string>
#include <vector>
#include <memory>
#include <fstream>

namespace MyProfiler {

class ProfilerParser {
public:
    // 从文件解析出完整的节点树
    static std::vector<std::shared_ptr<Node>> LoadFromBinary(const std::string& filename);

private:
    // 递归读取节点
    static std::shared_ptr<Node> ReadNode(std::ifstream& ifs);
};

} // namespace MyProfiler