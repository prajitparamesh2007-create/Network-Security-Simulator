#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <ostream>
using namespace std;

class Device {
private:
    string id;
    string name;
    string type;
    bool trusted;

public:
    friend std::ostream& operator<<(std::ostream& out, const Device& value);
    Device(string id, string name, string type, bool trusted);

    string getId() const;
    string getName() const;
    string getType() const;
    bool isTrusted() const;
};

#endif