#pragma once
#include <climits>
#include <cstddef>
#include <string>

constexpr std::size_t SCREEN_WIDTH = 44;

void printHeader(const std::string& title);
std::string trim(const std::string& s);
std::string lowerCopy(std::string s);
std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int minValue = INT_MIN, int maxValue = INT_MAX);
bool readYesNo(const std::string& prompt);
bool validDate(const std::string& s);
bool validTime(const std::string& s);
std::string currentDateTime();
std::string readRequired(const std::string& prompt);
