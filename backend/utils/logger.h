#ifndef LOGGER_H
#define LOGGER_H

#include <string>

#ifdef ERROR
#undef ERROR
#endif

class Logger {
public:
    enum Level { LOG_DEBUG, LOG_INFO, LOG_WARNING, LOG_ERROR };
    
    static void log(Level level, const std::string& message);
    static void logInfo(const std::string& message);
    static void logWarning(const std::string& message);
    static void logError(const std::string& message);
    static void logDebug(const std::string& message);
    static void setLevel(Level level);
private:
    static Level currentLevel;
};

#endif