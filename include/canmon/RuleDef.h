
#pragma once

#include <string>
#include <cstddef>

namespace canmon
{
    enum class Comparison
    {
        GreaterThan,
        LessThan,
        OutsideRange
    };

    struct RuleDef
    {
        std::string signal;
        std::string name;

        Comparison comparison{
            Comparison::GreaterThan};

        double threshold{};
        double minimum{};
        double maximum{};

        std::size_t debounce{3};
    };

    enum class AlertState
    {
        Raised,
        Cleared
    };

    struct Alert
    {
        double timestamp{};
        std::string signal;
        double value{};
        std::string rule;

        AlertState state{AlertState::Raised};
    };
}
