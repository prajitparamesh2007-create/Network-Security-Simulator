#ifndef ROUTER_H
#define ROUTER_H

#include <string>
#include <vector>
#include <memory>
#include "device.h"

class Router {
private:
    std::vector<std::unique_ptr<Device>> devices;

public:
    void addDevice(const Device& device);
    bool hasDevice(const std::string& name) const;
    void showDevices() const;
};

#endif
