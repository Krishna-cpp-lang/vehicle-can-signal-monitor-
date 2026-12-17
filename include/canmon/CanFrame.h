
#pragma once

#include <array>
#include <cstdint>
#include <string>

namespace canmon
{
    // Represents one received classic CAN frame.
    struct CanFrame
    {
        double timestamp{};
        std::uint32_t id{};
        std::string interfaceName;
        std::uint8_t dlc{};
        std::array<std::uint8_t, 8> data{};
    };
}
