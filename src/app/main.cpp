
/*#include <iostream>

int main()
{
    std::cout << "Vehicle CAN Signal Monitor" << '\n';
    std::cout << "Application initialized successfully." << '\n';

    return 0;
}
*/




#include <iostream>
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
}
