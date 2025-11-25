#include "MockECU.h"
#include "UdsHandler.h"
#include "ConcreteServices.h"
#include "TcpServer.h"

int main() {
    DiagnosticSession session = DiagnosticSession::Default;
    SecurityLevel security = SecurityLevel::Locked;

    MockECU ecu;
    ecu.start();

    UdsHandler handler;
    handler.registerService(0x10, std::make_unique<Service10>(session));
    handler.registerService(0x27, std::make_unique<Service27>(security));
    handler.registerService(0x22, std::make_unique<Service22>(ecu, session, security));
    handler.registerService(0x19, std::make_unique<Service19>(ecu));
    handler.registerService(0x14, std::make_unique<Service14>(ecu));
    handler.registerService(0x31, std::make_unique<Service31>(ecu));

    TcpServer server(handler);
    server.start();

    while(true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
