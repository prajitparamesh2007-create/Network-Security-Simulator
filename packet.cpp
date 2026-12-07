#include "packet.h"

Packet::Packet(string id, string source,
               string destination, string type,
               string status) {
    this->id = id;
    this->source = source;
    this->destination = destination;
    this->type = type;
    this->status = status;
}

string Packet::getId() const {
    return id;
}

string Packet::getSource() const {
    return source;
}

string Packet::getDestination() const {
    return destination;
}

string Packet::getType() const {
    return type;
}

string Packet::getStatus() const {
    return status;
}

void Packet::setStatus(string newStatus) {
    status = newStatus;
}

std::ostream& operator<<(std::ostream& out, const Packet& value) {
    return out << value.id << " | " << value.source << " -> " << value.destination << " | " << value.type << " | " << value.status;
}
