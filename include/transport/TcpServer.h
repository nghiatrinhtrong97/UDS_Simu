#pragma once
#include "UdsHandler.h"
#include <thread>

// --- Platform-specific networking includes and definitions ---
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    // Link with Ws2_32.lib automatically on MSVC
    #pragma comment(lib, "Ws2_32.lib")
#else // For Linux/macOS
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    // Define Windows-specific types for compatibility on non-Windows platforms
    using SOCKET = int;
    const int INVALID_SOCKET = -1;
    const int SOCKET_ERROR = -1;
    #define closesocket close
#endif
// --- End platform-specific section ---

class TcpServer {
public:
    TcpServer(UdsHandler& handler);
    ~TcpServer();
    void start();
    void stop();

private:
    void serverLoop();

    Uds_Handler& uds;
    std::thread server_thread;
    SOCKET server_fd = INVALID_SOCKET;
    bool running = false;
};
