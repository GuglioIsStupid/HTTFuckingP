#include "HTTP.hpp"

#include <iostream>

#define DEFAULT_PORT 8080

int main(int argc, char* argv[]) {
    /* HttpServer server(8080); */
    int port = DEFAULT_PORT;
    if (argc >= 2) {
        port = std::stoi(argv[1]);
    } else {
        std::cout << "Port wasn't specified you dumbo!!!!!! Using " << DEFAULT_PORT << " instead." << std::endl;
    }
    HttpServer server(port);
    server.start();
    return 0;
}
