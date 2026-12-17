
#include "canmon/Decoder.h"

#include <stdexcept>
#include <cmath>

namespace canmon
{
    Decoder::Decoder(
        const std::vector<SignalDef>& signals)
    {
        for (const auto& signal : signals)
        {
            signalsById_[signal.canId].push_back(signal);
        }
    }

    bool Decoder::knowsId(std::uint32_t id) const
    {
        return signalsById_.find(id) != signalsById_.end();
    }

    std::uint64_t Decoder::extractRaw(
        const CanFrame& frame,
        const SignalDef& signal)
    {
        if (frame.dlc > frame.data.size() ||
            signal.bitLength == 0 ||
            signal.bitLength > 64)
        {
            throw std::runtime_error(
                "Invalid frame or signal length");
        }

        std::uint64_t raw{};

        int bit = signal.startBit;

        for (unsigned int i = 0;
             i < signal.bitLength;
             ++i)
        {
            if (bit < 0 || bit >= frame.dlc * 8)
            {
                throw std::runtime_error(
                    "Signal exceeds payload: "
                    + signal.name);
            }

            int byteIndex = bit / 8;
            int bitIndex = bit % 8;

            std::uint64_t bitValue =
                (frame.data[byteIndex] >> bitIndex) & 1U;

            if (signal.byteOrder == ByteOrder::Intel)
            {
                raw |= bitValue << i;

                ++bit;
            }
            else
            {
                raw = (raw << 1) | bitValue;

                bit = (bit % 8 == 0)
                          ? bit + 15
                          : bit - 1;
            }
        }

        return raw;
    }

    double Decoder::convertPhysical(
        std::uint64_t raw,
        const SignalDef& signal)
    {
        double numericValue =
            static_cast<double>(raw);

        if (signal.isSigned)
        {
            const unsigned int length =
                signal.bitLength;

            const std::uint64_t signBit =
                std::uint64_t{1} << (length - 1);

            if ((raw & signBit) != 0)
            {
                const std::uint64_t mask =
                    length == 64
                        ? ~std::uint64_t{0}
                        : (std::uint64_t{1} << length) - 1;

                const std::uint64_t magnitude =
                    ((~raw) & mask) + 1;

                numericValue =
                    -static_cast<double>(magnitude);
            }
        }

        return numericValue * signal.scale
               + signal.offset;
    }

    std::vector<DecodedSignal> Decoder::decode(
        const CanFrame& frame) const
    {
        std::vector<DecodedSignal> result;

        auto found = signalsById_.find(frame.id);

        if (found == signalsById_.end())
        {
            return result;
        }

        result.reserve(found->second.size());

        for (const auto& signal : found->second)
        {
            auto raw = extractRaw(frame, signal);

            double physical =
                convertPhysical(raw, signal);

            if (!std::isfinite(physical))
            {
                throw std::runtime_error(
                    "Non-finite decoded value: "
                    + signal.name);
            }

            result.push_back({
                signal.name,
                physical,
                signal.unit,
                frame.timestamp
            });
        }

        return result;
    }
}
