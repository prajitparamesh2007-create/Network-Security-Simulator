#include "security.h"

// Block packets whose source is "Unknown"
bool BlockedSourceRule::shouldBlock(const Packet& packet) const {
    return packet.getSource() == "Unknown";
}

string BlockedSourceRule::getReason() const {
    return "Blocked: unknown source";
}

// Block packets whose type is "Suspicious"
bool SuspiciousPatternRule::shouldBlock(const Packet& packet) const {
    return packet.getType() == "Suspicious";
}

string SuspiciousPatternRule::getReason() const {
    return "Blocked: suspicious packet type";
}
bool BlockedDestinationRule::shouldBlock(
    const Packet& packet) const {

    return packet.getDestination() == "RestrictedServer";
}

string BlockedDestinationRule::getReason() const {
    return "Blocked: restricted destination";
}


bool UntrustedSourceRule::shouldBlock(
    const Packet& packet) const {

    return packet.getSource() == "GuestPC";
}

string UntrustedSourceRule::getReason() const {
    return "Blocked: untrusted source";
}


bool InvalidPacketTypeRule::shouldBlock(
    const Packet& packet) const {

    return packet.getType() != "Normal" &&
           packet.getType() != "Suspicious";
}

string InvalidPacketTypeRule::getReason() const {
    return "Blocked: invalid packet type";
}