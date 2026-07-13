#ifndef SECURITY_UTILS_H
#define SECURITY_UTILS_H

#include <string>
#include <vector>

namespace SecurityUtils {
    std::string escapeSQL(const std::string& input);
    std::string escapeHTML(const std::string& input);
    
    bool validateEmail(const std::string& email);
    bool validatePhone(const std::string& phone);
    bool validateIdCard(const std::string& idCard);
    bool validateDate(const std::string& date);
    bool validateTime(const std::string& time);
    bool validateDateTime(const std::string& datetime);
    
    bool validateLength(const std::string& str, int minLen, int maxLen);
    bool isNumeric(const std::string& str);
    bool isAlpha(const std::string& str);
    bool isAlphanumeric(const std::string& str);
    
    bool isValidTableName(const std::string& tableName);
    bool isValidFieldName(const std::string& tableName, const std::string& fieldName);
    
    std::string generateCSRFToken();
    bool validateCSRFToken(const std::string& token);
}

#endif