#include "Service31.h"

/**********************************
 * 0x31 – Routine Control
 **********************************/

std::vector<uint8_t> Service31::execute(const std::vector<uint8_t>& req) {
    std::vector<uint8_t> response;

    if (req.size() < 3) {
        // Negative Response: Incorrect Message Length
        response.push_back(0x7F); // Negative response indicator
        response.push_back(0x31); // Service ID
        response.push_back(static_cast<uint8_t>(Nrc::IncorrectMessageLength));
        return response;
    }

    uint8_t subFunction = req[1];
    uint16_t routineId = (static_cast<uint16_t>(req[2]) << 8) | req[3];

    switch (subFunction) {
        case 0x01: // Start Routine
            // For simplicity, assume only routine ID 0x0001 is supported
            if (routineId == 0x0001) {
                // Positive Response
                response.push_back(0x71); // Positive response for 0x31 service
                response.push_back(subFunction);
                response.push_back(req[2]); // Echo Routine ID high byte
                response.push_back(req[3]); // Echo Routine ID low byte
            } else {
                // Negative Response: Request Out Of Range
                response.push_back(0x7F); // Negative response indicator
                response.push_back(0x31); // Service ID
                response.push_back(static_cast<uint8_t>(Nrc::RequestOutOfRange));
            }
            break;
        case 0x02: // Stop Routine
            // Positive Response
            response.push_back(0x71); // Positive response for 0x31 service
            response.push_back(subFunction);
            response.push_back(req[2]); // Echo Routine ID high byte
            response.push_back(req[3]); // Echo Routine ID low byte
            break;
        case 0x03: // Request Routine Results
            // Positive Response with dummy data
            response.push_back(0x71); // Positive response for 0x31 service
            response.push_back(subFunction);
            response.push_back(req[2]); // Echo Routine ID high byte
            response.push_back(req[3]); // Echo Routine ID low byte
            response.push_back(0x00); // Dummy result data byte 1
            response.push_back(0x64); // Dummy result data byte 2 (e.g., 100%)
            break;
        default:
            // Negative Response: Sub-function Not Supported
            response.push_back(0x7F); // Negative response indicator
            response.push_back(0x31); // Service ID
            response.push_back(static_cast<uint8_t>(Nrc::SubFunctionNotSupported));
            return response;
    }
    return response;
}