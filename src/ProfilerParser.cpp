#include "ProfilerParser.h"
#include <iostream>

namespace MyProfiler {

std::vector<std::shared_ptr<Node>> ProfilerParser::LoadFromBinary(const std::string& filename) {
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) return {};

    // 1. 校验 Magic Number
    char magic[4];
    ifs.read(magic, 4);
    if (magic[0] != 'P' || magic[1] != 'R' || magic[2] != 'O' || magic[3] != 'F') {
        std::cerr << "Invalid file format!" << std::endl;
        return {};
    }

    // 2. 读取版本号
    uint32_t version;
    ifs.read(reinterpret_cast<char*>(&version), sizeof(version));

    // 3. 读取顶层节点数量
    size_t count;
    ifs.read(reinterpret_cast<char*>(&count), sizeof(count));

    std::vector<std::shared_ptr<Node>> roots;
    for (size_t i = 0; i < count; ++i) {
        roots.push_back(ReadNode(ifs));
    }
    return roots;
}

std::shared_ptr<Node> ProfilerParser::ReadNode(std::ifstream& ifs) {
    // 读取名称长度和内容
    size_t name_len;
    ifs.read(reinterpret_cast<char*>(&name_len), sizeof(name_len));
    std::string name(name_len, ' ');
    ifs.read(&name[0], name_len);

    // 创建节点 (注意：解析时不记录 start_time，直接写入最终 duration)
    auto node = std::make_shared<Node>(name);
    
    // 读取耗时
    int64_t dur_val;
    ifs.read(reinterpret_cast<char*>(&dur_val), sizeof(dur_val));
    node->duration = std::chrono::microseconds(dur_val);

    // 读取子节点数量并递归
    size_t child_count;
    ifs.read(reinterpret_cast<char*>(&child_count), sizeof(child_count));
    for (size_t i = 0; i < child_count; ++i) {
        auto child = ReadNode(ifs);
        child->parent = node; // 维护父子引用
        node->children.push_back(child);
    }

    return node;
}

} // namespace MyProfiler