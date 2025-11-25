#pragma once
#include "UdsInterfaces.h"
#include "MockECU.h"
#include "Definitions.h"
#include <vector>
#include <memory>

/**********************************
 * 0x14 – Clear DTC
 **********************************/
class Service14 : public UdsService {
private:
    MockECU& ecu;
public:
    Service14(MockECU& e) : ecu(e) {}
    std::vector<uint8_t> execute(const std::vector<uint8_t>& req) override;
};