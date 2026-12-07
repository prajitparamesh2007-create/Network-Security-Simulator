#include <iostream>
#include <string>
#include "packet.h"
#include "firewall.h"

using namespace std;

int main() {
    Firewall firewall;
    string reason;

    Packet normal("P001", "PC1", "Server", "Normal");
    Packet suspicious("P002", "PC1", "Server", "Suspicious");
    Packet unknown("P003", "Unknown", "Server", "Normal");

    cout << "--- Network Security Simulator Firewall Test ---\n\n";
    bool allowed = firewall.inspect(normal, reason);
    cout << "Normal packet: "
         << (allowed ? "ALLOWED" : "BLOCKED")
         << " | " << reason << '\n';

    allowed = firewall.inspect(suspicious, reason);
    cout << "Suspicious packet: "
         << (allowed ? "ALLOWED" : "BLOCKED")
         << " | " << reason << '\n';

    allowed = firewall.inspect(unknown, reason);
    cout << "Unknown source: "
         << (allowed ? "ALLOWED" : "BLOCKED")
         << " | " << reason << '\n';

    return 0;
}