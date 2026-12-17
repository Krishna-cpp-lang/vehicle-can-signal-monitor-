
#pragma once

#include <string>
#include <vector>

#include "canmon/SignalDef.h"
#include "canmon/RuleDef.h"

namespace canmon
{
    class ConfigLoader
    {
    public:
        static std::vector<SignalDef> load(
            const std::string& filePath);

        static std::vector<RuleDef> loadRules(
            const std::string& filePath);
    };
}
