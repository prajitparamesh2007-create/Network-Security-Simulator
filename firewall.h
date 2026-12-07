
#ifndef FIREWALL_H
#define FIREWALL_H

#include <string>
#include <vector>
#include "security.h"

using namespace std;

class Firewall {
private:
    BlockedSourceRule blockedSourceRule;
    SuspiciousPatternRule suspiciousPatternRule;
    BlockedDestinationRule blockedDestinationRule;
    UntrustedSourceRule untrustedSourceRule;
    InvalidPacketTypeRule invalidPacketTypeRule;

    vector<const SecurityRule*> rules;

public:
    Firewall();

    // Returns true if allowed, false if blocked
    bool inspect(const Packet& packet, string& reason) const;
};

#endif

