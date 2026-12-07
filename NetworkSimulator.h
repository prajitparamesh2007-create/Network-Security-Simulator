#ifndef NETWORKSIMULATOR_H
#define NETWORKSIMULATOR_H

#include "router.h"
#include "firewall.h"
#include "EventLogger.h"

class NetworkSimulator {
private:
    Router router;
    Firewall firewall;
    EventLogger logger;

    int packetCounter;
    int allowedPackets;
    int blockedPackets;
    int rejectedPackets;

    int nextDevice = 6;
    void sendPacket();
    void addDevice();
    void showStatistics() const;

public:
    NetworkSimulator();
    void run();
};

#endif