#include "data_structures.h"
#include "utils.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<User> users;
vector<Event> events; // always sorted by eventId
vector<Registration> registrations;
EventIdNode* eventIdHead = nullptr;
int nextEventId = 1;
int nextRegistrationId = 1;
unsigned long long nextRegistrationSequence = 1;

void insertEventId(int id) {
    EventIdNode** link = &eventIdHead;
    while (*link && (*link)->eventId < id) link = &(*link)->next;
    *link = new EventIdNode{id, *link};
}

static void removeEventId(int id) {
    EventIdNode** link = &eventIdHead;
    while (*link && (*link)->eventId != id) link = &(*link)->next;
    if (!*link) return;
    EventIdNode* old = *link;
    *link = old->next;
    delete old;
}

void clearEventIdList() {
    while (eventIdHead) removeEventId(eventIdHead->eventId);
}

void rebuildEventIdList() {
    clearEventIdList();
    // Insert from the largest ID down, so each insert is at the head (O(1))
    for (auto it = events.rbegin(); it != events.rend(); ++it) insertEventId(it->eventId);
}

int binarySearchEventIndex(int id) {
    int left = 0, right = static_cast<int>(events.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (events[mid].eventId == id) return mid;
        if (events[mid].eventId < id) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int activeCount(int eventId) {
    int count = 0;
    for (const auto& r : registrations) if (r.eventId == eventId && r.status == "ACTIVE") ++count;
    return count;
}

int waitingCount(int eventId) {
    int count = 0;
    for (const auto& r : registrations) if (r.eventId == eventId && r.status == "WAITING") ++count;
    return count;
}

int availableSeats(const Event& e) { return max(0, e.capacity - activeCount(e.eventId)); }

// Traverses the linked list, wrapping lines at the screen width
void displayEventIdList() {
    string line = "Event ID list:";
    for (EventIdNode* p = eventIdHead; p; p = p->next) {
        string item = " " + to_string(p->eventId) + " ->";
        if (line.size() + item.size() > SCREEN_WIDTH) { cout << line << '\n'; line = " "; }
        line += item;
    }
    if (line.size() + 5 > SCREEN_WIDTH) { cout << line << '\n'; line = " "; }
    cout << line << " NULL\n";
}

// Front of the FIFO queue: the waiting entry with the smallest sequence number
static int earliestWaiting(int eventId) {
    int chosen = -1;
    for (int i = 0; i < static_cast<int>(registrations.size()); ++i) {
        const Registration& r = registrations[i];
        if (r.eventId == eventId && r.status == "WAITING" &&
            (chosen == -1 || r.sequenceNumber < registrations[chosen].sequenceNumber)) chosen = i;
    }
    return chosen;
}

int waitingPosition(const Registration& mine) {
    int position = 0;
    for (const Registration& r : registrations)
        if (r.eventId == mine.eventId && r.status == "WAITING" && r.sequenceNumber <= mine.sequenceNumber) ++position;
    return position;
}

void promoteWaitingStudents(int eventId) {
    int index = binarySearchEventIndex(eventId);
    if (index == -1) return;
    while (availableSeats(events[index]) > 0) {
        int next = earliestWaiting(eventId);
        if (next == -1) return;
        registrations[next].status = "ACTIVE";
        cout << "Promoted " << registrations[next].studentId << " from the waiting list.\n";
    }
}
