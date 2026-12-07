
#ifndef EVENTLOGGER_H
#define EVENTLOGGER_H

#include <string>
#include <vector>
#include "RecordStore.h"
#include "packet.h"

using namespace std;

class EventLogger {
private:
    RecordStore<string> logs;

public:
    void logEvent(const Packet& packet,
                  string decision,
                  string reason);

    void showLogs() const;
    void save(const string& path) const;
    void load(const string& path);
    void search(const string& term) const;
    void showSorted() const;
};

#endif
