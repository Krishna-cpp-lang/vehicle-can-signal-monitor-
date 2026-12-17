
#pragma once

#include <vector>
#include <string>
#include <unordered_map>

#include "canmon/CanFrame.h"
#include "canmon/SignalDef.h"

namespace canmon
{
    // Represents a decoded physical signal value.
    struct DecodedSignal
    {
        std::string name;
        double value{};
        std::string unit;
        double timestamp{};
    };

    // Converts raw CAN payloads into physical signals.
    class Decoder
    {
    public:
        explicit Decoder(
            const std::vector<SignalDef>& signals);

        std::vector<DecodedSignal> decode(
            const CanFrame& frame) const;

        bool knowsId(std::uint32_t id) const;

    private:
        std::unordered_map<
            std::uint32_t,
            std::vector<SignalDef>> signalsById_;

        static std::uint64_t extractRaw(
            const CanFrame& frame,
            const SignalDef& signal);

        static double convertPhysical(
            std::uint64_t raw,
            const SignalDef& signal);
    };
}
