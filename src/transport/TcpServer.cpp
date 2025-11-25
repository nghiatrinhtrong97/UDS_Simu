#include "TcpServer.h"
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif
#include <iostream>
#include <vector>

// Helper to make socket closing cross-platform
#ifdef _WIN32
    #define close_socket closesocket
#else
    #define close_socket close
#endif

TcpServer::TcpServer(UdsHandler& h) : uds(h), running(false) {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
    }
#endif
}

TcpServer::~TcpServer() {
#ifdef _WIN32
    WSACleanup();
#endif
}

void TcpServer::start() {
    running = true;
    std::thread(&TcpServer::serverLoop, this).detach();
}

void TcpServer::stop() {
    running = false;
    // Potentially need to join the thread or signal it to stop gracefully
}

void TcpServer::serverLoop() {
    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(13400);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    std::cout << "ECU TCP Server running on port 13400...\n";

    while (running) {
        SOCKET client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd == INVALID_SOCKET) {
            // Error handling for accept
            continue;
        }

        char buffer[1024];
        int len = recv(client_fd, buffer, sizeof(buffer), 0);

        if (len > 0) {
            std::vector<uint8_t> req(buffer, buffer + len);
            auto resp = uds.process(req);
            send(client_fd, reinterpret_cast<const char*>(resp.data()), (int)resp.size(), 0);
        }
        
        close_socket(client_fd);
    }

    close_socket(server_fd);
}
