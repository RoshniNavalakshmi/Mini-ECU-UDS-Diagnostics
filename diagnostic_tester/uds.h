#ifndef UDS_H
#define UDS_H

#include <cstdint>
#include <vector>
#include "ecu/ecu.h"

class UDS
{
private:
    ECU& ecu;

    uint8_t currentSession;

public:

    UDS(ECU& ecu);

    uint8_t processRequest(uint8_t serviceID);

    bool controlDiagnosticSession(uint8_t subFunction);

    void clearDiagnosticInformation();

    bool readDataByIdentifier(
        uint16_t did,
        uint8_t responseData[4],
        uint8_t& responseLength
    );

    bool readFirstDTC(uint8_t responseData[4]);

    bool readAllDTCs(std::vector<DTC>& dtcs);
};

#endif