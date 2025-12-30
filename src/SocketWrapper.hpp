#pragma once

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    using SocketType = SOCKET;
#else // untested, but if my memory is working peoprly, it should be fine ???? idunno
    #include <sys/types.h> // tim sweeny.. please... fortnite for linux so i can switch...
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <arpa/inet.h>
    using SocketType = int;
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
#endif

#include <iostream>

class SocketInit {
public:
    SocketInit() {
        #ifdef _WIN32
            WSADATA wsaData;
            if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
                std::cerr << "WSAStartup failed\n";
                exit(EXIT_FAILURE);
            }
        #endif
    }
    ~SocketInit() {
        #ifdef _WIN32
            WSACleanup();
        #endif
    }
};

inline void closeSocket(SocketType s) {
    #ifdef _WIN32
        closesocket(s);
    #else
        close(s);
    #endif
}
