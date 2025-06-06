/*
** EPITECH PROJECT, 2025
** jetpack
** File description:
** logger
*/

#pragma once

#include <map>
#include <string>

class Logger {
   public:
    enum class LogLevel {
        ERR = 0,
        PRODUCTION = 1,
        INFOS = 2,
        DEBUG = 3,
    };

    static void log(LogLevel level, std::string message);

   private:
    static std::string getEnumNames(Logger::LogLevel level) {
        std::map<Logger::LogLevel, std::string> tmp = {
            {Logger::LogLevel::PRODUCTION, "PRODUCTION"},
            {Logger::LogLevel::INFOS, "INFOS"},
            {Logger::LogLevel::DEBUG, "DEBUG"},
            {Logger::LogLevel::ERR, "ERROR"},
        };
        return tmp.at(level);
    }
    static std::string getEnumColors(Logger::LogLevel level) {
        std::map<Logger::LogLevel, std::string> tmp = {
            {Logger::LogLevel::PRODUCTION, "\033[32m"},
            {Logger::LogLevel::INFOS, "\033[36m"},
            {Logger::LogLevel::DEBUG, "\033[33m"},
            {Logger::LogLevel::ERR, "\033[31m"},
        };
        return tmp.at(level);
    }
};

extern Logger::LogLevel logLevel;
