
#include "Logger.hpp"

#include <iostream>

Logger::LogLevel logLevel;

void Logger::log(LogLevel level, std::string message) {
    if (level > logLevel) {
        return;
    }
    std::cout << getEnumColors(level) << "Logger: " << getEnumNames(level)
              << ": " << "\033[0m" << message << std::endl;
}
