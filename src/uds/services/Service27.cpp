#include "Service27.h"

/**********************************
 * 0x27 – Security Access
 **********************************/

std::vector<uint8_t> Service27::execute(const std::vector<uint8_t>& req) {
    std::vector<uint8_t> response;

    if (req.size() < 2) {
        // Negative Response: Incorrect Message Length
        response.push_back(0x7F); // Negative response indicator
        response.push_back(0x27); // Service ID
        response.push_back(static_cast<uint8_t>(Nrc::IncorrectMessageLength));
        return response;
    }

    uint8_t subFunction = req[1];

    switch (subFunction) {
        case 0x01: // Request Seed
            // For simplicity, we return a fixed seed
            response.push_back(0x67); // Positive response for 0x27 service
            response.push_back(0x01); // Sub-function: Request Seed
            response.push_back(0x12); // Seed byte 1
            response.push_back(0x34); // Seed byte 2
            break;
        case 0x02: // Send Key
            if (req.size() < 4) {
                // Negative Response: Incorrect Message Length
                response.push_back(0x7F); // Negative response indicator
                response.push_back(0x27); // Service ID
                response.push_back(static_cast<uint8_t>(Nrc::IncorrectMessageLength));
                return response;
            }
            {
                uint16_t key = (static_cast<uint16_t>(req[2]) << 8) | req[3];
                if (key == 0x1234) { // Expected key for simplicity
                    securityLevel = SecurityLevel::Unlocked;
                    response.push_back(0x67); // Positive response for 0x27 service
                    response.push_back(0x02); // Sub-function: Send Key
                } else {
                    // Negative Response: Security Access Denied
                    response.push_back(0x7F); // Negative response indicator
                    response.push_back(0x27); // Service ID
                    response.push_back(static_cast<uint8_t>(Nrc::SecurityAccessDenied));
                }
            }
            break;
        default:
            // Negative Response: Sub-function Not Supported
            response.push_back(0x7F); // Negative response indicator
            response.push_back(0x27); // Service ID
            response.push_back(static_cast<uint8_t>(Nrc::SubFunctionNotSupported));
            return response;
    }
    return response;
}