#include "device.h"

Device::Device(string id, string name,
               string type, bool trusted) {
    this->id = id;
    this->name = name;
    this->type = type;
    this->trusted = trusted;
}

string Device::getId() const {
    return id;
}

string Device::getName() const {
    return name;
}

string Device::getType() const {
    return type;
}

bool Device::isTrusted() const {
    return trusted;
}

std::ostream& operator<<(std::ostream& out, const Device& value) {
    return out << value.id << " | " << value.name << " | " << value.type << " | Trusted: " << (value.trusted ? "Yes" : "No");
}
