#include "NetworkSimulator.h"
#include <iostream>
#include <string>
#include <iomanip>
#include "SimulationError.h"

using namespace std;

NetworkSimulator::NetworkSimulator()
    : packetCounter(0),
      allowedPackets(0),
      blockedPackets(0),
      rejectedPackets(0) {

    router.addDevice(Device("D01", "PC1", "Computer", true));
    router.addDevice(Device("D02", "PC2", "Computer", true));
    router.addDevice(Device("D03", "Server", "Server", true));
    router.addDevice(Device("D04", "RestrictedServer", "Server", false));
    router.addDevice(Device("D05", "GuestPC", "Computer", false));
}

void NetworkSimulator::run() {
    string choice;

    while (true) {
        cout << "\n===== NETWORK SECURITY SIMULATOR | END SEM =====\n"
             << "1. View devices\n2. Send packet\n3. View security logs\n"
             << "4. View session statistics\n5. Exit\n6. Add simulated device\n"
             << "7. Save logs\n8. View saved logs\n9. Search logs\n10. Sort logs\nChoose an option: ";
        if (!getline(cin, choice)) return;
        try {
            if (choice == "1") router.showDevices();
            else if (choice == "2") sendPacket();
            else if (choice == "3") logger.showLogs();
            else if (choice == "4") showStatistics();
            else if (choice == "5") return;
            else if (choice == "6") addDevice();
            else if (choice == "7") { logger.save("security_logs.txt"); cout << "Logs saved.\n"; }
            else if (choice == "8") {
                EventLogger archive;
                try { archive.load("security_logs.txt"); }
                catch (const FileError&) { cout << "Archive read failed.\n"; throw; }
                archive.showLogs();
            }
            else if (choice == "9") {
                string term; cout << "Search term: ";
                if (!getline(cin, term) || term.empty()) throw InputError("Enter a search term");
                logger.search(term);
            }
            else if (choice == "10") logger.showSorted();
            else throw InputError("Choose an option from 1 to 10");
        } catch (const SimulationError& error) { cout << "Error: " << error.what() << '\n'; }
    }

}

void NetworkSimulator::sendPacket() {
    string source;
    string destination;
    string type;
    string reason;
    string packetId;
    bool allowed;

    cout << "\nEnter source device name: ";
    getline(cin, source);

    cout << "Enter destination device name: ";
    getline(cin, destination);

    cout << "Enter packet type (Normal, Suspicious): ";
    getline(cin, type);

    if (!cin || source.empty() || destination.empty() || type.empty()) throw InputError("Packet fields cannot be empty");
    ++packetCounter;
    packetId = "P" + to_string(packetCounter);

    Packet packet(packetId, source, destination, type);

    // Check whether the source exists. "Unknown" is kept as a special
    // test value so the firewall's unknown-source rule can block it.
    if (source != "Unknown" && !router.hasDevice(source)) {
        packet.setStatus("Rejected");
        ++rejectedPackets;

        reason = "Source device does not exist";
        logger.logEvent(packet, "REJECTED", reason);

        cout << "\nPacket rejected: " << reason << '\n';
        return;
    }

    // Check whether the destination exists.
    if (!router.hasDevice(destination)) {
        packet.setStatus("Rejected");
        ++rejectedPackets;

        reason = "Destination does not exist";
        logger.logEvent(packet, "REJECTED", reason);

        cout << "\nPacket rejected: " << reason << '\n';
        return;
    }

    // Ask the firewall to inspect the packet.
    allowed = firewall.inspect(packet, reason);

    if (allowed) {
        packet.setStatus("Allowed");
        ++allowedPackets;

        logger.logEvent(packet, "ALLOWED", reason);
        cout << "\nPacket allowed and delivered!\n";
    }
    else {
        packet.setStatus("Blocked");
        ++blockedPackets;

        logger.logEvent(packet, "BLOCKED", reason);
        cout << "\nPacket blocked by firewall!\n";
    }

    cout << packet << '\n';
    cout << "Reason: " << reason << '\n';
}

void NetworkSimulator::showStatistics() const {
    cout << "\n--- Network Statistics ---\n";
    cout << "Packets attempted: " << packetCounter << '\n';
    cout << "Allowed: " << allowedPackets << '\n';
    cout << "Blocked: " << blockedPackets << '\n';
    cout << "Rejected: " << rejectedPackets << '\n';
    auto flags = cout.flags(); auto precision = cout.precision();
    cout << fixed << setprecision(2) << "Allowed rate: "
         << (packetCounter ? 100.0 * allowedPackets / packetCounter : 0.0) << "%\n";
    cout.flags(flags); cout.precision(precision);
}
void NetworkSimulator::addDevice() {
    string name, type;
    cout << "New device name: "; getline(cin, name);
    cout << "Device type (Computer/Server): "; getline(cin, type);
    if (!cin || name.empty() || name == "Unknown" || name.find_first_of("|\r\n") != string::npos)
        throw InputError("Invalid or reserved device name");
    if (type != "Computer" && type != "Server") throw InputError("Invalid device type");
    router.addDevice(Device("D" + to_string(nextDevice), name, type, true));
    ++nextDevice;
    cout << "Simulated device added.\n";
}
