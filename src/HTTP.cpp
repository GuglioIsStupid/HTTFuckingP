#include "HTTP.hpp"

#include <filesystem>

std::vector<HtRule> HttpServer::loadHtConfig(const std::string& dir) {
    std::vector<HtRule> rules;
    std::ifstream file(dir + "/.htconfig");
    if (!file.is_open()) return rules;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string type, from, to;
        iss >> type >> from;
        if (type == "redirect") iss >> to;

        rules.push_back({type, from, to});
    }

    return rules;
}

void HttpServer::start() {
    SocketInit init;

    SocketType serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        return;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed\n";
        closeSocket(serverSocket);
        return;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed\n";
        closeSocket(serverSocket);
        return;
    }

    std::cout << "HTTP server running on port " << port << std::endl;

    while (true) {
        SocketType clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Accept failed\n";
            continue;
        }
        std::thread(&HttpServer::handleClient, this, clientSocket).detach();
    }

    closeSocket(serverSocket);
}

void HttpServer::handleClient(SocketType clientSocket) { // i could probably make this better? 
    char buffer[8192] = {0};                            // i dont want to put in the time right now though its literally 7am and i havent slept 😭😭
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesRead <= 0) {
        closeSocket(clientSocket);
        return;
    }

    std::string request(buffer, bytesRead);
    std::cout << "Request:\n" << request << std::endl;

    std::string method, path;
    std::istringstream reqStream(request);
    reqStream >> method >> path;

    if (method != "GET") {
        std::string resp = buildResponse("<h1>405 Method Not Allowed</h1>", "text/html", 405);
        send(clientSocket, resp.c_str(), (int)resp.size(), 0);
        closeSocket(clientSocket);
        return;
    }

    if (path == "/") path = "/index";

    std::filesystem::path filePath = std::filesystem::path(rootDir) / std::filesystem::path(path).relative_path();

    if (!std::filesystem::exists(filePath)) {
        for (auto& ext : defaultExtensions) {
            std::filesystem::path trial = filePath;
            trial += ext;
            if (std::filesystem::exists(trial) && std::filesystem::is_regular_file(trial)) {
                filePath = trial;
                break;
            }
        }
    }

    std::filesystem::path dirPath = filePath.parent_path();

    auto rules = loadHtConfig(dirPath.string());

    for (auto& rule : rules) {
        if (rule.type == "redirect" && path == rule.from) {
            std::string resp = "HTTP/1.1 301 Moved Permanently\r\nLocation: " + rule.to + "\r\n\r\n";
            send(clientSocket, resp.c_str(), (int)resp.size(), 0);
            closeSocket(clientSocket);
            return;
        } else if (rule.type == "deny" && path == rule.from) {
            std::string resp = buildResponse("<h1>403 Forbidden</h1>", "text/html", 403);
            send(clientSocket, resp.c_str(), (int)resp.size(), 0);
            closeSocket(clientSocket);
            return;
        }
    }

    if (!std::filesystem::exists(filePath) || !std::filesystem::is_regular_file(filePath)) {
        std::string resp = buildResponse("<h1>404 Not Found</h1>", "text/html", 404);
        send(clientSocket, resp.c_str(), (int)resp.size(), 0);
        closeSocket(clientSocket);
        return;
    }

    std::string content = readFile(filePath.string());

    std::string response = buildResponse(content, getMimeType(filePath.string()));
    send(clientSocket, response.c_str(), (int)response.size(), 0);
    closeSocket(clientSocket);
}

std::string HttpServer::buildResponse(const std::string& content, const std::string& contentType, int statusCode) {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << statusCode << " "
        << (statusCode == 200 ? "OK" : (statusCode == 404 ? "Not Found" : "Error")) << "\r\n"
        << "Content-Type: " << contentType << "\r\n"
        << "Content-Length: " << content.size() << "\r\n"
        << "Connection: close\r\n"
        << "\r\n"
        << content;
    return oss.str();
}

std::string HttpServer::getMimeType(const std::string& path) {
    if (path.ends_with(".html")) return "text/html";
    if (path.ends_with(".css")) return "text/css";
    if (path.ends_with(".js")) return "application/javascript";
    if (path.ends_with(".png")) return "image/png";
    if (path.ends_with(".jpg") || path.ends_with(".jpeg")) return "image/jpeg";
    if (path.ends_with(".gif")) return "image/gif";
    return "text/plain";
}

std::string HttpServer::readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) return "";

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
