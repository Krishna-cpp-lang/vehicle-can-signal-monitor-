
#pragma once

#include <fstream>
#include <optional>
#include <string>
#include <cstddef>

#include "canmon/IFrameSource.h"

namespace canmon
{
    // Reads classic CAN frames from a candump-format file.
    class LogFileSource : public IFrameSource
    {
    public:
        explicit LogFileSource(const std::string& filePath);

        std::optional<CanFrame> next() override;

        std::size_t malformedLines() const;

    private:
        std::ifstream file_;
        std::size_t lineNumber_{};
        std::size_t malformedLines_{};

        std::optional<CanFrame> parseLine(
            const std::string& line) const;
    };
}
