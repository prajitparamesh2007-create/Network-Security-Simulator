 Network Security Simulator

Source files use lowercase names for device, packet, router, and firewall headers/sources.
The project is a simulation; it does not inspect or protect real network traffic.

Build the main application (run this command from this folder):
  g++ -std=c++17 main.cpp device.cpp packet.cpp router.cpp security.cpp firewall.cpp EventLogger.cpp NetworkSimulator.cpp -o NetworkSecuritySimulator

Run:
  Windows: .\\NetworkSecuritySimulator.exe
  macOS/Linux: ./NetworkSecuritySimulator

Optional Part 1 test:
  g++ -std=c++17 test.cpp device.cpp packet.cpp router.cpp -o test_network

Optional firewall test:
  g++ -std=c++17 test2.cpp packet.cpp security.cpp firewall.cpp -o test_firewall

Do not compile test.cpp or test2.cpp together with main.cpp because each test file has its own main().

END SEMESTER EXTENSIONS
Options 6-10 add trusted simulated devices, save current session logs (overwrites
security_logs.txt), view saved logs separately, search current logs (case sensitive),
and sort current logs lexicographically. Statistics and device additions are session-only.
RecordStore.h and SimulationError.h are header-only. Existing firewall rules are unchanged.
