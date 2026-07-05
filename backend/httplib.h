#ifndef HTTPLIB_H
#define HTTPLIB_H

#include <map>
#include <string>
#include <functional>
#include <vector>
#include <sstream>
#include <iostream>

namespace httplib {

struct Request {
    std::string method;
    std::string path;
    std::map<std::string, std::string> params;
    std::map<std::string, std::string> headers;
    std::string body;
};

struct Response {
    int status = 200;
    std::string body;
    std::map<std::string, std::string> headers;
    
    void set_content(const std::string& content, const std::string& content_type) {
        body = content;
        headers["Content-Type"] = content_type;
    }
};

using Handler = std::function<void(const Request&, Response&)>;

class Server {
public:
    Server() {}
    
    void Get(const std::string& path, Handler handler) {
        routes["GET " + path] = handler;
    }
    
    void Post(const std::string& path, Handler handler) {
        routes["POST " + path] = handler;
    }
    
    void start(const std::string& host, int port) {
        std::cout << "Server running on " << host << ":" << port << std::endl;
        run_server(host, port);
    }
    
private:
    std::map<std::string, Handler> routes;
    
    void run_server(const std::string& host, int port);
};

}

#endif
