#include "database.h"
#include <iostream>
#include <thread>
#include <chrono>

Database::Database() : conn(nullptr), port(3306) {
    mysql_library_init(0, nullptr, nullptr);
}

Database::~Database() {
    disconnect();
    mysql_library_end();
}

bool Database::connect(const std::string& host_, const std::string& user_,
                       const std::string& password_, const std::string& dbname_,
                       unsigned int port_) {
    this->host = host_;
    this->user = user_;
    this->password = password_;
    this->dbname = dbname_;
    this->port = port_;
    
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

bool Database::isConnected() {
    return conn != nullptr && mysql_ping(conn) == 0;
}

bool Database::reconnect() {
    disconnect();
    return connect(host, user, password, dbname, port);
}

void Database::setTimeout(int seconds) {
    if (conn) {
        unsigned int timeout = seconds;
        mysql_options(conn, MYSQL_OPT_READ_TIMEOUT, &timeout);
        mysql_options(conn, MYSQL_OPT_WRITE_TIMEOUT, &timeout);
    }
}

bool Database::executeWithRetry(const std::string& sql, int maxRetries) {
    for (int i = 0; i < maxRetries; i++) {
        if (!isConnected()) {
            if (!reconnect()) {
                lastError = "Database reconnect failed";
                return false;
            }
        }
        if (execute(sql)) return true;
        lastError = mysql_error(conn);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return false;
}

Database db;
