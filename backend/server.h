#ifndef SERVER_H
#define SERVER_H

#include "httplib.h"
#include "database.h"
#include <string>

extern Database db;

void setup_routes(httplib::Server& server);

std::string read_file(const std::string& path);
std::string url_decode(const std::string& str);
std::map<std::string, std::string> parse_form_data(const std::string& data);
std::string get_footer();

#endif
