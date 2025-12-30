#pragma once
#include "SocketWrapper.hpp"
#include <string>
#include <thread>
#include <sstream>
#include <fstream>
#include <vector>

struct HtRule {
    std::string type;
    std::string from;
    std::string to;
};

class HttpServer {
public:
    std::vector<HtRule> loadHtConfig(const std::string& dir);
    HttpServer(int port, const std::string& root = "./www") : port(port), rootDir(root) {}
    void start();

private:
    int port;
    std::string rootDir;

    void handleClient(SocketType clientSocket);
    std::string buildResponse(const std::string& content, const std::string& contentType = "text/html", int statusCode = 200);
    std::string getMimeType(const std::string& path);
    std::string readFile(const std::string& path);

    inline static const std::vector<std::string> defaultExtensions = { ".html", ".htm" };
};
