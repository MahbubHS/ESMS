#include "event.h"
#include "csv_handler.h"
#include "data_structures.h"
#include "utils.h"
#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool parseEventId(string raw, int& id) {
    raw = trim(raw);
    if (!raw.empty() && (raw[0] == 'E' || raw[0] == 'e')) raw.erase(raw.begin());
    if (raw.empty()) return false;
    try {
        size_t pos = 0;
        long long n = stoll(raw, &pos);
        if (pos != raw.size() || n < 1 || n > INT_MAX) return false;
        id = static_cast<int>(n);
        return true;
    } catch (...) { return false; }
}

string formatEventId(int id) {
    ostringstream out;
    out << 'E' << setw(3) << setfill('0') << id;
    return out.str();
}

static void printEvent(const Event& e) {
    int active = activeCount(e.eventId), waiting = waitingCount(e.eventId), available = max(0, e.capacity - active);
    cout << "\n" << string(SCREEN_WIDTH, '-') << "\n";
    cout << "ID: " << formatEventId(e.eventId) << " | " << e.title << "\n";
    cout << "Description: " << e.description << "\nDate: " << e.date << "  Time: " << e.time << "\nVenue: " << e.venue
         << "\nCreated by: " << e.creatorId << "\nCapacity: " << e.capacity << " | Registered: " << active
         << "\nAvailable: " << available << " | Waiting: " << waiting
         << "\nRegistration status: " << (available > 0 ? "ONGOING" : "CLOSED") << "\n";
}

vector<Event> getVisibleEvents(const string& setterId) {
    vector<Event> result;
    for (EventIdNode* p = eventIdHead; p; p = p->next) {
        int i = binarySearchEventIndex(p->eventId);
        if (i != -1 && (setterId.empty() || events[i].creatorId == setterId)) result.push_back(events[i]);
    }
    return result;
}

void displayEventList(const vector<Event>& list) {
    if (list.empty()) { cout << "No events found.\n"; return; }
    for (const auto& e : list) printEvent(e);
    cout << string(SCREEN_WIDTH, '-') << "\nTotal events: " << list.size() << "\n";
}

static void searchEvent(const vector<Event>& visible, const string& setterId) {
    cout << "\n1. Search by Event ID (Binary Search)\n2. Search by exact title (case-insensitive Linear Search)\n";
    int choice = readInt("Choice: ", 1, 2);
    if (choice == 1) {
        string raw = readLine("Enter event ID (E001, 001, or 1): "); int id;
        if (!parseEventId(raw, id)) { cout << "Invalid Event ID.\n"; return; }
        int index = binarySearchEventIndex(id);
        if (index == -1 || (!setterId.empty() && events[index].creatorId != setterId)) {
            cout << "Event not found in this view.\n"; return;
        }
        printEvent(events[index]);
    } else {
        string title = lowerCopy(readLine("Enter exact event title: "));
        bool found = false;
        for (const auto& e : visible) if (lowerCopy(e.title) == title) { printEvent(e); found = true; }
        if (!found) cout << "No exact title match found.\n";
    }
}

void browseEvents(const string& setterId) {
    vector<Event> visible = getVisibleEvents(setterId);
    if (visible.empty()) { cout << "No events available in this view.\n"; return; }
    int currentSort = 1;
    bool reversed = false;
    while (true) {
        vector<Event> display = visible;
        if (currentSort == 1) insertionSort(display, [](const Event& a, const Event& b) {
            int aa = availableSeats(a), bb = availableSeats(b);
            if (aa != bb) return aa > bb;
            if (a.date != b.date) return a.date < b.date;
            if (a.time != b.time) return a.time < b.time;
            return a.eventId < b.eventId;
        });
        else {
            const string now = currentDateTime();
            // upcoming events first (nearest first), then past events (latest first)
            insertionSort(display, [&now](const Event& a, const Event& b) {
                string x = a.date + " " + a.time, y = b.date + " " + b.time;
                bool pastA = x < now, pastB = y < now;
                if (pastA != pastB) return pastB;
                if (x != y) return pastA ? x > y : x < y;
                return a.eventId < b.eventId;
            });
        }
        if (reversed) reverse(display.begin(), display.end());
        printHeader(setterId.empty() ? "All Events" : "My Events");
        displayEventIdList();
        displayEventList(display);
        cout << "1. Sort by available seats (highest first)\n2. Sort by event date/time (nearest first)\n3. Search event\n4. Reverse current sorting\n5. Back\n";
        int choice = readInt("Choice: ", 1, 5);
        if (choice == 1) { currentSort = 1; reversed = false; }
        else if (choice == 2) { currentSort = 2; reversed = false; }
        else if (choice == 3) searchEvent(visible, setterId);
        else if (choice == 4) reversed = !reversed;
        else break;
    }
}

void createEvent(const string& setterId) {
    printHeader("Create Event");
    Event e;
    e.title = readRequired("Event title: ");
    e.description = readLine("Description: ");
    do { e.date = readLine("Date (YYYY-MM-DD): "); if (!validDate(e.date)) cout << "Invalid date.\n"; } while (!validDate(e.date));
    do { e.time = readLine("Time (HH:MM, 24-hour): "); if (!validTime(e.time)) cout << "Invalid time.\n"; } while (!validTime(e.time));
    e.venue = readRequired("Venue: ");
    e.capacity = readInt("Capacity (minimum 1): ", 1, INT_MAX);
    e.creatorId = setterId;
    e.eventId = nextEventId++; // largest ID so far, so the vector stays sorted
    events.push_back(e);
    insertEventId(e.eventId); saveEvents(); saveSystem();
    cout << "Event created: " << formatEventId(e.eventId) << "\n";
}

void manageMyEvents(const string& setterId) {
    vector<int> ownIds;
    for (const auto& e : events) if (e.creatorId == setterId) ownIds.push_back(e.eventId);
    if (ownIds.empty()) { cout << "You have not created any events yet.\n"; return; }
    while (true) {
        printHeader("Manage My Events");
        for (int id : ownIds) {
            int idx = binarySearchEventIndex(id);
            if (idx != -1) cout << formatEventId(id) << " - " << events[idx].title << " (capacity " << events[idx].capacity << ")\n";
        }
        cout << "1. Update event capacity\n2. Back\n";
        int choice = readInt("Choice: ", 1, 2);
        if (choice == 2) break;
        string raw = readLine("Event ID: "); int id;
        if (!parseEventId(raw, id)) { cout << "Invalid ID.\n"; continue; }
        int idx = binarySearchEventIndex(id);
        if (idx == -1 || events[idx].creatorId != setterId) { cout << "That event does not belong to your account.\n"; continue; }
        int active = activeCount(id);
        int newCapacity = readInt("New capacity: ", max(1, active), INT_MAX);
        events[idx].capacity = newCapacity;
        if (newCapacity > active) promoteWaitingStudents(id);
        saveEvents(); saveRegistrations();
        cout << "Capacity updated.\n";
    }
}
