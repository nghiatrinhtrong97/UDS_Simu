#include "Service10.h"
/**********************************
 * 0x10 – Diagnostic Session
 **********************************/

std::vector<uint8_t> Service10::execute(const std::vector<uint8_t>& req) {
    std::vector<uint8_t> response;

    if (req.size() < 2) {
        // Negative Response: Incorrect Message Length
        response.push_back(0x7F); // Negative response indicator
        response.push_back(0x10); // Service ID
        response.push_back(static_cast<uint8_t>(Nrc::IncorrectMessageLength));
        return response;
    }

    uint8_t subFunction = req[1];

    switch (subFunction) {
        case 0x01: // Default Session
            session = DiagnosticSession::Default;
            break;
        case 0x02: // Programming Session
            session = DiagnosticSession::Programming;
            break;
        case 0x03: // Extended Session
            session = DiagnosticSession::Extended;
            break;
        default:
            // Negative Response: Sub-function Not Supported
            response.push_back(0x7F); // Negative response indicator
            response.push_back(0x10); // Service ID
            response.push_back(static_cast<uint8_t>(Nrc::SubFunctionNotSupported));
            return response;
    }

    // Positive Response
    response.push_back(0x50); // Positive response for 0x10 service
    response.push_back(subFunction);
    return response;
}