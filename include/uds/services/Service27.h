#pragma once
#include "UdsInterfaces.h"
#include "MockECU.h"
#include "Definitions.h"
#include <vector>
#include <memory>

/**********************************
 * 0x27 – Security Access
 **********************************/
class Service27 : public UdsService {
private:
    SecurityLevel& securityLevel;
    uint32_t seed = 0x456789AB;
public:
    Service27(SecurityLevel& ref) : securityLevel(ref) {}
    std::vector<uint8_t> execute(const std::vector<uint8_t>& req) override;
};