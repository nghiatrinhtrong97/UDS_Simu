// #pragma once
// #include <vector>
// #include <stdint.h>

// struct UdsRequest
// {
//     uint8_t sid;
//     uint8_t subFunction;
//     std::vector<uint8_t> payload;
// };

// struct UdsResponse
// {
//     bool isNegative = false;
//     uint8_t code = 0;
//     std::vector<uint8_t> data;
// };

// class IUdsService
// {
// public:
//     virtual ~IUdsService() = default;
//     virtual UdsResponse Handle(const UdsRequest& req) = 0;
// };



#pragma once
#include <vector>
#include <cstdint>

class UdsService {
public:
    virtual ~UdsService() = default;

    // Each service handles the payload and returns response bytes
    virtual std::vector<uint8_t> execute(const std::vector<uint8_t>& request) = 0;
};

