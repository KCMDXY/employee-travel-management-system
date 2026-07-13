#include "security_utils.h"
#include <regex>
#include <map>
#include <algorithm>
#include <cstdlib>
#include <ctime>

std::string SecurityUtils::escapeSQL(const std::string& input) {
    std::string result = input;
    std::string::size_type pos = 0;
    while ((pos = result.find('\'', pos)) != std::string::npos) {
        result.replace(pos, 1, "''");
        pos += 2;
    }
    pos = 0;
    while ((pos = result.find('\\', pos)) != std::string::npos) {
        result.replace(pos, 1, "\\\\");
        pos += 2;
    }
    return result;
}

std::string SecurityUtils::escapeHTML(const std::string& input) {
    std::string result = input;
    std::map<char, std::string> replacements = {
        {'<', "&lt;"}, {'>', "&gt;"}, {'&', "&amp;"},
        {'"', "&quot;"}, {'\'', "&#39;"}
    };
    for (const auto& pair : replacements) {
        std::string::size_type pos = 0;
        while ((pos = result.find(pair.first, pos)) != std::string::npos) {
            result.replace(pos, 1, pair.second);
            pos += pair.second.size();
        }
    }
    return result;
}

bool SecurityUtils::validateEmail(const std::string& email) {
    if (email.empty()) return true;
    std::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return std::regex_match(email, pattern);
}

bool SecurityUtils::validatePhone(const std::string& phone) {
    if (phone.empty()) return true;
    std::regex pattern(R"(^1[3-9]\d{9}$)");
    return std::regex_match(phone, pattern);
}

bool SecurityUtils::validateIdCard(const std::string& idCard) {
    if (idCard.empty()) return true;
    std::regex pattern(R"(^\d{17}[\dXx]$)");
    return std::regex_match(idCard, pattern);
}

bool SecurityUtils::validateDate(const std::string& date) {
    std::regex pattern(R"(^\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12]\d|3[01])$)");
    return std::regex_match(date, pattern);
}

bool SecurityUtils::validateTime(const std::string& time) {
    std::regex pattern(R"(^([01]\d|2[0-3]):[0-5]\d$)");
    return std::regex_match(time, pattern);
}

bool SecurityUtils::validateDateTime(const std::string& datetime) {
    std::regex pattern(R"(^\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12]\d|3[01]) ([01]\d|2[0-3]):[0-5]\d(:[0-5]\d)?$)");
    return std::regex_match(datetime, pattern);
}

bool SecurityUtils::validateLength(const std::string& str, int minLen, int maxLen) {
    return str.length() >= minLen && str.length() <= maxLen;
}

bool SecurityUtils::isNumeric(const std::string& str) {
    return !str.empty() && str.find_first_not_of("0123456789") == std::string::npos;
}

bool SecurityUtils::isAlpha(const std::string& str) {
    return !str.empty() && str.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") == std::string::npos;
}

bool SecurityUtils::isAlphanumeric(const std::string& str) {
    return !str.empty() && str.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") == std::string::npos;
}

bool SecurityUtils::isValidTableName(const std::string& tableName) {
    std::vector<std::string> allowedTables = {"employee", "department", "business_trip", 
                                              "trip_application", "trip_notification"};
    return std::find(allowedTables.begin(), allowedTables.end(), tableName) != allowedTables.end();
}

bool SecurityUtils::isValidFieldName(const std::string& tableName, const std::string& fieldName) {
    std::map<std::string, std::vector<std::string>> allowedFields = {
        {"employee", {"emp_id", "emp_name", "emp_gender", "dept_id", "emp_position", 
                      "emp_id_card", "emp_salary_account", "emp_business_card", "emp_phone", "emp_email"}},
        {"department", {"dept_id", "dept_name", "dept_manager"}},
        {"business_trip", {"trip_id", "trip_location", "trip_start_time", "trip_end_time", 
                          "emp_id", "trip_description", "trip_status"}},
        {"trip_application", {"app_id", "emp_id", "app_location", "app_start_time", 
                              "app_end_time", "app_reason", "app_status"}},
        {"trip_notification", {"notif_id", "trip_id", "emp_id", "notif_content", "notif_status"}}
    };
    
    if (allowedFields.find(tableName) == allowedFields.end()) return false;
    auto& fields = allowedFields[tableName];
    return std::find(fields.begin(), fields.end(), fieldName) != fields.end();
}

std::string SecurityUtils::generateCSRFToken() {
    std::string token;
    const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(nullptr));
    for (int i = 0; i < 32; i++) {
        token += chars[rand() % chars.length()];
    }
    return token;
}

bool SecurityUtils::validateCSRFToken(const std::string& token) {
    if (token.length() != 32) return false;
    for (char c : token) {
        if (!isalnum(c)) return false;
    }
    return true;
}