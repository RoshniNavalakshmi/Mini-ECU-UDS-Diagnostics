#include "can_bus.h"
#include <iostream>


void CANBus::transmit(const CANMessage& message)
{
    std::lock_guard<std::mutex> lock(busMutex);

    if (message.length > 8)
    {
        std::cout << "Invalid CAN message length!\n";
        return;
    }

    messageQueue.push(message);

    std::cout << "CAN Message Transmitted: ID = 0x"
              << std::hex << message.id << std::dec << "\n";
}

bool CANBus::receive(CANMessage& message)
{
    std::lock_guard<std::mutex> lock(busMutex);

    if (messageQueue.empty())
    {
        return false;
    }

    message = messageQueue.front();
    messageQueue.pop();

    return true;
}
