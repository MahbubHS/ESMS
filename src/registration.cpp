#include "registration.h"
#include "csv_handler.h"
#include "data_structures.h"
#include "event.h"
#include "utils.h"
#include <climits>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static bool isRegistered(const string& studentId, int eventId) {
    for (const auto& r : registrations)
        if (r.studentId == studentId && r.eventId == eventId && (r.status == "ACTIVE" || r.status == "WAITING")) return true;
    return false;
}

void registerForEvent(const string& studentId) {
    displayEventList(getVisibleEvents());
    if (events.empty()) return;
    string raw = readLine("Event ID: "); int id;
    if (!parseEventId(raw, id)) { cout << "Invalid Event ID.\n"; return; }
    int idx = binarySearchEventIndex(id);
    if (idx == -1) { cout << "Event not found.\n"; return; }
    const Event& e = events[idx];
    if (isRegistered(studentId, id)) { cout << "You already have an active or waiting registration for this event.\n"; return; }
    Registration r; r.registrationId = nextRegistrationId++; r.eventId = id; r.studentId = studentId;
    r.sequenceNumber = nextRegistrationSequence++;
    if (availableSeats(e) > 0) { r.status = "ACTIVE"; cout << "Registration successful. Your status is ACTIVE.\n"; }
    else { r.status = "WAITING"; cout << "Event is full. You have been added to the FIFO waiting list.\n"; }
    registrations.push_back(r); saveRegistrations(); saveSystem();
}

void showMyRegistrations(const string& studentId) {
    bool found = false;
    printHeader("My Registrations");
    for (const auto& r : registrations) if (r.studentId == studentId && r.status != "CANCELLED") {
        int idx = binarySearchEventIndex(r.eventId);
        cout << "Registration ID: " << r.registrationId << " | " << formatEventId(r.eventId) << " | " << (idx == -1 ? "[event record missing]" : events[idx].title)
             << " | Status: " << r.status;
        if (r.status == "WAITING") {
            cout << " | Waiting number: " << waitingPosition(r);
        }
        cout << "\n"; found = true;
    }
    if (!found) cout << "You have no active registrations.\n";
}

void cancelRegistration(const string& studentId) {
    vector<int> indexes;
    for (int i = 0; i < static_cast<int>(registrations.size()); ++i)
        if (registrations[i].studentId == studentId && (registrations[i].status == "ACTIVE" || registrations[i].status == "WAITING")) indexes.push_back(i);
    if (indexes.empty()) { cout << "No active or waiting registrations to cancel.\n"; return; }
    cout << "\nYour registrations:\n";
    for (int i : indexes) {
        int ei = binarySearchEventIndex(registrations[i].eventId);
        cout << registrations[i].registrationId << ". " << formatEventId(registrations[i].eventId) << " - "
             << (ei == -1 ? "Unknown event" : events[ei].title) << " [" << registrations[i].status << "]\n";
    }
    int rid = readInt("Enter Registration ID to cancel (0 to go back): ", 0, INT_MAX);
    if (rid == 0) return;
    for (int i : indexes) if (registrations[i].registrationId == rid) {
        int eventId = registrations[i].eventId;
        bool wasActive = registrations[i].status == "ACTIVE";
        registrations[i].status = "CANCELLED";
        cout << "Registration cancelled.\n";
        if (wasActive) promoteWaitingStudents(eventId);
        saveRegistrations(); saveSystem(); return;
    }
    cout << "Registration ID not found in your active registrations.\n";
}
