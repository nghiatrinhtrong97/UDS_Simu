#pragma once
#include <map>
#include <memory>
#include "UdsInterfaces.h"

class UdsHandler {
public:
    void registerService(uint8_t sid, std::unique_ptr<UdsService> svc);
    std::vector<uint8_t> process(const std::vector<uint8_t>& req);

private:
    std::map<uint8_t, std::unique_ptr<UdsService>> handlers;
};
