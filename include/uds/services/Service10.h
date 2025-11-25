#pragma once
#include "UdsInterfaces.h"
#include "MockECU.h"
#include "Definitions.h"
#include <vector>
#include <memory>

/**********************************
 * 0x10 – Diagnostic Session
 **********************************/
class Service10 : public UdsService {
private:
    DiagnosticSession& session;
public:
    Service10(DiagnosticSession& ref) : session(ref) {}
    std::vector<uint8_t> execute(const std::vector<uint8_t>& req) override;
};
