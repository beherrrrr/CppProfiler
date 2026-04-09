#include "serialization/BinarySerializer.h"
#include "core/ProfileNode.h"
#include <iostream>

namespace MyProfiler {

bool BinarySerializer::save(const std::string& filename,
                           const std::shared_ptr<ProfileNode>& root) {
    if (!root) {
        std::cerr << "[BinarySerializer] Root node is null!" << std::endl;
        return false;
    }

    std::ofstream ofs(filename, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
        std::cerr << "[BinarySerializer] Failed to open file: " << filename << std::endl;
        return false;
    }

    try {
        // 写入Magic Number
        ofs.write(MAGIC_NUMBER, 4);

        // 写入版本号
        ofs.write(reinterpret_cast<const char*>(&VERSION), sizeof(VERSION));

        // 写入根节点的子节点数量
        size_t child_count = root->m_children.size();
        ofs.write(reinterpret_cast<const char*>(&child_count), sizeof(child_count));

        // 递归写入子节点
        for (const auto& child : root->m_children) {
            writeNode(ofs, child);
        }

        ofs.close();
        std::cout << "[BinarySerializer] Successfully exported to " << filename << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[BinarySerializer] Exception: " << e.what() << std::endl;
        return false;
    }
}

void BinarySerializer::writeNode(std::ofstream& ofs, const std::shared_ptr<ProfileNode>& node) {
    if (!node) return;

    // 写入名称（长度 + 内容）
    size_t name_len = node->m_name.size();
    ofs.write(reinterpret_cast<const char*>(&name_len), sizeof(name_len));
    ofs.write(node->m_name.data(), name_len);

    // 写入耗时（微秒）
    int64_t duration_us = node->m_duration.count();
    ofs.write(reinterpret_cast<const char*>(&duration_us), sizeof(duration_us));

    // 写入子节点数量
    size_t child_count = node->m_children.size();
    ofs.write(reinterpret_cast<const char*>(&child_count), sizeof(child_count));

    // 递归写入子节点
    for (const auto& child : node->m_children) {
        writeNode(ofs, child);
    }
}

} // namespace MyProfiler
