
/*#include <iostream>

int main()
{
    std::cout << "Vehicle CAN Signal Monitor" << '\n';
    std::cout << "Application initialized successfully." << '\n';

    return 0;
}
*/



#include <iostream>
#include "canmon/CanFrame.h" 

int main()
{
    canmon::CanFrame frame{};

    frame.timestamp = 1698412345.123456;
    frame.id = 0x0C4;
    frame.interfaceName = "vcan0";
    frame.dlc = 8;

    frame.data = {
        0x40, 0x1F, 0xC4, 0x09,
        0x00, 0x00, 0x00, 0x00
    };

    std::cout << "CAN ID: " << frame.id << '\n';

    std::cout << "Interface: "
              << frame.interfaceName << '\n';

    std::cout << "Payload length: "
              << static_cast<int>(frame.dlc) << '\n';

    std::cout << "Payload size: "
              << frame.data.size() << " bytes\n";

    return 0;
}
