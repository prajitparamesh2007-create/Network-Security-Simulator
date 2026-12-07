
#include "firewall.h"

Firewall::Firewall()
    : rules{
        &blockedSourceRule,
        &suspiciousPatternRule,
        &blockedDestinationRule,
        &untrustedSourceRule,
        &invalidPacketTypeRule
    } {
}

bool Firewall::inspect(const Packet& packet, string& reason) const {
    for (const SecurityRule* rule : rules) {
        if (rule->shouldBlock(packet)) {
            reason = rule->getReason();
            return false;
        }
    }

    reason = "Allowed: no security rule matched";
    return true;
}
