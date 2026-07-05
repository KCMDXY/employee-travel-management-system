#include "database.h"
#include <iostream>

Database::Database() : conn(nullptr) {
    mysql_library_init(0, nullptr, nullptr);
}

Database::~Database() {
    disconnect();
    mysql_library_end();
}

bool Database::connect(const std::string& host, const std::string& user,
                       const std::string& password, const std::string& dbname,
                       unsigned int port) {
    conn = mysql_init(nullptr);
    if (!conn) {
        lastError = "mysql_init failed";
        return false;
    }
    
    mysql_options(conn, MYSQL_SET_CHARSET_NAME, "utf8mb4");
    
    if (!mysql_real_connect(conn, host.c_str(), user.c_str(), 
                           password.c_str(), dbname.c_str(), port, nullptr, 0)) {
        lastError = mysql_error(conn);
        mysql_close(conn);
        conn = nullptr;
        return false;
    }
    
    return true;
}

void Database::disconnect() {
    if (conn) {
        mysql_close(conn);
        conn = nullptr;
    }
}

MYSQL_RES* Database::query(const std::string& sql) {
    if (!conn) {
        lastError = "Not connected to database";
        return nullptr;
    }
    
    if (mysql_query(conn, sql.c_str()) != 0) {
        lastError = mysql_error(conn);
        return nullptr;
    }
    
    return mysql_store_result(conn);
}

bool Database::execute(const std::string& sql) {
    if (!conn) {
        lastError = "Not connected to database";
        return false;
    }
    
    if (mysql_query(conn, sql.c_str()) != 0) {
        lastError = mysql_error(conn);
        return false;
    }
    
    return true;
}

std::vector<std::map<std::string, std::string>> Database::queryResult(const std::string& sql) {
    std::vector<std::map<std::string, std::string>> result;
    MYSQL_RES* res = query(sql);
    
    if (!res) {
        return result;
    }
    
    MYSQL_FIELD* fields = mysql_fetch_fields(res);
    int numFields = mysql_num_fields(res);
    
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != nullptr) {
        std::map<std::string, std::string> rowMap;
        for (int i = 0; i < numFields; i++) {
            rowMap[fields[i].name] = row[i] ? row[i] : "";
        }
        result.push_back(rowMap);
    }
    
    mysql_free_result(res);
    return result;
}

std::string Database::getLastError() {
    return lastError;
}

unsigned long long Database::getInsertId() {
    if (!conn) {
        return 0;
    }
    return mysql_insert_id(conn);
}

Database db;
