#pragma once
#include "UdsInterfaces.h"
#include "MockECU.h"
#include "Definitions.h"
#include <vector>
#include <memory>

class Service22 : public UdsService {
private:
    MockECU& ecu;
    DiagnosticSession& session;
    SecurityLevel& security;
public:
    Service22(MockECU& e, DiagnosticSession& s, SecurityLevel& sec) : ecu(e), session(s), security(sec) {}
    std::vector<uint8_t> execute(const std::vector<uint8_t>& req) override;
};