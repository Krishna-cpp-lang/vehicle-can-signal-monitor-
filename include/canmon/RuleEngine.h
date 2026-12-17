
#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <cstddef>

#include "canmon/RuleDef.h"
#include "canmon/SignalDef.h"
#include "canmon/Decoder.h"
#include "canmon/IClock.h"

namespace canmon
{
    class RuleEngine
    {
    public:
        RuleEngine(
            const std::vector<SignalDef>& signals,
            const std::vector<RuleDef>& rules,
            const IClock& clock);

        std::vector<Alert> evaluate(
            const DecodedSignal& signal);

        std::vector<Alert> checkTimeouts();

    private:
        struct RuleStatus
        {
            std::size_t consecutive{};
            bool active{};
        };

        struct SignalStatus
        {
            double lastSeen{};
            double lastValue{};
            bool timeoutActive{};
        };

        std::vector<SignalDef> definitions_;

        std::vector<RuleDef> rules_;

        std::vector<RuleStatus> ruleStates_;

        std::unordered_map<
            std::string,
            SignalStatus> signalStates_;

        const IClock& clock_;

        bool violates(
            const RuleDef& rule,
            double value) const;
    };
}
