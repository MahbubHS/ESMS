#include "csv_handler.h"
#include "data_structures.h"
#include "utils.h"
#include <algorithm>
#include <climits>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
namespace fs = std::filesystem;
static const string DATA_DIR = "data";

static string csvEscape(const string& s) {
    if (s.find_first_of(",\"\n\r") == string::npos) return s;
    string out = "\"";
    for (char c : s) { if (c == '"') out += "\"\""; else out += c; }
    return out + "\"";
}

static vector<string> parseCSVLine(const string& line) {
    vector<string> fields;
    string field;
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (quoted) {
            if (c == '"' && i + 1 < line.size() && line[i + 1] == '"') { field += '"'; ++i; }
            else if (c == '"') quoted = false;
            else field += c;
        } else {
            if (c == ',') { fields.push_back(field); field.clear(); }
            else if (c == '"' && field.empty()) quoted = true;
            else field += c;
        }
    }
    fields.push_back(field);
    return fields;
}

// Write to a temporary file first so a failed save keeps the old data
static void writeFile(const string& name, const string& content) {
    const string path = DATA_DIR + "/" + name, temp = path + ".tmp";
    ofstream out(temp);
    out << content;
    out.close();
    error_code error;
    if (out) {
        fs::rename(temp, path, error);
        if (error) { fs::remove(path, error); fs::rename(temp, path, error); }
    }
    if (!out || error) cout << "WARNING: could not save " << path << ". Recent changes are not on disk.\n";
}

void saveUsers() {
    ostringstream out;
    const string name = "users.csv";
    out << "userId,name,password,isStudent,isEventSetter\n";
    for (const auto& u : users) out << csvEscape(u.userId) << ',' << csvEscape(u.name) << ',' << csvEscape(u.password) << ','
        << (u.isStudent ? 1 : 0) << ',' << (u.isEventSetter ? 1 : 0) << '\n';
    writeFile(name, out.str());
}

void saveEvents() {
    ostringstream out;
    const string name = "events.csv";
    out << "eventId,title,description,date,time,venue,creatorId,capacity\n";
    for (const auto& e : events) out << e.eventId << ',' << csvEscape(e.title) << ',' << csvEscape(e.description) << ','
        << csvEscape(e.date) << ',' << csvEscape(e.time) << ',' << csvEscape(e.venue) << ',' << csvEscape(e.creatorId) << ',' << e.capacity << '\n';
    writeFile(name, out.str());
}

void saveRegistrations() {
    ostringstream out;
    const string name = "registrations.csv";
    out << "registrationId,eventId,studentId,status,sequenceNumber\n";
    for (const auto& r : registrations) out << r.registrationId << ',' << r.eventId << ',' << csvEscape(r.studentId) << ','
        << r.status << ',' << r.sequenceNumber << '\n';
    writeFile(name, out.str());
}

void saveSystem() {
    ostringstream out;
    const string name = "system.csv";
    out << "nextEventId,nextRegistrationId,nextRegistrationSequence\n";
    out << nextEventId << ',' << nextRegistrationId << ',' << nextRegistrationSequence << '\n';
    writeFile(name, out.str());
}

void saveAll() { saveUsers(); saveEvents(); saveRegistrations(); saveSystem(); }

static unsigned long long toNumber(const string& s, unsigned long long maximum = INT_MAX) {
    if (s.empty() || s.find_first_not_of("0123456789") != string::npos) throw runtime_error("invalid number");
    unsigned long long value = stoull(s);
    if (value > maximum) throw runtime_error("number too large");
    return value;
}

// A damaged row stops the program, so it is never silently erased by the next save
static vector<vector<string>> readRows(const string& name, size_t columns) {
    const string path = DATA_DIR + "/" + name;
    vector<vector<string>> rows;
    if (!fs::exists(path)) return rows;
    ifstream in(path);
    if (!in) throw runtime_error("cannot open " + path);
    string line;
    getline(in, line); // header
    for (int number = 2; getline(in, line); ++number) {
        if (trim(line).empty()) continue;
        if (line.back() == '\r') line.pop_back();
        vector<string> f = parseCSVLine(line);
        if (f.size() != columns) throw runtime_error(path + " line " + to_string(number) + ": wrong number of fields");
        rows.push_back(f);
    }
    return rows;
}

static void loadUsers() {
    for (const auto& f : readRows("users.csv", 5)) users.push_back({f[0], f[1], f[2], f[3] == "1", f[4] == "1"});
}

static void loadEvents() {
    for (const auto& f : readRows("events.csv", 8)) {
        try {
            Event e{static_cast<int>(toNumber(f[0])), f[1], f[2], f[3], f[4], f[5], f[6], static_cast<int>(toNumber(f[7]))};
            events.push_back(e);
            nextEventId = max(nextEventId, e.eventId + 1);
        } catch (const exception&) { throw runtime_error("events.csv: bad number for event '" + f[1] + "'"); }
    }
    insertionSort(events, [](const Event& a, const Event& b) { return a.eventId < b.eventId; });
}

static void loadRegistrations() {
    for (const auto& f : readRows("registrations.csv", 5)) {
        Registration r{static_cast<int>(toNumber(f[0])), static_cast<int>(toNumber(f[1])), f[2], f[3], toNumber(f[4], ULLONG_MAX - 1)};
        if (r.status != "ACTIVE" && r.status != "WAITING" && r.status != "CANCELLED")
            throw runtime_error("registrations.csv: unknown status '" + r.status + "'");
        registrations.push_back(r);
        nextRegistrationId = max(nextRegistrationId, r.registrationId + 1);
        nextRegistrationSequence = max(nextRegistrationSequence, r.sequenceNumber + 1);
    }
}

static void loadSystem() {
    for (const auto& f : readRows("system.csv", 3)) {
        nextEventId = max(nextEventId, static_cast<int>(toNumber(f[0])));
        nextRegistrationId = max(nextRegistrationId, static_cast<int>(toNumber(f[1])));
        nextRegistrationSequence = max(nextRegistrationSequence, toNumber(f[2], ULLONG_MAX));
    }
}

void loadAll() {
    fs::create_directories(DATA_DIR);
    loadUsers(); loadEvents(); loadRegistrations(); loadSystem();
    rebuildEventIdList();
}
