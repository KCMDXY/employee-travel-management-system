#include "httplib.h"
#include <iostream>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

namespace httplib {

void Server::run_server(const std::string& host, int port) {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        return;
    }
    
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return;
    }
    
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    
    if (host == "0.0.0.0") {
        serverAddr.sin_addr.s_addr = INADDR_ANY;
    } else {
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);
    }
    
    result = bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    if (result == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return;
    }
    
    result = listen(serverSocket, 5);
    if (result == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return;
    }
    
    std::cout << "Server listening on " << host << ":" << port << std::endl;
    
    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
            continue;
        }
        
        char buffer[8192] = {0};
        int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead <= 0) {
            closesocket(clientSocket);
            continue;
        }
        
        std::string requestStr(buffer, bytesRead);
        
        Request req;
        Response res;
        
        std::istringstream iss(requestStr);
        std::string line;
        std::getline(iss, line);
        
        size_t methodEnd = line.find(' ');
        size_t pathEnd = line.find(' ', methodEnd + 1);
        
        if (methodEnd == std::string::npos || pathEnd == std::string::npos) {
            res.status = 400;
            res.body = "Bad Request";
            res.headers["Content-Type"] = "text/plain";
        } else {
            req.method = line.substr(0, methodEnd);
            std::string fullPath = line.substr(methodEnd + 1, pathEnd - methodEnd - 1);
            
            size_t queryPos = fullPath.find('?');
            if (queryPos != std::string::npos) {
                req.path = fullPath.substr(0, queryPos);
                std::string query = fullPath.substr(queryPos + 1);
                size_t pos = 0;
                while (pos < query.size()) {
                    size_t end = query.find('&', pos);
                    std::string pair = query.substr(pos, end - pos);
                    size_t eq = pair.find('=');
                    if (eq != std::string::npos) {
                        std::string key = pair.substr(0, eq);
                        std::string value = pair.substr(eq + 1);
                        for (size_t i = 0; i < value.size(); i++) {
                            if (value[i] == '+') value[i] = ' ';
                            else if (value[i] == '%' && i + 2 < value.size()) {
                                int val = 0;
                                std::istringstream iss(value.substr(i + 1, 2));
                                iss >> std::hex >> val;
                                value[i] = static_cast<char>(val);
                                value.erase(i + 1, 2);
                            }
                        }
                        req.params[key] = value;
                    }
                    pos = (end == std::string::npos) ? query.size() : end + 1;
                }
            } else {
                req.path = fullPath;
            }
            
            while (std::getline(iss, line)) {
                if (line == "" || line == "\r") break;
                size_t colonPos = line.find(':');
                if (colonPos != std::string::npos) {
                    std::string key = line.substr(0, colonPos);
                    std::string value = line.substr(colonPos + 2);
                    if (!value.empty() && value.back() == '\r') value.pop_back();
                    req.headers[key] = value;
                }
            }
            
            size_t bodyStart = requestStr.find("\r\n\r\n");
            if (bodyStart != std::string::npos) {
                req.body = requestStr.substr(bodyStart + 4);
            }
            
            std::string routeKey = req.method + " " + req.path;
            if (routes.find(routeKey) != routes.end()) {
                routes[routeKey](req, res);
            } else {
                res.status = 404;
                res.body = "Not Found";
                res.headers["Content-Type"] = "text/plain";
            }
        }
        
        std::string contentType = res.headers["Content-Type"];
        if (contentType.find("text/html") != std::string::npos) {
            contentType += "; charset=UTF-8";
        }
        
        std::string responseStr = "HTTP/1.1 " + std::to_string(res.status) + " OK\r\n";
        responseStr += "Content-Type: " + contentType + "\r\n";
        responseStr += "Content-Length: " + std::to_string(res.body.size()) + "\r\n";
        responseStr += "\r\n";
        responseStr += res.body;
        
        send(clientSocket, responseStr.c_str(), responseStr.size(), 0);
        closesocket(clientSocket);
    }
    
    closesocket(serverSocket);
    WSACleanup();
}

}
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

namespace httplib {

void Server::run_server(const std::string& host, int port) {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    
    if (host == "0.0.0.0") {
        serverAddr.sin_addr.s_addr = INADDR_ANY;
    } else {
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);
    }
    
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);
    
    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket < 0) continue;
        
        char buffer[8192] = {0};
        int bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1);
        if (bytesRead <= 0) {
            close(clientSocket);
            continue;
        }
        
        std::string requestStr(buffer, bytesRead);
        
        Request req;
        Response res;
        
        std::istringstream iss(requestStr);
        std::string line;
        std::getline(iss, line);
        
        size_t methodEnd = line.find(' ');
        size_t pathEnd = line.find(' ', methodEnd + 1);
        
        if (methodEnd == std::string::npos || pathEnd == std::string::npos) {
            res.status = 400;
            res.body = "Bad Request";
            res.headers["Content-Type"] = "text/plain";
        } else {
            req.method = line.substr(0, methodEnd);
            std::string fullPath = line.substr(methodEnd + 1, pathEnd - methodEnd - 1);
            
            size_t queryPos = fullPath.find('?');
            if (queryPos != std::string::npos) {
                req.path = fullPath.substr(0, queryPos);
                std::string query = fullPath.substr(queryPos + 1);
                size_t pos = 0;
                while (pos < query.size()) {
                    size_t end = query.find('&', pos);
                    std::string pair = query.substr(pos, end - pos);
                    size_t eq = pair.find('=');
                    if (eq != std::string::npos) {
                        std::string key = pair.substr(0, eq);
                        std::string value = pair.substr(eq + 1);
                        for (size_t i = 0; i < value.size(); i++) {
                            if (value[i] == '+') value[i] = ' ';
                            else if (value[i] == '%' && i + 2 < value.size()) {
                                int val = 0;
                                std::istringstream iss(value.substr(i + 1, 2));
                                iss >> std::hex >> val;
                                value[i] = static_cast<char>(val);
                                value.erase(i + 1, 2);
                            }
                        }
                        req.params[key] = value;
                    }
                    pos = (end == std::string::npos) ? query.size() : end + 1;
                }
            } else {
                req.path = fullPath;
            }
            
            while (std::getline(iss, line)) {
                if (line == "" || line == "\r") break;
                size_t colonPos = line.find(':');
                if (colonPos != std::string::npos) {
                    std::string key = line.substr(0, colonPos);
                    std::string value = line.substr(colonPos + 2);
                    if (!value.empty() && value.back() == '\r') value.pop_back();
                    req.headers[key] = value;
                }
            }
            
            size_t bodyStart = requestStr.find("\r\n\r\n");
            if (bodyStart != std::string::npos) {
                req.body = requestStr.substr(bodyStart + 4);
            }
            
            std::string routeKey = req.method + " " + req.path;
            if (routes.find(routeKey) != routes.end()) {
                routes[routeKey](req, res);
            } else {
                res.status = 404;
                res.body = "Not Found";
                res.headers["Content-Type"] = "text/plain";
            }
        }
        
        std::string contentType = res.headers["Content-Type"];
        if (contentType.find("text/html") != std::string::npos) {
            contentType += "; charset=UTF-8";
        }
        
        std::string responseStr = "HTTP/1.1 " + std::to_string(res.status) + " OK\r\n";
        responseStr += "Content-Type: " + contentType + "\r\n";
        responseStr += "Content-Length: " + std::to_string(res.body.size()) + "\r\n";
        responseStr += "\r\n";
        responseStr += res.body;
        
        write(clientSocket, responseStr.c_str(), responseStr.size());
        close(clientSocket);
    }
    
    close(serverSocket);
}

}
#endif
