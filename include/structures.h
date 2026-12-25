#pragma once
#include <string>
#include <vector>

// Data models
struct User {
    std::string userId, name, password;
    bool isStudent = false;
    bool isEventSetter = false;
};

struct Event {
    int eventId = 0;
    std::string title, description, date, time, venue, creatorId;
    int capacity = 0;
};

struct Registration {
    int registrationId = 0;
    int eventId = 0;
    std::string studentId;
    std::string status; // ACTIVE, WAITING, CANCELLED
    unsigned long long sequenceNumber = 0;
};

struct EventIdNode {
    int eventId;
    EventIdNode* next;
};
