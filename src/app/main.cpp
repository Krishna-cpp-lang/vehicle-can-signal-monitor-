
/*#include <iostream>

int main()
{
    std::cout << "Vehicle CAN Signal Monitor" << '\n';
    std::cout << "Application initialized successfully." << '\n';

    return 0;
}
*/

/*#include <iostream>
#include <exception>
#include <iomanip>

#include "canmon/LogFileSource.h"

int main()
{
    try
    {
        canmon::LogFileSource source("data/drive.log");

        std::size_t framesRead{};

        while (auto frame = source.next())
        {
            ++framesRead;

            std::cout << "CAN ID: 0x"
                      << std::hex << frame->id
                      << std::dec
                      << " | Interface: "
                      << frame->interfaceName
                      << " | DLC: "
                      << static_cast<int>(frame->dlc)
                      << '\n';
        }

        std::cout << "\nValid frames: "
                  << framesRead << '\n';

        std::cout << "Malformed lines: "
                  << source.malformedLines()
                  << '\n';

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';

        return 1;
    }
}*/

// configuration loader test
/*#include <iostream>
#include <exception>

#include "canmon/ConfigLoader.h"

int main()
{
    try
    {
        auto signals =
            canmon::ConfigLoader::load(
                "config/signals.json");

        std::cout << "Configuration loaded successfully\n";

        std::cout << "Total signals: "
                  << signals.size() << '\n';

        for (const auto& signal : signals)
        {
            std::cout << signal.name
                      << " | CAN ID: 0x"
                      << std::hex << signal.canId
                      << std::dec
                      << " | Scale: " << signal.scale
                      << " | Unit: " << signal.unit
                      << '\n';
        }

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';

        return 1;
    }
}*/


#include <iostream>
#include <iomanip>
#include <exception>
#include <stdexcept>
#include <cstddef>

#include "canmon/LogFileSource.h"
#include "canmon/ConfigLoader.h"
#include "canmon/Decoder.h"
#include "canmon/RuleEngine.h"
#include "canmon/IClock.h"

namespace
{
    void printAlert(const canmon::Alert& alert)
    {
        std::cout
            << std::fixed
            << std::setprecision(6)
            << "[" << alert.timestamp << "] ";

        if (alert.state ==
            canmon::AlertState::Raised)
        {
            std::cout << "[RAISED] ";
        }
        else
        {
            std::cout << "[CLEARED] ";
        }

        std::cout
            << alert.rule
            << " | Signal: "
            << alert.signal
            << " | Value: "
            << std::setprecision(2)
            << alert.value
            << '\n';
    }
}

int main()
{
    try
    {
        const auto definitions =
            canmon::ConfigLoader::load(
                "config/signals.json");

        const auto rules =
            canmon::ConfigLoader::loadRules(
                "config/signals.json");

        canmon::Decoder decoder(definitions);

        canmon::LogFileSource source(
            "data/faulty_drive.log");

        canmon::ReplayClock clock;

        auto frame = source.next();

        if (!frame)
        {
            std::cout << "No valid frames found\n";
            std::cout << "Malformed lines: "
                      << source.malformedLines()
                      << '\n';
            return 0;
        }

        clock.setTime(frame->timestamp);

        canmon::RuleEngine engine(
            definitions, rules, clock);

        std::size_t framesRead{};
        std::size_t framesDecoded{};
        std::size_t unknownIds{};
        std::size_t decodeErrors{};
        std::size_t alertsRaised{};
        std::size_t alertsCleared{};

        auto processAlerts =
            [&](const std::vector<canmon::Alert>& alerts)
        {
            for (const auto& alert : alerts)
            {
                printAlert(alert);

                if (alert.state ==
                    canmon::AlertState::Raised)
                {
                    ++alertsRaised;
                }
                else
                {
                    ++alertsCleared;
                }
            }
        };

        std::cout
            << "Vehicle CAN Signal Monitor\n"
            << "Signals loaded: "
            << definitions.size() << '\n'
            << "Threshold rules loaded: "
            << rules.size() << "\n\n";

        do
        {
            ++framesRead;

            if (frame->timestamp < clock.now())
            {
                throw std::runtime_error(
                    "Log timestamps are out of order");
            }

            clock.setTime(frame->timestamp);

            processAlerts(engine.checkTimeouts());

            if (!decoder.knowsId(frame->id))
            {
                ++unknownIds;
                continue;
            }

            try
            {
                const auto signals =
                    decoder.decode(*frame);

                ++framesDecoded;

                for (const auto& signal : signals)
                {
                    processAlerts(
                        engine.evaluate(signal));
                }
            }
            catch (const std::runtime_error& error)
            {
                ++decodeErrors;

                std::cerr
                    << "Decode warning: "
                    << error.what() << '\n';
            }

        } while ((frame = source.next()));

        std::cout << "\nSummary\n";

        std::cout
            << "Valid frames read: "
            << framesRead << '\n'
            << "Frames decoded: "
            << framesDecoded << '\n'
            << "Unknown IDs: "
            << unknownIds << '\n'
            << "Malformed lines: "
            << source.malformedLines() << '\n'
            << "Decode errors: "
            << decodeErrors << '\n'
            << "Alerts raised: "
            << alertsRaised << '\n'
            << "Alerts cleared: "
            << alertsCleared << '\n';

        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr
            << "ERROR: "
            << error.what() << '\n';

        return 1;
    }
}
