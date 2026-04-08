#include "ProfilerStorage.h"
#include <iostream>

namespace MyProfiler {

bool ProfilerStorage::SaveToBinary(const std::string& filename, const std::shared_ptr<Node>& root) {
    if (!root) return false;

    std::ofstream ofs(filename, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
        return false;
    }

    // 1. 写入文件头 (Magic Number)，用于解析时校验文件类型
    const char magic[4] = {'P', 'R', 'O', 'F'};
    ofs.write(magic, 4);

    // 2. 写入版本号 (方便以后协议升级)
    uint32_t version = 1;
    ofs.write(reinterpret_cast<const char*>(&version), sizeof(version));

    // 3. 递归写入从根节点开始的子树
    // 注意：root 节点本身通常是虚拟的，我们记录它的 children 数量
    size_t count = root->children.size();
    ofs.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const auto& child : root->children) {
        WriteNode(ofs, child);
    }

    ofs.close();
    return true;
}

void ProfilerStorage::WriteNode(std::ofstream& ofs, const std::shared_ptr<Node>& node) {
    // 写入名称：长度 + 内容
    size_t name_len = node->name.size();
    ofs.write(reinterpret_cast<const char*>(&name_len), sizeof(name_len));
    ofs.write(node->name.data(), name_len);

    // 写入耗时
    int64_t duration = node->duration.count();
    ofs.write(reinterpret_cast<const char*>(&duration), sizeof(duration));

    // 写入子节点数量
    size_t child_count = node->children.size();
    ofs.write(reinterpret_cast<const char*>(&child_count), sizeof(child_count));

    // 递归
    for (const auto& child : node->children) {
        WriteNode(ofs, child);
    }
}

} // namespace MyProfiler