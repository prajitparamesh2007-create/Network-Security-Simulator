
#include "EventLogger.h"
#include <iostream>
#include <fstream>
#include "SimulationError.h"

using namespace std;

void EventLogger::logEvent(const Packet& packet,
                           string decision,
                           string reason) {
    string entry =
        "Packet " + packet.getId() +
        " | " + packet.getSource() +
        " -> " + packet.getDestination() +
        " | " + decision +
        " | " + reason;

    logs.add(entry);
}

void EventLogger::showLogs() const {
    cout << "\n--- Security Event Logs ---\n";

    if (logs.all().empty()) {
        cout << "No events recorded yet.\n";
        return;
    }

    for (const string& entry : logs.all()) {
        cout << entry << '\n';
    }
}

void EventLogger::save(const string& path) const {
    ofstream out(path);
    if (!out) throw FileError("Cannot open log file for writing");
    for (const auto& entry : logs.all()) out << entry << '\n';
    out.close();
    if (!out) throw FileError("Could not finish saving logs");
}
void EventLogger::load(const string& path) {
    ifstream in(path);
    if (!in) throw FileError("Cannot open saved log file");
    RecordStore<string> imported;
    string line;
    while (getline(in, line)) imported.add(line);
    if (!in.eof() || in.bad()) throw FileError("Could not read log file");
    logs.swap(imported);
}
void EventLogger::search(const string& term) const {
    bool found = false;
    for (const auto& entry : logs.all()) if (entry.find(term) != string::npos) {
        cout << entry << '\n'; found = true;
    }
    if (!found) cout << "No matching events.\n";
}
void EventLogger::showSorted() const {
    auto sorted = logs.all();
    sort(sorted.begin(), sorted.end());
    for (const auto& entry : sorted) cout << entry << '\n';
    if (sorted.empty()) cout << "No events recorded yet.\n";
}
