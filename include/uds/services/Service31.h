#pragma once
#include "UdsInterfaces.h"
#include "MockECU.h"
#include "Definitions.h"
#include <vector>
#include <memory>

/**********************************
 * 0x31 – Routine Control
 **********************************/
class Service31 : public UdsService {
private:
    MockECU& ecu;
public:
    Service31(MockECU& e) : ecu(e) {}
    std::vector<uint8_t> execute(const std::vector<uint8_t>& req) override;
};