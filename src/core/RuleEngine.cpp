
#include "canmon/RuleEngine.h"

#include <stdexcept>
#include <cmath>

namespace canmon
{
    RuleEngine::RuleEngine(
        const std::vector<SignalDef>& signals,
        const std::vector<RuleDef>& rules,
        const IClock& clock)
        : definitions_(signals),
          rules_(rules),
          clock_(clock)
    {
        for (const auto& signal : definitions_)
        {
            signalStates_[signal.name] = {
                clock_.now(),
                0.0,
                false
            };

            RuleDef rangeRule{};

            rangeRule.signal = signal.name;
            rangeRule.name = "OUT_OF_RANGE";

            rangeRule.comparison =
                Comparison::OutsideRange;

            rangeRule.minimum = signal.min;
            rangeRule.maximum = signal.max;
            rangeRule.debounce = 3;

            rules_.push_back(rangeRule);
        }

        ruleStates_.resize(rules_.size());
    }

    bool RuleEngine::violates(
        const RuleDef& rule,
        double value) const
    {
        switch (rule.comparison)
        {
            case Comparison::GreaterThan:
                return value > rule.threshold;

            case Comparison::LessThan:
                return value < rule.threshold;

            case Comparison::OutsideRange:
                return value < rule.minimum ||
                       value > rule.maximum;
        }

        throw std::runtime_error(
            "Unsupported comparison");
    }

    std::vector<Alert> RuleEngine::evaluate(
        const DecodedSignal& signal)
    {
        std::vector<Alert> alerts;

        auto found =
            signalStates_.find(signal.name);

        if (found == signalStates_.end())
        {
            return alerts;
        }

        auto& signalStatus = found->second;

        signalStatus.lastSeen = clock_.now();
        signalStatus.lastValue = signal.value;

        if (signalStatus.timeoutActive)
        {
            alerts.push_back({
                clock_.now(),
                signal.name,
                signal.value,
                "SIGNAL_TIMEOUT",
                AlertState::Cleared
            });

            signalStatus.timeoutActive = false;
        }

        for (std::size_t i = 0;
             i < rules_.size();
             ++i)
        {
            const auto& rule = rules_[i];
            auto& status = ruleStates_[i];

            if (rule.signal != signal.name)
            {
                continue;
            }

            bool broken =
                violates(rule, signal.value);

            if (broken)
            {
                if (status.consecutive < rule.debounce)
                {
                    ++status.consecutive;
                }

                if (!status.active &&
                    status.consecutive >= rule.debounce)
                {
                    status.active = true;

                    alerts.push_back({
                        clock_.now(),
                        signal.name,
                        signal.value,
                        rule.name,
                        AlertState::Raised
                    });
                }
            }
            else
            {
                status.consecutive = 0;

                if (status.active)
                {
                    status.active = false;

                    alerts.push_back({
                        clock_.now(),
                        signal.name,
                        signal.value,
                        rule.name,
                        AlertState::Cleared
                    });
                }
            }
        }

        return alerts;
    }

    std::vector<Alert> RuleEngine::checkTimeouts()
    {
        std::vector<Alert> alerts;

        const double currentTime =
            clock_.now();

        for (const auto& signal : definitions_)
        {
            auto& status =
                signalStates_.at(signal.name);

            const double elapsed =
                currentTime - status.lastSeen;

            const double timeoutSeconds =
                signal.timeoutMs / 1000.0;

            if (!status.timeoutActive &&
                elapsed > timeoutSeconds)
            {
                status.timeoutActive = true;

                alerts.push_back({
                    currentTime,
                    signal.name,
                    status.lastValue,
                    "SIGNAL_TIMEOUT",
                    AlertState::Raised
                });
            }
        }

        return alerts;
    }
}
