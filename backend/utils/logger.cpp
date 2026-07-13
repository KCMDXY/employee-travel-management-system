#include "logger.h"
#include <fstream>
#include <iostream>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#endif

Logger::Level Logger::currentLevel = Logger::LOG_INFO;

void Logger::log(Level level, const std::string& message) {
    if (level < currentLevel) return;
    
    static bool consoleInitialized = false;
    if (!consoleInitialized) {
        #ifdef _WIN32
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
        #endif
        consoleInitialized = true;
    }
    
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    char timeStr[20];
    std::strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localTime);
    
    std::string levelStr;
    switch (level) {
        case LOG_DEBUG: levelStr = "[DEBUG]"; break;
        case LOG_INFO: levelStr = "[INFO]"; break;
        case LOG_WARNING: levelStr = "[WARNING]"; break;
        case LOG_ERROR: levelStr = "[ERROR]"; break;
    }
    
    std::string logMessage = std::string(timeStr) + " " + levelStr + " " + message + "\n";
    
    std::cout << logMessage;
    
    std::ofstream file("server.log", std::ios::app);
    if (file.is_open()) {
        file << logMessage;
        file.close();
    }
}

void Logger::logInfo(const std::string& message) { log(LOG_INFO, message); }
void Logger::logWarning(const std::string& message) { log(LOG_WARNING, message); }
void Logger::logError(const std::string& message) { log(LOG_ERROR, message); }
void Logger::logDebug(const std::string& message) { log(LOG_DEBUG, message); }
void Logger::setLevel(Level level) { currentLevel = level; }