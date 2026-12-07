#ifndef SECURITY_H
#define SECURITY_H

#include <string>
#include "packet.h"

using namespace std;

// Base class
class SecurityRule {
public:
    virtual bool shouldBlock(const Packet& packet) const = 0;
    virtual string getReason() const = 0;

    virtual ~SecurityRule() = default;
};

// Rule 1: Block packets from an unknown source
class BlockedSourceRule : public SecurityRule {
public:
    bool shouldBlock(const Packet& packet) const override;
    string getReason() const override;
};

// Rule 2: Block suspicious packets
class SuspiciousPatternRule : public SecurityRule {
public:
    bool shouldBlock(const Packet& packet) const override;
    string getReason() const override;
};
// Rule 3: Block packets sent to a restricted destination
class BlockedDestinationRule : public SecurityRule {
public:
    bool shouldBlock(const Packet& packet) const override;
    string getReason() const override;
};

// Rule 4: Block packets from an untrusted source
class UntrustedSourceRule : public SecurityRule {
public:
    bool shouldBlock(const Packet& packet) const override;
    string getReason() const override;
};

// Rule 5: Block invalid packet types
class InvalidPacketTypeRule : public SecurityRule {
public:
    bool shouldBlock(const Packet& packet) const override;
    string getReason() const override;
};

#endif