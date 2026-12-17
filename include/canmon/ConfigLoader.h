
#pragma once

#include <string>
#include <vector>

#include "canmon/SignalDef.h"

namespace canmon
{
    // Loads and validates signal configuration.
    class ConfigLoader
    {
    public:
        static std::vector<SignalDef> load(
            const std::string& filePath);
    };
}
