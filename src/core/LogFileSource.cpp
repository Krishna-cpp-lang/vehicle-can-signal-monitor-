
#include "canmon/LogFileSource.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <charconv>
#include <cmath>

namespace canmon
{
    LogFileSource::LogFileSource(
        const std::string &filePath)
        : file_(filePath)
    {
        if (!file_.is_open())
        {
            throw std::runtime_error(
                "Unable to open file: " + filePath);
        }
    }

    std::optional<CanFrame> LogFileSource::next()
    {
        std::string line;

        while (std::getline(file_, line))
        {
            ++lineNumber_;

            auto frame = parseLine(line);

            if (frame.has_value())
            {
                return frame;
            }

            ++malformedLines_;

            std::cerr << "Malformed line: "
                      << lineNumber_ << '\n';
        }

        if (file_.bad())
        {
            throw std::runtime_error("Input read failed");
        }

        return std::nullopt;
    }

    std::size_t LogFileSource::malformedLines() const
    {
        return malformedLines_;
    }
        std::optional<CanFrame> LogFileSource::parseLine(
            const std::string &line) const
        {
            // Step 1: Separate the input line.
            std::istringstream stream(line);
            std::string timestampText;
            std::string interfaceName;
            std::string message;
            std::string extra;

            if (!(stream >> timestampText >> interfaceName >> message) || (stream >> extra))
            {
                return std::nullopt;
            }

            // Step 2: Validate timestamp format.
            if (timestampText.size() < 3 ||
                timestampText.front() != '(' ||
                timestampText.back() != ')')
            {
                return std::nullopt;
            }

            std::string timeText = timestampText.substr(
                1, timestampText.size() - 2);

            double timestamp{};

            // Step 3: Convert timestamp to a number.
            try
            {
                std::size_t position{};

                timestamp = std::stod(timeText, &position);

                if (position != timeText.size() ||
                    !std::isfinite(timestamp) ||
                    timestamp < 0)
                {
                    return std::nullopt;
                }
            }
            catch (const std::invalid_argument &)
            {
                return std::nullopt;
            }
            catch (const std::out_of_range &)
            {
                return std::nullopt;
            }
            // Step 4: Separate CAN ID and payload.
            auto separator = message.find('#');
            if (separator == std::string::npos)
            {
                return std::nullopt;
            }
            std::string idText = message.substr(0, separator);

            std::string payloadText =
                message.substr(separator + 1);

            // Step 5: Validate CAN ID length.
            if (idText.size() != 3)
            {
                return std::nullopt;
            }

            std::uint32_t id{};

            auto result = std::from_chars(
                idText.data(),
                idText.data() + idText.size(),
                id,
                16);
            if (result.ec != std::errc{} ||
                result.ptr != idText.data() + idText.size() ||
                id > 0x7FF)
            {
                return std::nullopt;
            }

            // Step 6: Validate payload length.
            if (payloadText.size() != 16)
            {
                return std::nullopt;
            }

            // Step 7: Create and populate the CAN frame.
            CanFrame frame{};

            frame.timestamp = timestamp;
            frame.id = id;
            frame.interfaceName = interfaceName;
            frame.dlc = 8;

            // Step 8: Convert hexadecimal payload to bytes.
            for (std::size_t i = 0; i < 8; ++i)
            {
                auto begin = payloadText.data() + (i * 2);
                auto end = begin + 2;

                unsigned int byte{};

                auto converted = std::from_chars(
                    begin, end, byte, 16);

                if (converted.ec != std::errc{} ||
                    converted.ptr != end ||
                    byte > 255)
                {
                    return std::nullopt;
                }

                frame.data[i] =
                    static_cast<std::uint8_t>(byte);
            }

            // Step 9: Return the completed frame.
            return frame;
        }
}
