#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <cstdint>
#include <queue>
#include <mutex>

struct CANMessage
{
    uint32_t id;
    uint8_t data[8];
    uint8_t length;
};

class CANBus
{
private:
    std::queue<CANMessage> messageQueue;
    std::mutex busMutex;

public:
    void transmit(const CANMessage& message);
    bool receive(CANMessage& message);
};

#endif
