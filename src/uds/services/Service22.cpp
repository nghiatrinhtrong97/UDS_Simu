#include "Service22.h"

/**********************************
 * 0x22 – Read Data By Identifier
 **********************************/
std::vector<uint8_t> Service22::execute(const std::vector<uint8_t>& req) {
    std::vector<uint8_t> response;

    // Read data from the ECU
    if (req.size() < 3) {
        // Negative Response: Incorrect Message Length
        response.push_back(0x7F); // Negative response indicator
        response.push_back(0x22); // Service ID
        response.push_back(static_cast<uint8_t>(Nrc::IncorrectMessageLength));
        return response;
    }

    uint16_t dataId = (static_cast<uint16_t>(req[1]) << 8) | req[2];
    switch (dataId) {
        case 0xF190: { // Example: Battery Temperature - Publicly available
            float temp = ecu.getTemp();
            response.push_back(0x62); // Positive response for 0x22 service
            response.push_back(req[1]); // Echo Data ID high byte
            response.push_back(req[2]); // Echo Data ID low byte
            int16_t tempInt = static_cast<int16_t>(temp * 100); // Scale temperature
            response.push_back(static_cast<uint8_t>((tempInt >> 8) & 0xFF));
            response.push_back(static_cast<uint8_t>(tempInt & 0xFF));
            break;
        }
        case 0xF191: { // Example: Battery Voltage - Requires Extended Session
            if (session != DiagnosticSession::Extended) {
                response.push_back(0x7F); // Negative response indicator
                response.push_back(0x22); // Service ID
                response.push_back(static_cast<uint8_t>(Nrc::ServiceNotSupportedInActiveSession));
                return response;
            }
            // Security check could be added here as well
            // if (security != SecurityLevel::Level1) { ... }

            float voltage = ecu.getVoltage();
            response.push_back(0x62); // Positive response for 0x22 service
            response.push_back(req[1]); // Echo Data ID high byte
            response.push_back(req[2]); // Echo Data ID low byte
            uint16_t voltageInt = static_cast<uint16_t>(voltage * 10); // Scale voltage
            response.push_back(static_cast<uint8_t>((voltageInt >> 8) & 0xFF));
            response.push_back(static_cast<uint8_t>(voltageInt & 0xFF));
            break;
        }
        default:
            // Negative Response: Request Out Of Range
            response.push_back(0x7F); // Negative response indicator
            response.push_back(0x22); // Service ID
            response.push_back(static_cast<uint8_t>(Nrc::RequestOutOfRange));
            return response;
    }
    return response;
}