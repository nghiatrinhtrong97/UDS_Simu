#pragma once
#include "UdsHandler.h"
#include <thread>

class TcpServer {
public:
    TcpServer(UdsHandler& handler);
    ~TcpServer();
    void start();
    void stop();

private:
    void serverLoop();

    bool running = false;
    UdsHandler& uds;
};
