#include "parser/BinaryDeserializer.h"
#include "core/ProfileNode.h"
#include <iostream>

namespace MyProfiler {

std::vector<std::shared_ptr<ProfileNode>> BinaryDeserializer::load(const std::string& filename) {
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) {
        std::cerr << "[BinaryDeserializer] Failed to open file: " << filename << std::endl;
        return {};
    }

    try {
        // 校验Magic Number
        char magic[4];
        ifs.read(magic, 4);
        if (magic[0] != MAGIC_NUMBER[0] || magic[1] != MAGIC_NUMBER[1] ||
            magic[2] != MAGIC_NUMBER[2] || magic[3] != MAGIC_NUMBER[3]) {
            std::cerr << "[BinaryDeserializer] Invalid file format (magic number mismatch)" << std::endl;
            return {};
        }

        // 读取版本号
        uint32_t version;
        ifs.read(reinterpret_cast<char*>(&version), sizeof(version));
        if (version != VERSION) {
            std::cerr << "[BinaryDeserializer] Unsupported version: " << version << std::endl;
            return {};
        }

        // 读取根节点数量
        size_t count;
        ifs.read(reinterpret_cast<char*>(&count), sizeof(count));

        std::vector<std::shared_ptr<ProfileNode>> roots;
        for (size_t i = 0; i < count; ++i) {
            auto node = readNode(ifs);
            if (node) {
                roots.push_back(node);
            }
        }

        std::cout << "[BinaryDeserializer] Successfully loaded " << roots.size()
                  << " root node(s) from " << filename << std::endl;
        return roots;
    } catch (const std::exception& e) {
        std::cerr << "[BinaryDeserializer] Exception: " << e.what() << std::endl;
        return {};
    }
}

std::shared_ptr<ProfileNode> BinaryDeserializer::readNode(std::ifstream& ifs) {
    // 读取名称
    size_t name_len;
    ifs.read(reinterpret_cast<char*>(&name_len), sizeof(name_len));
    std::string name(name_len, ' ');
    ifs.read(name.data(), name_len);

    // 创建节点（解析时不记录start_time）
    auto node = std::make_shared<ProfileNode>(name);

    // 读取耗时
    int64_t duration_us;
    ifs.read(reinterpret_cast<char*>(&duration_us), sizeof(duration_us));
    node->m_duration = std::chrono::microseconds(duration_us);

    // 读取子节点数量
    size_t child_count;
    ifs.read(reinterpret_cast<char*>(&child_count), sizeof(child_count));

    // 递归读取子节点
    for (size_t i = 0; i < child_count; ++i) {
        auto child = readNode(ifs);
        if (child) {
            child->m_parent = node;
            node->m_children.push_back(child);
        }
    }

    return node;
}

} // namespace MyProfiler
