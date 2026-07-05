#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>
#include <string>
#include <vector>
#include <map>

class Database {
public:
    Database();
    ~Database();

    bool connect(const std::string& host, const std::string& user, 
                 const std::string& password, const std::string& dbname,
                 unsigned int port = 3306);
    void disconnect();
    
    MYSQL_RES* query(const std::string& sql);
    bool execute(const std::string& sql);
    std::vector<std::map<std::string, std::string>> queryResult(const std::string& sql);
    
    std::string getLastError();
    unsigned long long getInsertId();
    
private:
    MYSQL* conn;
    std::string lastError;
};

extern Database db;

#endif
