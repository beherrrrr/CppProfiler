#pragma once

#include <fstream>
#include <string>
#include <stdexcept>

namespace MyProfiler {

/**
 * FileHandle - RAII文件操作封装
 * 确保文件在对象生命周期结束时自动关闭
 */
class FileHandle {
public:
    /**
     * 以二进制读模式打开文件
     */
    static FileHandle openBinaryRead(const std::string& filename) {
        return FileHandle(filename, std::ios::binary | std::ios::in);
    }

    /**
     * 以二进制写模式打开文件
     */
    static FileHandle openBinaryWrite(const std::string& filename) {
        return FileHandle(filename, std::ios::binary | std::ios::out | std::ios::trunc);
    }

    /**
     * 以文本写模式打开文件
     */
    static FileHandle openTextWrite(const std::string& filename) {
        return FileHandle(filename, std::ios::out | std::ios::trunc);
    }

    // 禁用复制
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    // 允许移动
    FileHandle(FileHandle&& other) noexcept
        : m_file(std::move(other.m_file)), m_filename(std::move(other.m_filename)) {}

    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            m_file = std::move(other.m_file);
            m_filename = std::move(other.m_filename);
        }
        return *this;
    }

    /**
     * 析构函数自动关闭文件
     */
    ~FileHandle() {
        if (m_file.is_open()) {
            m_file.close();
        }
    }

    /**
     * 获取文件流引用
     */
    std::fstream& getStream() { return m_file; }

    /**
     * 检查文件是否打开成功
     */
    bool isOpen() const { return m_file.is_open(); }

    /**
     * 获取文件名
     */
    const std::string& getFilename() const { return m_filename; }

    /**
     * 手动关闭文件
     */
    void close() {
        if (m_file.is_open()) {
            m_file.close();
        }
    }

private:
    explicit FileHandle(const std::string& filename, std::ios::openmode mode)
        : m_filename(filename) {
        m_file.open(filename, mode);
        if (!m_file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }
    }

    std::fstream m_file;
    std::string m_filename;
};

} // namespace MyProfiler
