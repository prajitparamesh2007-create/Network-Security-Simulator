#include <iostream>
#include "device.h"
#include "packet.h"
#include "router.h"

using namespace std;

int main() {
    Router router;

    Device pc1("D01", "PC1", "Computer", true);
    Device pc2("D02", "PC2", "Computer", true);
    Device server("D03", "Server", "Server", true);

    router.addDevice(pc1);
    router.addDevice(pc2);
    router.addDevice(server);

    router.showDevices();

    cout << "\nChecking destinations:\n";

    cout << "Server exists: "
         << (router.hasDevice("Server") ? "Yes" : "No")
         << '\n';

    cout << "Laptop exists: "
         << (router.hasDevice("Laptop") ? "Yes" : "No")
         << '\n';

    Packet packet1("P001", "PC1", "Server", "Normal");

    cout << "\n--- Packet Details ---\n";
    cout << "Packet ID: " << packet1.getId() << '\n';
    cout << "Source: " << packet1.getSource() << '\n';
    cout << "Destination: " << packet1.getDestination() << '\n';
    cout << "Type: " << packet1.getType() << '\n';
    cout << "Status: " << packet1.getStatus() << '\n';

    packet1.setStatus("Allowed");

    cout << "Updated status: "
         << packet1.getStatus() << '\n';

    return 0;
}