#include "output/ConsoleLogger.h"
#include <iostream>
#include <iomanip>

namespace MyProfiler {

ConsoleLogger::ConsoleLogger(bool use_color)
    : m_use_color(use_color) {}

void ConsoleLogger::logLine(const std::string& content) {
    std::cout << content << std::endl;
}

void ConsoleLogger::logFormatted(const std::string& prefix,
                                const std::string& node_name,
                                const std::string& metrics) {
    std::cout << prefix << node_name << " [" << metrics << "]" << RESET_COLOR << std::endl;
}

void ConsoleLogger::beginOutput() {
    if (m_use_color) {
        std::cout << BLUE_COLOR;
    }
    std::cout << "\n=== Performance Analysis Tree ===" << std::endl;
}

void ConsoleLogger::endOutput() {
    if (m_use_color) {
        std::cout << RESET_COLOR;
    }
}

} // namespace MyProfiler
