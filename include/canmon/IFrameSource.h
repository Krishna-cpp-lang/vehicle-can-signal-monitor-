
#pragma once

#include <optional>
#include "canmon/CanFrame.h"

namespace canmon
{
    // Common interface for CAN frame input sources.
    class IFrameSource
    {
    public:
        virtual ~IFrameSource() = default;

        virtual std::optional<CanFrame> next() = 0;
    };
}
