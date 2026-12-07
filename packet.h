#ifndef PACKET_H
#define PACKET_H

#include <string>
#include <ostream>
using namespace std;

class Packet {
private:
    string id;
    string source;
    string destination;
    string type;
    string status;

public:
    friend std::ostream& operator<<(std::ostream& out, const Packet& value);
    Packet(string id, string source,
           string destination, string type,
           string status = "Pending");

    string getId() const;
    string getSource() const;
    string getDestination() const;
    string getType() const;
    string getStatus() const;

    void setStatus(string newStatus);
};

#endif