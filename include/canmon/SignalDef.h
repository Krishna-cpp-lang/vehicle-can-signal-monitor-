
#pragma once

#include <cstdint>
#include <string>

namespace canmon
{
    enum class ByteOrder
    {
        Intel,
        Motorola
    };

    struct SignalDef
    {
        std::string name;
        std::uint32_t canId{};
        std::uint8_t startBit{};
        std::uint8_t bitLength{};

        ByteOrder byteOrder{ByteOrder::Intel};

        bool isSigned{};

        double scale{1.0};
        double offset{};

        std::string unit;

        double min{};
        double max{};

        std::uint32_t timeoutMs{500};
    };
}
