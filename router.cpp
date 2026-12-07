#include "router.h"
#include "RecordStore.h"
#include "SimulationError.h"
#include <iostream>
using namespace std;
void Router::addDevice(const Device& device) {
    if (hasDevice(device.getName())) throw InputError("Duplicate device name");
    devices.push_back(make_unique<Device>(device));
}
bool Router::hasDevice(const string& name) const {
    return findRecord(devices, [&](const auto& d){ return d->getName() == name; }) != devices.end();
}
void Router::showDevices() const {
    cout << "\n--- Connected Devices ---\n";
    for (const auto& device : devices) cout << *device << '\n';
}
