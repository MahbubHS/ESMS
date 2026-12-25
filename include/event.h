#pragma once
#include "structures.h"

bool parseEventId(std::string raw, int& id);
std::string formatEventId(int id);
std::vector<Event> getVisibleEvents(const std::string& setterId = "");
void displayEventList(const std::vector<Event>& list);
void browseEvents(const std::string& setterId = "");
void createEvent(const std::string& setterId);
void manageMyEvents(const std::string& setterId);
