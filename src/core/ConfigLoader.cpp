
#include "canmon/ConfigLoader.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <stdexcept>
#include <charconv>
#include <array>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

namespace canmon
{
    using json = nlohmann::json;

    namespace
    {
        std::uint32_t parseCanId(
            const std::string &text)
        {
            if (text.size() < 3 ||
                text.size() > 5 ||
                text.substr(0, 2) != "0x")
            {
                throw std::runtime_error(
                    "Invalid can_id: " + text);
            }

            std::uint32_t id{};

            auto result = std::from_chars(
                text.data() + 2,
                text.data() + text.size(),
                id,
                16);

            if (result.ec != std::errc{} ||
                result.ptr != text.data() + text.size() ||
                id > 0x7FF)
            {
                throw std::runtime_error(
                    "Invalid can_id: " + text);
            }

            return id;
        }

        int readInteger(
            const json &item,
            const std::string &field,
            int minimum,
            int maximum)
        {
            const auto &value = item.at(field);

            if (!value.is_number_integer())
            {
                throw std::runtime_error(
                    field + " must be an integer");
            }

            double number = value.get<double>();

            if (number < minimum || number > maximum)
            {
                throw std::runtime_error(
                    "Invalid " + field);
            }

            return static_cast<int>(number);
        }

        void validateBits(
            const SignalDef &signal,
            std::array<bool, 64> &occupied)
        {
            int bit = signal.startBit;

            for (int i = 0; i < signal.bitLength; ++i)
            {
                if (bit < 0 || bit >= 64)
                {
                    throw std::runtime_error(
                        "Invalid start_bit/bit_length: " + signal.name);
                }

                if (occupied[bit])
                {
                    throw std::runtime_error(
                        "Overlapping signal bits: " + signal.name);
                }

                occupied[bit] = true;

                if (signal.byteOrder == ByteOrder::Intel)
                {
                    ++bit;
                }
                else
                {
                    bit = (bit % 8 == 0)
                              ? bit + 15
                              : bit - 1;
                }
            }
        }
    }

    std::vector<SignalDef> ConfigLoader::load(
        const std::string &filePath)
    {
        std::ifstream file(filePath);

        if (!file.is_open())
        {
            throw std::runtime_error(
                "Unable to open configuration: " + filePath);
        }

        try
        {
            json document;
            file >> document;

            const auto &items = document.at("signals");

            if (!items.is_array() || items.empty())
            {
                throw std::runtime_error(
                    "signals must be a non-empty array");
            }

            std::vector<SignalDef> signals;

            std::unordered_set<std::string> names;

            std::unordered_map<
                std::uint32_t,
                std::array<bool, 64>>
                occupiedBits;

            for (const auto &item : items)
            {
                SignalDef signal{};

                signal.name =
                    item.at("name").get<std::string>();

                if (signal.name.empty() ||
                    !names.insert(signal.name).second)
                {
                    throw std::runtime_error(
                        "Empty or duplicate signal name: " + signal.name);
                }

                signal.canId = parseCanId(
                    item.at("can_id").get<std::string>());

                signal.startBit =
                    static_cast<std::uint8_t>(
                        readInteger(item, "start_bit", 0, 63));

                signal.bitLength =
                    static_cast<std::uint8_t>(
                        readInteger(item, "bit_length", 1, 64));

                const std::string order =
                    item.at("byte_order").get<std::string>();

                if (order == "intel")
                {
                    signal.byteOrder = ByteOrder::Intel;
                }
                else if (order == "motorola")
                {
                    signal.byteOrder = ByteOrder::Motorola;
                }
                else
                {
                    throw std::runtime_error(
                        "Invalid byte_order: " + order);
                }

                signal.isSigned =
                    item.at("signed").get<bool>();

                signal.scale =
                    item.at("scale").get<double>();

                signal.offset =
                    item.at("offset").get<double>();

                signal.unit =
                    item.at("unit").get<std::string>();

                signal.min =
                    item.at("min").get<double>();

                signal.max =
                    item.at("max").get<double>();

                signal.timeoutMs =
                    static_cast<std::uint32_t>(
                        readInteger(
                            item, "timeout_ms", 1, 2147483647));

                if (!std::isfinite(signal.scale) ||
                    signal.scale == 0)
                {
                    throw std::runtime_error(
                        "Invalid scale: " + signal.name);
                }

                if (!std::isfinite(signal.offset))
                {
                    throw std::runtime_error(
                        "Invalid offset: " + signal.name);
                }

                if (!std::isfinite(signal.min) ||
                    !std::isfinite(signal.max) ||
                    signal.min > signal.max)
                {
                    throw std::runtime_error(
                        "Invalid min/max: " + signal.name);
                }

                validateBits(
                    signal,
                    occupiedBits[signal.canId]);

                signals.push_back(signal);
            }

            return signals;
        }
        catch (const json::exception &error)
        {
            throw std::runtime_error(
                std::string("JSON configuration error: ") + error.what());
        }
    }

    std::vector<RuleDef> ConfigLoader::loadRules(
        const std::string& filePath)
    {
        std::ifstream file(filePath);

        if (!file.is_open())
        {
            throw std::runtime_error(
                "Unable to open configuration: "
                + filePath);
        }

        try
        {
            json document;
            file >> document;

            const auto& items = document.at("rules");

            if (!items.is_array())
            {
                throw std::runtime_error(
                    "rules must be an array");
            }

            std::unordered_set<std::string> signalNames;
            std::unordered_set<std::string> ruleNames;

            for (const auto& item : document.at("signals"))
            {
                signalNames.insert(
                    item.at("name").get<std::string>());
            }

            std::vector<RuleDef> rules;

            for (const auto& item : items)
            {
                RuleDef rule{};

                rule.signal =
                    item.at("signal").get<std::string>();

                rule.name =
                    item.at("name").get<std::string>();

                if (signalNames.count(rule.signal) == 0)
                {
                    throw std::runtime_error(
                        "Unknown rule signal: " + rule.signal);
                }

                if (rule.name.empty() ||
                    !ruleNames.insert(rule.name).second)
                {
                    throw std::runtime_error(
                        "Empty or duplicate rule name: "
                        + rule.name);
                }

                const auto operation =
                    item.at("operator").get<std::string>();

                if (operation == ">")
                {
                    rule.comparison =
                        Comparison::GreaterThan;
                }
                else if (operation == "<")
                {
                    rule.comparison =
                        Comparison::LessThan;
                }
                else
                {
                    throw std::runtime_error(
                        "Invalid rule operator: " + operation);
                }

                rule.threshold =
                    item.at("threshold").get<double>();

                if (!std::isfinite(rule.threshold))
                {
                    throw std::runtime_error(
                        "Invalid rule threshold");
                }

                rule.debounce = 3;

                if (item.contains("debounce"))
                {
                    rule.debounce =
                        static_cast<std::size_t>(
                            readInteger(
                                item,
                                "debounce",
                                1,
                                1000000));
                }

                rules.push_back(rule);
            }

            return rules;
        }
        catch (const json::exception& error)
        {
            throw std::runtime_error(
                std::string("JSON rule error: ")
                + error.what());
        }
    }
} // namespace canmon
