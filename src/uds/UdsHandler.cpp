#include "UdsHandler.h"
#include "Definitions.h"

void UdsHandler::registerService(uint8_t sid, std::unique_ptr<UdsService> svc) {
    handlers[sid] = std::move(svc);
}

std::vector<uint8_t> UdsHandler::process(const std::vector<uint8_t>& req) {
    if (req.empty()) return {0x7F, 0x00, (uint8_t)Nrc::IncorrectMessageLength};

    uint8_t sid = req[0];

    auto it = handlers.find(sid);
    if (it == handlers.end()) {
        return {0x7F, sid, (uint8_t)Nrc::ServiceNotSupported};
    }

    return it->second->execute(req);
}
