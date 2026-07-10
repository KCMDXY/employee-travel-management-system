#ifndef SERVER_H
#define SERVER_H

#include "httplib.h"
#include "database.h"
#include <string>
#include <map>

/* ======================== 全局共享声明 ======================== */

extern Database db;

/* 路由注册入口 */
void setup_routes(httplib::Server& server);

/* 工具函数：读取文件、URL解码、表单解析 */
std::string read_file(const std::string& path);
std::string url_decode(const std::string& str);
std::map<std::string, std::string> parse_form_data(const std::string& data);

#endif
