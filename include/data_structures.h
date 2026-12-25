#pragma once
#include "structures.h"
#include <cstddef>

// Shared in-memory data
extern std::vector<User> users;
extern std::vector<Event> events;
extern std::vector<Registration> registrations;
extern EventIdNode* eventIdHead;
extern int nextEventId;
extern int nextRegistrationId;
extern unsigned long long nextRegistrationSequence;

void insertEventId(int id);
void clearEventIdList();
void rebuildEventIdList();
int binarySearchEventIndex(int id);
int activeCount(int eventId);
int waitingCount(int eventId);
int availableSeats(const Event& e);
void displayEventIdList();
int waitingPosition(const Registration& mine);
void promoteWaitingStudents(int eventId);

// Insertion Sort: moves each event left until it is in the right place.
// Stable. Best O(n), average and worst O(n^2).
template <typename Compare>
void insertionSort(std::vector<Event>& list, Compare comesBefore) {
    for (std::size_t i = 1; i < list.size(); ++i) {
        Event key = list[i];
        std::size_t j = i;
        while (j > 0 && comesBefore(key, list[j - 1])) {
            list[j] = list[j - 1];
            --j;
        }
        list[j] = key;
    }
}
